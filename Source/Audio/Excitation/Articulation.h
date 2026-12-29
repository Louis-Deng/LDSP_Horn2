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
        rise = pole (std::lerp (brass ? 0.029 : 0.020, jet ? 0.006 : 0.004, velocity));
        fall = pole (brass ? 0.011 : 0.007);
        open = pole (std::lerp (jet ? 0.007 : 0.004, 0.0008, velocity));
        hold = int (rate * std::lerp (0.001, brass ? 0.010 : 0.006, velocity));
        aperture = 0;
    }

    double step (double pressure, bool blowing) noexcept
    {
        if (!blowing) return pressure * (1 - fall);
        if (hold > 0) --hold;
        else aperture += open * (1 - aperture);
        return pressure + rise * (1 - pressure);
    }

    double opening() const noexcept { return aperture; }

private:
    int hold {};
    double rise {}, fall {}, open {}, aperture {};
};
