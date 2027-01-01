#pragma once

#include "../Instruments/InstrumentPresets.h"
#include "ToneHoles.h"
#include "AcousticGeometry.h"

namespace PlayingBore
{
static_assert (Instruments::count + 1 == Technique::maps.size());

// The factory slide starts after the mouthpiece and mouthpipe.
inline std::size_t variableSection (int map, std::size_t count)
{
    if (Technique::slideMap (map) && count == 11) return 4;
    if (Technique::valveMap (map) && count == 11) return 5;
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
    mount.acoustic = map > 0 && map <= Instruments::count;
    mount.embouchure = mount.acoustic && type == Source::jet;
    const bool factory = mount.acoustic && AcousticGeometry::matchesBody (sections, map);
    if (factory && type == Source::reed)
        mount.registerMask = map == 4 ? Clarinet::speaker : Saxophones::uses (map) ? Saxophones::registers (map)
                           : DoubleReed::uses (map) ? DoubleReed::registers (map) : 0;
    if (map == 12 && mount.registerMask && (note.openMask & 2u))
        mount.flickVent = 1;
    // Fixed broadband preamp trims for the small double-reed inlets
    // and strong lateral jet radiation. No dependence on key or register.
    if (factory)
        mount.microphoneGain = mount.embouchure ? 0.4
                             : DoubleReed::uses (map) ? 5.0 : 1.0;
    const auto index = factory ? AcousticGeometry::refine (sections, map)
                               : variableSection (map, sections.size());
    if (factory && mount.embouchure && Flute::uses (map))
    {
        // Equal-area ellipse and effective riser including radiation.
        const auto inlet = Flute::inlet (map);
        mount.aperture = inlet.depth * .001;
        const double diameter = std::sqrt (inlet.major * inlet.minor);
        sections.insert (sections.begin(), { mount.aperture, diameter * .0005 });
    }
    if (factory && Technique::valveMap (map))
    {
        mount.valveBody = map;
        mount.valveMask = int (note.valves);
    }
    if (factory && Technique::slideMap (map)) mount.slide = int (index);
    for (auto s : sections) mount.rest += s.length;
    mount.sounding = mount.rest;
    const double untuned = mount.rest;
    if (note.lengthRatio > 1)
    {
        const bool ports = factory && Technique::valveMap (map);
        const auto last = ports ? index + ConcertValves::ports (map) : mount.slide >= 0 ? index + 2 : index;
        for (std::size_t i = 0; i <= last; ++i) mount.loopEnd += sections[i].length;
        mount.extra = mount.rest * (note.lengthRatio - 1);
        if (factory && ModernSlides::uses (map))
            ModernSlides::extend (sections, index, map, note, mount);
        else if (mount.slide >= 0)
        {
            sections[index].length += mount.extra * .5;
            sections[last].length += mount.extra * .5;
        }
        else if (ports)
        {
            for (int v = 0; v < ConcertValves::ports (map); ++v)
                sections[index + 1 + v].length += mount.rest * Technique::valveExtension (map, note.valves, v);
        }
        else sections[index].length += mount.extra;
    }
    if (std::abs (cents) > 1e-9)
    {
        const double delta = mouthpieceDelta (mount.sounding + mount.extra, cents);
        double remaining = delta;
        // Move the tuning slide or barrel without changing the cup or reed.
        const std::size_t fixed = !factory ? 0 : mount.aperture > 0 ? 1 : type == Source::lip ? index
                                  : (map == 4 || Saxophones::uses (map)) ? 2 : DoubleReed::uses (map) ? 3 : 0;
        for (std::size_t i = fixed; i < sections.size(); ++i)
        {
            auto& section = sections[i];
            section.length = adjustedLength (section.length, remaining);
            if (std::abs (remaining) < 1e-12) break;
        }
        mount.rest += delta;
        mount.sounding += delta;
        if (mount.loopEnd > 0) mount.loopEnd += delta;
    }
    if (Technique::holeCount (map))
        ToneHoles::network (sections, mount, map, note, untuned, factory);
    return mount;
}
}
