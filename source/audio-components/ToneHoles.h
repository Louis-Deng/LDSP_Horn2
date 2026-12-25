#pragma once

#include "../../Source/audio-components/Bore.h"
#include "Technique.h"

// Equivalent pressure-release vents, ordered from the input. These positions
// are synthesized from intervals, not measurements of the historic specimens.
namespace ToneHoles
{
// An open chimney adds a positive series inertance. Represent it as a
// cylinder of bore area and length t_eff * S_bore / S_hole. Assume a
// 0.5%-of-span effective chimney and a half-bore hole diameter.
inline constexpr double ventCorrection = 0.005 / (0.5 * 0.5);

inline double fraction (int preset, int hole)
{
    const int count = Technique::holeCount (preset);
    if (hole < 0 || hole >= count) return 1.0;
    constexpr int fluteSteps[] { 11, 9, 7, 5, 4, 2, 1 };
    const int steps = preset <= 3 ? fluteSteps[hole] : count - hole;
    return std::exp2 (-double (steps) / 12.0) - ventCorrection;
}

// Returns the hole count for a closed fingering.
inline int firstOpen (int preset, unsigned openMask)
{
    const int count = Technique::holeCount (preset);
    int first = 0;
    while (first < count && !(openMask & (1u << first))) ++first;
    return first;
}

inline double soundingFraction (int preset, unsigned openMask, unsigned halfMask)
{
    const auto first = firstOpen (preset, openMask);
    if (first == Technique::holeCount (preset)) return 1.0;

    double ratio = fraction (preset, first) + ventCorrection;
    // The seventh vent is a normally closed D-sharp key.
    const bool fork = first + 1 < 6 && !(openMask & (1u << (first + 1)));
    // Use the map's one-semitone flattening for partial and forked vents
    // in lieu of solving the full downstream network.
    if (preset <= 3 && (fork || (halfMask & (1u << first))))
        ratio *= std::exp2 (1.0 / 12.0);

    return ratio;
}

// Work on a private copy of the active section list on the builder thread.
// The first open vent terminates the column. Closed holes have no shunt.
inline void apply (std::vector<Bore::Segment>& active, int preset, unsigned openMask,
                   unsigned halfMask = 0)
{
    const double ratio = soundingFraction (preset, openMask, halfMask);
    if (ratio >= 1.0) return;
    double span = 0;
    for (auto section : active) span += section.length;
    double remaining = ratio * span;
    for (std::size_t i = 0; i < active.size(); ++i)
    {
        if (remaining <= active[i].length + 1e-12)
        {
            active[i].length = std::min (remaining, active[i].length);
            active.resize (i + 1);
            break;
        }
        remaining -= active[i].length;
    }
}
}
