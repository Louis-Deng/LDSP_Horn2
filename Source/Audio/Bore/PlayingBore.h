#pragma once

#include "../Instruments/InstrumentPresets.h"
#include "ToneHoles.h"

namespace PlayingBore
{
static_assert (Instruments::count + 1 == Technique::maps.size());

// The slide is the first cylinder in both Carter reductions. The valve
// block is the second cylinder in the orchestral brass reductions.
inline std::size_t variableSection (int map, std::size_t count)
{
    return Technique::valveMap (map) && count > 1 ? 1 : 0;
}

// Pulling out lengthens the column. Use the sounding path, including any
// valve loop, so the same cent setting works across different fingerings.
inline double mouthpieceDelta (double sounding, double cents)
{
    return sounding * (std::exp2 (-std::clamp (cents, -50.0, 50.0) / 1200.0) - 1.0);
}

// The mouthpiece can span several short cylinders in an edited bore.
// Consume the adjustment from the inlet outwards, keeping radii and
// positive lengths even when the first cylinder is shorter than the push.
inline double adjustedLength (double length, double& remaining)
{
    const double change = std::max (-0.95 * length, remaining);
    remaining -= change;
    return length + change;
}

inline Bore::Mount configure (std::vector<Bore::Segment>& sections, int map,
                              int midi, Instruments::Source type, double cents = 0)
{
    using Instruments::Source;
    Bore::Mount mount;
    // Pressure reflection at the drive plane. Negative for an opening,
    // positive for a valve. Keep a small loss at the stopped end.
    if (type == Source::manual || type == Source::jet || type == Source::stopped)
        mount.reflection = -0.96;
    else if (type == Source::reed)
        mount.reflection = 0.98;
    const auto note = Technique::lookup (map, midi);
    mount.stopped = type == Source::stopped && !note.openMask;
    if (sections.empty()) return mount;
    for (auto s : sections) mount.rest += s.length;
    mount.sounding = mount.rest * ToneHoles::soundingFraction (map, note.openMask, note.halfMask);
    ToneHoles::apply (sections, map, note.openMask, note.halfMask);
    if (note.lengthRatio > 1)
    {
        const auto index = variableSection (map, sections.size());
        for (std::size_t i = 0; i <= index; ++i) mount.loopEnd += sections[i].length;
        mount.extra = mount.rest * (note.lengthRatio - 1);
        sections[index].length += mount.extra;
    }
    if (std::abs (cents) > 1e-9)
    {
        const double delta = mouthpieceDelta (mount.sounding + mount.extra, cents);
        double remaining = delta;
        for (auto& section : sections)
        {
            section.length = adjustedLength (section.length, remaining);
            if (std::abs (remaining) < 1e-12) break;
        }
        mount.rest += delta;
        mount.sounding += delta;
        if (mount.loopEnd > 0) mount.loopEnd += delta;
    }
    return mount;
}
}
