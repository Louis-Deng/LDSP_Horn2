#pragma once
#include <algorithm>

namespace Brass
{
// Opening and admittance are normalized to the inlet. The response
// describes how far the lips move under the filtered returning pressure.
// One setting per mechanical register, shared by all valve positions.
inline double coupling (int instrument, int band) noexcept
{
    constexpr double response[][7] {
        { .88, .385, .385, .94, .94, .455, .455 }, // trumpet
        { .42, .38, .34, .65, .99, .99, .99 },    // horn
        { .425, .34, .95, .95, .95, .95, .95 }   // tuba
    };
    return instrument >= 13 && instrument <= 15
        ? response[instrument - 13][std::clamp (band, 2, 8) - 2] : .34;
}
}
