#pragma once
#include "../Instruments/Technique.h"
#include <algorithm>
#include <array>
#include <numbers>

// Relative amplitudes of partials 2..8 added at the pickup, outside
// the acoustic feedback loop. These are synthesis choices,
// not measured spectra. The clarinet favours odd partials, conical
// reeds retain the even ones, and harder lip closure adds upper partials.
class PickupTimbre
{
    using Weights = std::array<double, 7>;
    static constexpr Weights shapes[] {
        {}, // Unrestricted
        { -.15, .03 }, // Lissieu
        { -.09, .05 }, // Assisi
        { -.12, .01 }, // Haka
        { .04, .34, .02, .16, .01, .09 }, // clarinet
        { .34, .23, .13, .09, .05, .03, .02 }, // soprano sax
        { .39, .31, .21, .15, .10, .07, .05 }, // oboe
        { .28, .20, .14, .10, .08, .06, .04 }, // lab trumpet
        { .25, .13, .09, .06, .04, .03, .02 }, // tenor
        { .28, .16, .11, .08, .05, .03, .02 }, // alto
        { -.10, .04 }, // concert flute
        { -.16, .02 }, // piccolo
        { .35, .26, .16, .11, .07, .05, .03 }, // English horn
        { -.30, .23, .20, .15, .12, .08, .05 }, // bassoon
        { .30, .22, .17, .13, .09, .06, .04 }, // Bb trumpet
        { .24, .12, .06, .03, .02, .01 }, // horn
        { .25, .16, .10, .06, .04, .02, .01 } // tuba
    };
    static_assert (std::size (shapes) == Technique::maps.size());
    Weights weights {};
    struct History { double band {}, low {}; };
    std::array<History, 3> histories {};
    static constexpr double damping = 0.5;
    double g {}, scale {};
public:
    void configure (int map, double hz, double rate) noexcept
    {
        if (map <= 0 || static_cast<unsigned> (map) >= std::size (shapes)
            || hz <= 0 || hz >= 0.45 * rate)
        {
            *this = {};
            return;
        }
        // Retune the integrators in place to preserve legato phase.
        weights = shapes[static_cast<unsigned> (map)];
        g = std::tan (std::numbers::pi * hz / rate);
        scale = 1 / (1 + g * (g + damping));
        for (std::size_t i = 0; i < weights.size(); ++i)
        {
            const double frequency = hz * (2.0 + double (i));
            weights[i] *= std::clamp ((0.45 * rate - frequency) / (0.1 * rate), 0.0, 1.0);
        }
    }

    double process (std::size_t mic, double pressure, double breath) noexcept
    {
        if (scale <= 0) return pressure;
        // Trapezoidal state-variable filter. At the played frequency its
        // band and low outputs are in quadrature with equal amplitude.
        auto& h = histories[mic];
        const double band = scale * (h.band + g * (pressure - h.low));
        const double low = h.low + g * band;
        h.band = 2 * band - h.band;
        h.low = 2 * low - h.low;

        // Complex powers of the unit phasor keep the partials locked to
        // each microphone's local phase. A pressure node stays quiet.
        const double amplitude = std::sqrt (band * band + low * low + 1e-24);
        const double x = band / amplitude, y = low / amplitude;
        double real = x, imag = y, partials = 0;
        for (double weight : weights)
        {
            const double next = x * real - y * imag;
            imag = y * real + x * imag;
            real = next;
            partials += weight * real;
        }
        const double brightness = std::clamp (0.30 + 0.8 * breath, 0.0, 1.0);
        return pressure + brightness * damping * amplitude * partials;
    }
};
