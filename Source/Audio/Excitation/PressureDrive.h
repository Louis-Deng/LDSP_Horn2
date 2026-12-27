#pragma once

#include "PlayerMode.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <numbers>

// One player's pressure history is shared by both bores during a profile fade.
// Fluctuations are aperiodic. Neither the noise nor the envelope uses MIDI pitch.
class MouthPressure
{
public:
    struct Sample { double pressure, turbulence; };

    void prepare (double rate) noexcept
    {
        const auto pole = [rate] (double hz) { return -std::expm1 (-2 * std::numbers::pi * hz / rate); };
        slow = pole (9);
        fast = pole (4500);
        reset();
    }

    void reset() noexcept
    {
        seed = 0x31fbd8e7u;
        drift = hiss = 0;
    }

    Sample next (double envelope) noexcept
    {
        drift += slow * (noise() - drift);
        hiss += fast * (noise() - hiss);
        return { envelope * (1.0 + 0.20 * drift + 0.035 * hiss), hiss };
    }

private:
    double noise() noexcept
    {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        return double (seed) / 2147483648.0 - 1.0;
    }
    std::uint32_t seed {};
    double slow {}, fast {}, drift {}, hiss {};
};

// Reduced one-degree-of-freedom valve and convected air-jet models.
// Pressure is normalized to 5 kPa on the valve branch. See todo/dsp.md
// for the reference player data and the separate synthesis assumptions.
class PressureDrive
{
    struct Valve
    {
        double v {}, x {};

        // Trapezoidal integration of x'' + w/Q x' + w^2 x = w^2 force.
        // The damped mechanical pole cannot sustain sound without energy.
        double step (double force, double g, double inverseQ) noexcept
        {
            const double accel = (force - x - (inverseQ + g) * v) / (1 + g * (inverseQ + g));
            const double velocity = v + g * accel;
            const double displacement = x + g * velocity;
            v += 2 * g * accel;
            x += 2 * g * velocity;
            return displacement;
        }
    };

public:
    void setPitch (double hz, double rate, bool flute = false) noexcept
    {
        player.setPitch (hz, rate);
        octave.setPitch (flute ? 2 * hz : 0, rate);
        // A long bass tube can ring for much of a short note. Approach
        // a matched inlet below 90 Hz and taper back to the normal load.
        // At reflection +1 the pressure feedback is twice the return wave.
        loading = 0.20 + 0.30 * std::clamp ((145.0 - hz) / 55.0, 0.0, 1.0);
    }
    void inheritPitch (const PressureDrive& other) noexcept
    {
        player = other.player;
        octave = other.octave;
        loading = other.loading;
    }

    double flow (MouthPressure::Sample air, double returning, double rate, double focus,
                 double reedMix, double jetMix, double lipRestHz, double pitchRatio = 1,
                 bool flute = false, double octaveMix = 0) noexcept
    {
        const double p = air.pressure;
        const double delta = p * std::lerp (1.1, 0.55, reedMix) - returning;
        const double force = std::clamp (delta - previousFlow, -2.0, 2.0);
        const double k = std::numbers::pi / rate;
        const double lipHz = lipRestHz * (0.85 + 0.35 * focus);
        const double lipTravel = lips.step (force * (5000.0 / 1152.0), k * lipHz, 0.30);
        // Effective loaded damping (see measured comparison in todo/dsp.md).
        const double reedTravel = reed.step (force, k * 2700, 1.0 / 0.65);
        const double lipGap = 0.077 * std::clamp (1.0 + lipTravel, 0.0, 7.0);
        const double reedGap = 0.35 * std::clamp (1.0 - 0.12 * focus - reedTravel, 0.0, 2.0);
        const double gap = std::lerp (lipGap, reedGap, reedMix);
        // Solve the Bernoulli flow with instantaneous normalized inlet load.
        const double mag = std::abs (delta);
        const double flow = gap > 0 ? 2 * gap * mag / (std::sqrt (gap * gap + 4 * mag) + gap) : 0;
        previousFlow = std::copysign (flow, delta);

        // Bernoulli jet speed at nominal 25 m/s. A perturbation crosses
        // 4 mm at half the jet speed. Fractional delay avoids pitch steps.
        const double band = 1.0 + 2.8 * focus * focus;
        // Flute p is mouth gauge pressure in kPa. Bernoulli jet speed
        // uses air density 1.2 kg/m^3 before the pressure reaches the edge.
        const double speed = flute ? std::sqrt (2000 * std::max (0.0, p) / 1.2)
                                     : 25 * std::sqrt (std::max (0.0, p)) * (1.0 + 2.2 * focus);
        const double delay = std::clamp (0.008 * rate / std::max (speed, 8.0), 1.0, double (history.size() - 2));
        const auto lag = static_cast<std::size_t> (delay);
        auto at = [&] (std::size_t n) { return history[(cursor + history.size() - n) % history.size()]; };
        const double convected = std::lerp (at (lag), at (lag + 1), delay - double (lag));
        // Band-limit the returning perturbation and reject the static jet bias.
        // With inlet reflection -0.96, returning carries 4% of the incoming
        // wave. The factor 25 restores that scale at the edge.
        smooth += 1.0 / (1.0 + rate / (2 * std::numbers::pi * 900.0 * band)) * (returning - smooth);
        dc += 1.0 / (1.0 + rate / (2 * std::numbers::pi * 400.0 * band)) * (smooth - dc);
        history[cursor] = std::clamp (smooth - dc, -0.1, 0.1);
        cursor = (cursor + 1) % history.size();
        const double split = std::tanh (0.10 + 0.12 * air.turbulence - 25.0 * convected);
        double jet = 0.3 * p * (split - 0.1);
        double valve = previousFlow;
        if (player.enabled())
        {
            const double disturbance = previousFlow - returning + 0.1 * air.turbulence;
            const double feedback = std::lerp (disturbance, split - std::tanh (0.1), jetMix);
            double motion = player.step (p, feedback, pitchRatio);
            if (flute && octave.enabled())
            {
                // Both modes receive the returning wave and drive the same
                // fingered bore. Keep the upper mode running across the break.
                const double upper = octave.step (p, feedback, pitchRatio);
                motion = std::lerp (motion, upper, octaveMix);
            }
            // Add the player mode to the nonlinear valve flow. Resistive
            // loading limits competing modes of the nearly closed inlet.
            valve = 0.24 * p * motion + 0.12 * previousFlow - loading * returning;
            const double jetFlow = flute ? speed / 45.0 : p;
            jet = 0.3 * jetFlow * (std::tanh (0.1 + motion + 0.1 * (split - 0.1)) - 0.1);
        }
        return std::lerp (valve, jet, jetMix);
    }

private:
    PlayerMode player, octave;
    double loading = 0.20;
    Valve lips, reed;
    double previousFlow {}, smooth {}, dc {};
    std::array<double, 256> history {};
    std::size_t cursor {};
};
