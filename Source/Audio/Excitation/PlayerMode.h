#pragma once

#include <algorithm>
#include <cmath>
#include <numbers>

// A pressure-driven mode of the player (Stuart-Landau normal form).
// Bore feedback and breath fluctuations seed motion from rest. Above
// threshold, negative damping sustains it and cubic damping limits travel.
class PlayerMode
{
public:
    void setPitch (double hz, double rate) noexcept
    {
        if (hz <= 0 || hz >= rate * 0.5)
        {
            *this = {};
            return;
        }
        angle = 2 * std::numbers::pi * hz / rate;
        cosine = std::cos (angle);
        sine = std::sin (angle);
        // Faster growth lets short attacks speak even from a small noise seed.
        relaxation = -std::expm1 (-450 / rate);
        coupling = std::min (12.0, 0.08 * hz) / rate;
    }

    bool enabled() const noexcept { return relaxation > 0; }

    double step (double pressure, double perturbation, double pitchRatio = 1) noexcept
    {
        // Exact rotation avoids sample-rate-dependent tuning error.
        // Reach full growth at pressure 0.005, below the quietest mapped
        // MIDI note, so velocity mainly changes flow. Silence damps the mode.
        const double growth = std::clamp (400 * pressure - 1, -1.0, 1.0);
        const double gain = 1 + relaxation * (growth - x*x - y*y);
        const bool modulated = std::abs (pitchRatio - 1) > 1e-12;
        const double c = modulated ? std::cos (angle * pitchRatio) : cosine;
        const double s = modulated ? std::sin (angle * pitchRatio) : sine;
        const double xNext = gain * (c * x - s * y);
        y = gain * (s * x + c * y);
        x = xNext + coupling * pressure * std::clamp (perturbation, -1.0, 1.0);
        return x;
    }

private:
    double angle {}, cosine {}, sine {}, relaxation {}, coupling {}, x {}, y {};
};
