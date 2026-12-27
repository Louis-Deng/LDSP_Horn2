#pragma once

#include "../Bore/Bore.h"
#include "../Excitation/PressureDrive.h"
#include "../Instruments/Technique.h"
#include "Sustain.h"

// Monophonic pressure-driven voice with one feedback path per active bore.
class HornVoice
{
public:
    static constexpr int minSegments = 3;
    static constexpr int defaultSegments = 64;
    static constexpr int maxSegments = 128;
    static constexpr int maxSeed = 65535;

    void prepare (double rate)
    {
        sampleRate = rate;
        mouth.prepare (rate);
        // Reserve both render slots at maximum resolution before playback.
        for (auto& bore : profiles)
            bore.prepareRandom (rate, maxSegments, 0);
        current = requested;
        profiles[0].prepareRandom (rate, current.count, current.seed);
        slot = 0;
        fadeRemaining = 0;
        fadeSamples = std::max (1, static_cast<int> (std::lround (rate * 0.005)));
        constexpr double smoothingSeconds = 0.005;
        constexpr double dcCutoffHz = 20.0;
        smoothing = -std::expm1 (-1.0 / (smoothingSeconds * rate));
        dcPole = std::exp (-2.0 * std::numbers::pi * dcCutoffHz / rate);
        reset();
    }

    void reset() noexcept
    {
        // A host reset may interrupt a crossfade after the processor has
        // marked the new profile as delivered. Keep its geometry, clear its state.
        if (fadeRemaining > 0) finishTransition();
        fadeRemaining = 0;
        profiles[slot].reset();
        active = -1;
        focus = focusTarget = 0;
        mouth.reset();
        mapped = false;
        sustain = {};
        drivers = {};
        lipRest = lipTarget = 382;
        dc = {};
        positions = targets;
        monoMix = mono ? 1.0 : 0.0;
        breath = target = jetBlend = blend = 0.0;
    }

    void selectGeometry (int count, int seed) noexcept
    {
        requested = { std::clamp (count, minSegments, maxSegments), std::clamp (seed, 0, maxSeed) };
    }

    // Swap ownership with the preparation thread only between fades.
    bool install (Bore& ready) noexcept
    {
        if (fadeRemaining != 0 || !ready.healthy()) return false;
        std::swap (profiles[1 - slot], ready);
        resetIncomingDriver();
        destination = current;
        if (breath < 1e-12 && std::abs (dc[0]) < 1e-12) finishTransition();
        else fadeRemaining = fadeSamples;
        return true;
    }

    void noteOn (int note, float velocity, int map = 0, Technique::Note technique = {}) noexcept
    {
        if (sampleRate <= 0.0) return;
        active = note;
        mapped = map > 0 && map <= Instruments::count;
        if (mapped) sustain.start (technique, sampleRate, map);
        else sustain = {};
        // Mapped keys are concert pitches. Unrestricted keys only gate the breath.
        const double hz = technique.concertMidi < 0 ? 0.0
            : 440.0 * std::exp2 ((technique.concertMidi - 69) / 12.0);
        for (auto& driver : drivers) driver.setPitch (hz, sampleRate, sustain.flute());

        const bool brass = map == 7 || Technique::slideMap (map) || Technique::valveMap (map);
        lipTarget = brass ? hz : 382.0;
        // Mapped velocity shapes tonguing. Sustained pressure comes from CC11.
        target = mapped ? 1.0 : velocity * technique.air;
        attack = mapped ? smoothing * (0.35 + 0.65 * velocity) : smoothing;
        focusTarget = 0.7 * technique.tension + 0.04 * (technique.harmonic - 1);
    }

    void setSustainControls (int expression, int depth, int rate, int wheel) noexcept
    {
        if (mapped) sustain.set (expression, depth, rate, wheel, breath < 1e-12);
    }

    void noteOff (int note) noexcept
    {
        if (active == note)
        {
            target = 0.0;
            active = -1;
        }
    }

    float process (bool reed, bool waveguide, bool jet = false) noexcept
    {
        return processStereo (reed, waveguide, jet)[0];
    }

    void setPickups (bool monoMic, double left, double right) noexcept
    {
        mono = monoMic;
        targets = { left, right };
        if (active < 0 && breath < 1e-12)
        {
            positions = targets;
            monoMix = mono ? 1.0 : 0.0;
        }
    }

