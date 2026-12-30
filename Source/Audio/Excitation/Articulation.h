#pragma once

#include <algorithm>
#include <cmath>

// Normalized reservoir pressure and tongue opening have different histories.
// The rise and release constants are initial listening estimates in seconds.
class Articulation
{
public:
    void start (double rate, double velocity, bool jet, bool brass) noexcept
    {
        velocity = std::clamp (velocity, 0.0, 1.0);
        const auto pole = [rate] (double seconds) { return -std::expm1 (-1 / (rate * seconds)); };
        rise = pole (std::lerp (brass ? 0.029 : 0.020, 0.001, velocity));
        fall = pole (brass ? 0.011 : 0.007);
        open = pole (std::lerp (jet ? 0.007 : 0.004, 0.00045, velocity));
        // Let air enter on the first sample. Harder attacks open the
        // tongue faster without adding a silent pressure preload.
        aperture = 0;
    }

    double step (double pressure, double target) noexcept
    {
        if (target <= 0) return pressure * (1 - fall);
        aperture += open * (1 - aperture);
        return pressure + rise * (target - pressure);
    }

    double opening() const noexcept { return aperture; }

private:
    double rise {}, fall {}, open {}, aperture {};
};
