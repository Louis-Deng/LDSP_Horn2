#pragma once

#include "../Bore/Bore.h"
#include "../Excitation/PressureDrive.h"
#include "../Excitation/Articulation.h"
#include "../Instruments/Technique.h"
#include "Sustain.h"
#include <numbers>
#include <utility>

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
        factory = {};
        factoryGain = {};
        queued = nullptr;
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
        queued = nullptr;
        activeBore (slot).reset();
        active = -1;
        focus = focusTarget = 0;
        mouth.reset();
        articulation = {};
        slideBand = 0;
        flex = 0;
        mapped = legato = false;
        sustain = {};
        drivers = {};
        lipRest = lipTarget = 382;
        tuning = tuningTarget;
        dc = {};
        energy = 0;
        trim = 1;
        positions = targets;
        monoMix = mono ? 1.0 : 0.0;
        breath = target = jetBlend = blend = 0.0;
    }

    void selectGeometry (int count, int seed) noexcept
    {
        requested = { std::clamp (count, minSegments, maxSegments), std::clamp (seed, 0, maxSeed) };
    }

    // Swap ownership with the preparation thread only between fades.
    bool install (Bore& ready, bool useFactoryGain = false) noexcept
    {
        if (fadeRemaining != 0 || !ready.healthy()) return false;
        queued = nullptr;
        factory[1 - slot] = nullptr;
        factoryGain[1 - slot] = useFactoryGain;
        std::swap (profiles[1 - slot], ready);
        resetIncomingDriver();
        destination = current;
        if (breath < 1e-12 && std::abs (dc[0]) < 1e-12) finishTransition();
        else fadeRemaining = fadeSamples;
        return true;
    }

    // Borrow a precomputed factory bore until another fingering replaces it.
    // Coalesce changes during the 5 ms fade without resetting a live delay line.
    void selectFactory (Bore& bore) noexcept
    {
        queued = &bore;
        if (!fadeRemaining) startQueued();
    }

    void cancelQueued() noexcept { queued = nullptr; }

    void noteOn (int note, float velocity, int map = 0, Technique::Note technique = {}) noexcept
    {
        if (sampleRate <= 0.0) return;
        legato = mapped && active >= 0;
        active = note;
        mapped = map > 0 && map <= Instruments::count;
        const int nextBand = Technique::slideMap (map) ? technique.harmonic : 0;
        if (legato && nextBand && slideBand && slideBand != nextBand)
            flex = int (.045 * sampleRate);
        else if (!legato || !nextBand)
            flex = 0;
        slideBand = nextBand;
        if (mapped) sustain.start (technique, sampleRate, map);
        else sustain = {};
        // Broad embouchure bands in Hz, selected only by instrument and
        // register. No key, vent position or sounding length enters this table.
        static constexpr std::array<double, Instruments::count + 1> centres {
            0, 460, 410, 370, 300, 370, 410, 0, 0, 370, 780, 235, 110, 96, 49, 26
        };
        const auto sax = Soprano::response (technique.saxRegister);
        const bool paired = DoubleReed::uses (map);
        const auto pair = DoubleReed::response (map, technique.reedRegister);
        const auto jet = Flute::jet (map, technique.jetGroup);
        // Shared lip response bands. A slide adjustment leaves both
        // the pressure and the mechanical setting unchanged.
        constexpr double tenor[] { 0, 0, 81, 139, 205, 268, 325, 395, 462 };
        constexpr double alto[] { 0, 0, 108, 184, 270, 361, 444, 539, 630 };
        const double centre = Technique::slideMap (map)
                            ? (map == 7 ? tenor : alto)[std::clamp (technique.harmonic, 0, 8)]
                            : Flute::uses (map) ? jet.centre : paired ? pair.centre
                            : map == 4 ? (technique.harmonic == 1 ? 260.0 : 710.0)
                            : map == 5 ? sax.centre
                            : mapped ? centres[std::size_t (map)] * technique.harmonic : 0;
        for (auto& driver : drivers)
            driver.setRegister (centre, sampleRate, map, paired ? pair.damping : sax.damping,
                                paired ? pair.motion : sax.motion, jet.span, technique.harmonic);
        const bool brass = Technique::slideMap (map) || Technique::valveMap (map);
        lipTarget = brass ? centre : 382.0;
        // Mapped velocity shapes tonguing. Sustained pressure comes from CC11.
        target = mapped ? 1.0 : velocity * technique.air;
        if (mapped && !legato) articulation.start (sampleRate, velocity, sustain.flute(), brass);
        focusTarget = 0.7 * technique.tension + 0.04 * (technique.harmonic - 1);
    }

    void setMouthpieceCents (double cents) noexcept
    {
        if (std::abs (cents - tuningCents) < 1e-9) return;
        tuningCents = cents;
        tuningTarget = std::exp2 (cents / 1200.0);
        if (breath < 1e-12) tuning = tuningTarget;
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
        if (queued && !fadeRemaining) startQueued();
        // Finish a transition before following a newer automation request.
        if (fadeRemaining == 0 && requested != current)
        {
            factory[1 - slot] = nullptr;
            factoryGain[1 - slot] = false;
            destination = requested;
            resetIncomingDriver();
            profiles[1 - slot].prepareRandom (sampleRate, destination.count, destination.seed);
            if (breath < 1.0e-12 && std::abs (dc[0]) < 1.0e-12)
                finishTransition();
            else
                fadeRemaining = fadeSamples;
        }

        breath = mapped ? articulation.step (breath, target > 0)
                        : breath + smoothing * (target - breath);
        blend += smoothing * (double (reed) - blend);
        jetBlend += smoothing * (double (jet) - jetBlend);
        focus += smoothing * (focusTarget - focus);
        lipRest += smoothing * (lipTarget - lipRest);
        const auto modulation = mapped ? sustain.next (smoothing) : Sustain::Modulation {};
        tuning += smoothing * (tuningTarget - tuning);
        const double pitch = modulation.pitch * (mapped ? tuning : 1.0);
        const double pressureTarget = breath * modulation.pressure;
        const auto air = mouth.next (pressureTarget);
        // Relax the seal briefly while changing lip tension. A slide
        // movement alone keeps the full coupling and traveling waves.
        double release = 0;
        if (flex > 0)
        {
            const double phase = flex-- / (.045 * sampleRate);
            release = std::min (1., 5 * std::min (phase, 1 - phase));
        }
        for (std::size_t i = 0; i < 2; ++i)
            positions[i] += std::clamp (targets[i] - positions[i], -1.0 / fadeSamples, 1.0 / fadeSamples);
        monoMix = std::clamp (monoMix + (mono ? 1.0 : -1.0) / fadeSamples, 0.0, 1.0);

        // Advance each bore once, regardless of the number of microphones.
        auto capture = [&] (std::size_t index)
        {
            auto& bore = activeBore (index);
            const double returning = bore.feedback (waveguide);
            const auto drive = drivers[index].flow (air, returning, sampleRate,
                                                    focus, blend, jetBlend, lipRest * pitch, pitch,
                                                    sustain.flute(), modulation.octave,
                                                    mapped ? articulation.opening() : 1.0, sustain.softSupport());
            // Equivalent vent loss referred to the inlet. Solve u = drive - Y*p
            // with p = u + returning for either solver, without rebuilding a bore.
            const double load = modulation.admittance + .65 * release;
            const double flow = (drive * (1 - .9 * release) - load * returning) / (1 + load);
            bore.process (static_cast<float> (flow), waveguide);
            // Favor the exterior field. Retain some local pressure in
            // stereo for close placement. Share the outlet calculation.
            const auto outlet = bore.radiatedAt (1.0);
            const auto mic = [&] (double x)
            {
                const auto external = x == 1.0 ? outlet : bore.radiatedAt (x);
                return std::lerp (bore.pickupAt (x), external, 0.95);
            };
            return std::array { mic (positions[0]), mic (positions[1]), outlet };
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
            pressure[i] = pressure[i] - dc[i];
        }
        // Some nominal fingerings put both microphones near a pressure
        // node. Lift quiet factory notes relative to blowing pressure,
        // sharing one slow gain across the pair to preserve stereo balance.
        const double peak = std::max (std::abs (pressure[0]), std::abs (pressure[1]));
        energy += 0.25 * smoothing * (peak * peak - energy);
        double gain = 1;
        if (factoryGain[slot] && pressureTarget > 0.001)
            gain = std::clamp (0.10 * pressureTarget / std::sqrt (energy + 1e-12), 1.0, 5.0);
        trim += (gain > trim ? 0.125 : 1.0) * smoothing * (gain - trim);
        auto channel = [&] (double p)
        {
            return float (0.35 * std::tanh (trim * std::lerp (p, pressure[2], monoMix)));
        };
        return { channel (pressure[0]), channel (pressure[1]) };
    }

