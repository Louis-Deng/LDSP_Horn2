#pragma once
#include "ConcertValves.h"
#include <algorithm>
#include <array>

namespace Brass
{
// Opening and admittance are normalized to the inlet. The response
// describes how far the lips move under the filtered returning pressure.
// One setting per mechanical register, shared by all valve positions.
inline double coupling (int instrument, int band) noexcept
{
    if (ConcertValves::uses (instrument)) return ConcertValves::coupling (instrument, band);
    constexpr double response[][7] {
        { .88, .385, .385, .94, .94, .455, .455 }, // trumpet
        { .42, .38, .34, .65, .99, .99, .99 },    // horn
        { .425, .34, .95, .95, .95, .95, .95 }   // tuba
    };
    return instrument >= 13 && instrument <= 15
        ? response[instrument - 13][std::clamp (band, 2, 8) - 2] : .34;
}

inline constexpr std::size_t bands = 7;
struct Settings
{
    std::array<double, bands> response {};
    double gap = .018, travel = .0004, limit = .24, load = .018;
};

inline Settings defaults (int instrument)
{
    Settings settings;
    for (std::size_t i = 0; i < bands; ++i)
        settings.response[i] = coupling (instrument, int (i) + 2);
    return settings;
}
}
