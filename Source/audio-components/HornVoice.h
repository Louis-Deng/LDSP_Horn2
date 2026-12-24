#pragma once

#include "Bore.h"
#include <numbers>

// Monophonic prototype. MIDI drives periodic valve motion until a mechanical
// model replaces it. Pressure and flow use a common normalized Zc = 1 scale.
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
        phase = increment = breath = target = dc = jetBlend = blend = 0.0;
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
        destination = current;
        if (breath < 1e-12 && std::abs (dc) < 1e-12) finishTransition();
        else fadeRemaining = fadeSamples;
        return true;
    }

    void noteOn (int note, float velocity, float tension = 0, int harmonic = 1) noexcept
    {
        if (sampleRate <= 0.0) return;
        active = note;
        increment = 2.0 * std::numbers::pi * 440.0 * std::exp2 ((note - 69) / 12.0) / sampleRate;
        target = velocity;
        // MIDI already specifies sounding pitch. Higher partials change the
        // drive spectrum and aperture, without multiplying that pitch again.
        focusTarget = 0.7 * tension + 0.04 * (harmonic - 1);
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
        if (sampleRate <= 0.0) return 0.0f;
        // Finish a transition before following a newer automation request.
        if (fadeRemaining == 0 && requested != current)
        {
            destination = requested;
            profiles[1 - slot].prepareRandom (sampleRate, destination.count, destination.seed);
            if (breath < 1.0e-12 && std::abs (dc) < 1.0e-12)
                finishTransition();
            else
                fadeRemaining = fadeSamples;
        }

        breath += smoothing * (target - breath);
        blend += smoothing * (double (reed) - blend);
        jetBlend += smoothing * (double (jet) - jetBlend);
        phase += increment;
        if (phase >= 2.0 * std::numbers::pi) phase -= 2.0 * std::numbers::pi;

        focus += smoothing * (focusTarget - focus);
        const double motion = std::sin (phase) * (1.0 + 0.35 * focus * std::cos (phase));
        double inlet = render (profiles[slot], waveguide, motion);
        if (fadeRemaining > 0)
        {
            const double next = render (profiles[1 - slot], waveguide, motion);
            --fadeRemaining;
            inlet = std::lerp (next, inlet, double (fadeRemaining) / fadeSamples);
            if (fadeRemaining == 0) finishTransition();
        }
        dc += (1.0 - dcPole) * (inlet - dc);
        return static_cast<float> (0.35 * std::tanh (inlet - dc));
    }

private:
    void finishTransition() noexcept
    {
        slot = 1 - slot;
        current = destination;
    }

    double render (Bore& bore, bool waveguide, double motion) const noexcept
    {
        const double returning = bore.feedback (waveguide);
        const double pressure = breath - returning;
        // Opposite valve directions. Clamp travel and smoothly change modes.
        const double lipGap = std::clamp (0.24 - 0.07 * focus + 0.32 * motion + 0.16 * pressure, 0.0, 1.0);
        const double reedGap = std::clamp (0.52 - 0.11 * focus + 0.48 * motion - 0.12 * pressure, 0.0, 1.0);
        const double gap = 0.35 * (lipGap + blend * (reedGap - lipGap));
        // Solve |flow| = gap * sqrt(|pressure| - |flow|) including the
        // instantaneous inlet impedance. Rationalized root avoids cancellation.
        const double magnitude = std::abs (pressure);
        const double flow = gap > 0.0 ? 2.0 * gap * magnitude / (std::sqrt (gap*gap + 4.0*magnitude) + gap) : 0.0;
        double drive = std::copysign (flow, pressure);
        if (jetBlend > 1.0e-8)
        {
            // MIDI deflects a jet across the edge. A saturating split sends
            // signed flow into the bore, with weak acoustic feedback.
            const double jetFlow = 0.12 * breath * std::tanh ((1.4 + focus) * motion - 0.5 * returning);
            drive = std::lerp (drive, jetFlow, jetBlend);
        }
        return bore.process (static_cast<float> (drive), waveguide);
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
    double phase {}, increment {}, breath {}, target {}, dc {}, blend {}, jetBlend {};
};
