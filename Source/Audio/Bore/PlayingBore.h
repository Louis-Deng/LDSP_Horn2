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

inline Bore::Mount configure (std::vector<Bore::Segment>& sections, int map,
                              int midi, Instruments::Source type)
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
    return mount;
}
}