    std::array<float, 2> processStereo (bool reed, bool waveguide, bool jet) noexcept
    {
        if (sampleRate <= 0.0) return {};
        // Finish a transition before following a newer automation request.
        if (fadeRemaining == 0 && requested != current)
        {
            destination = requested;
            resetIncomingDriver();
            profiles[1 - slot].prepareRandom (sampleRate, destination.count, destination.seed);
            if (breath < 1.0e-12 && std::abs (dc[0]) < 1.0e-12)
                finishTransition();
            else
                fadeRemaining = fadeSamples;
        }

        breath += (target > breath ? attack : smoothing) * (target - breath);
        blend += smoothing * (double (reed) - blend);
        jetBlend += smoothing * (double (jet) - jetBlend);
        focus += smoothing * (focusTarget - focus);
        lipRest += smoothing * (lipTarget - lipRest);
        const auto modulation = mapped ? sustain.next (smoothing) : Sustain::Modulation {};
        const auto air = mouth.next (breath * modulation.pressure);
        for (std::size_t i = 0; i < 2; ++i)
            positions[i] += std::clamp (targets[i] - positions[i], -1.0 / fadeSamples, 1.0 / fadeSamples);
        monoMix = std::clamp (monoMix + (mono ? 1.0 : -1.0) / fadeSamples, 0.0, 1.0);

        // Advance each bore once, regardless of the number of microphones.
        auto capture = [&] (std::size_t index)
        {
            auto& bore = profiles[index];
            const double returning = bore.feedback (waveguide);
            const auto drive = drivers[index].flow (air, returning, sampleRate,
                                                    focus, blend, jetBlend, lipRest * modulation.pitch, modulation.pitch,
                                                    sustain.flute(), modulation.octave);
            // Equivalent vent loss referred to the inlet. Solve u = drive - Y*p
            // with p = u + returning for either solver, without rebuilding a bore.
            const double flow = (drive - modulation.admittance * returning) / (1 + modulation.admittance);
            bore.process (static_cast<float> (flow), waveguide);
            return std::array { bore.pickupAt (positions[0]), bore.pickupAt (positions[1]),
                                bore.pickupAt (1.0) };
        };
        auto pressure = capture (slot);
        if (fadeRemaining > 0)
        {
            const auto next = capture (1 - slot);
            --fadeRemaining;
            for (std::size_t i = 0; i < pressure.size(); ++i)
                pressure[i] = std::lerp (next[i], pressure[i], double (fadeRemaining) / fadeSamples);
            if (fadeRemaining == 0) finishTransition();
        }
        for (std::size_t i = 0; i < pressure.size(); ++i)
        {
            dc[i] += (1.0 - dcPole) * (pressure[i] - dc[i]);
            pressure[i] -= dc[i];
        }
        auto channel = [&] (double p)
        {
            return float (0.35 * std::tanh (std::lerp (p, pressure[2], monoMix)));
        };
        return { channel (pressure[0]), channel (pressure[1]) };
    }

private:
    bool mapped {};
    Sustain sustain;
    bool mono {};
    double monoMix {};
    std::array<double, 2> positions {}, targets {};
    std::array<double, 3> dc {};
    void resetIncomingDriver() noexcept
    {
        // Keep the player's phase through geometry updates, but start a
        // separate pressure history for the newly prepared bore.
        drivers[1 - slot] = {};
        drivers[1 - slot].inheritPitch (drivers[slot]);
    }

    void finishTransition() noexcept
    {
        slot = 1 - slot;
        current = destination;
    }

    struct Geometry
    {
        int count = defaultSegments, seed = 0;
        bool operator== (const Geometry&) const = default;
    };
    Geometry requested, current, destination;
    std::array<Bore, 2> profiles;
    std::size_t slot = 0;
    int fadeSamples = 1, fadeRemaining = 0;
    int active = -1;
    double sampleRate {}, smoothing {}, dcPole {};
    double focus {}, focusTarget {};
    MouthPressure mouth;
    std::array<PressureDrive, 2> drivers {};
    double lipRest {}, lipTarget {};
    double attack {}, breath {}, target {}, blend {}, jetBlend {};
};