private:
    int slideBand {}, flex {};
    bool mapped {}, legato {};
    Sustain sustain;
    std::array<Bore*, 2> factory {};
    std::array<bool, 2> factoryGain {};
    Bore* queued {};
    Bore& activeBore (std::size_t index) noexcept
    {
        return factory[index] ? *factory[index] : profiles[index];
    }

    void startQueued() noexcept
    {
        auto* next = std::exchange (queued, nullptr);
        if (next == factory[slot]) return;
        if (factory[slot] && legato && next->continueFingering (*factory[slot]))
        {
            factory[slot] = next;
            return;
        }
        next->reset();
        factory[1 - slot] = next;
        factoryGain[1 - slot] = true;
        resetIncomingDriver();
        destination = current;
        if (breath < 1e-12) finishTransition();
        else fadeRemaining = fadeSamples;
    }

    bool mono {};
    double monoMix {}, energy {}, trim = 1;
    std::array<double, 2> positions {}, targets {};
    std::array<double, 3> dc {};
    void resetIncomingDriver() noexcept
    {
        // Preserve valve displacement and jet history through a slur.
        drivers[1 - slot] = drivers[slot];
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
    double tuningCents {}, tuning = 1, tuningTarget = 1;
    double lipRest {}, lipTarget {};
    Articulation articulation;
    double breath {}, target {}, blend {}, jetBlend {};
};
