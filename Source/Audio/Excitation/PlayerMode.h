#pragma once
#include <cmath>
#include <numbers>

// Passive, broad register preference. A trapezoidal bandpass extracts
// motion from the returning wave and decays without bore feedback.
class PlayerMode
{
public:
    void setRegister (double centre, double rate, double bandwidth = 0.8) noexcept
    {
        damping = bandwidth;
        g = std::tan (std::numbers::pi * centre / rate);
    }

    bool enabled() const noexcept { return g > 0; }

    double step (double input, double ratio) noexcept
    {
        const double k = g * ratio;
        const double band = (velocity + k * (input - displacement))
                          / (1 + k * (k + damping));
        displacement += 2 * k * band;
        velocity = 2 * band - velocity;
        return damping * band;
    }

private:
    double damping = 0.8, g {}, velocity {}, displacement {};
};
