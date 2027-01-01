#pragma once

#include "Bore.h"
#include "../Instruments/InstrumentPresets.h"
#include "../Instruments/Technique.h"

// Physical drilling stations ordered from the inlet.
namespace ToneHoles
{
// An open chimney adds a positive series inertance. Represent it as a
// cylinder of bore area and length t_eff * S_bore / S_hole. Assume a
// 0.5%-of-span effective chimney and a half-bore hole diameter.
inline constexpr double ventCorrection = 0.005 / (0.5 * 0.5);

inline constexpr unsigned registerMask (int id)
{
    if (SpecialistClarinets::uses (id)) return SpecialistClarinets::registers (id);
    if (id == 4) return Clarinet::speaker;
    if (ClarinetFamily::uses (id)) return ClarinetFamily::registers (id);
    if (ExtendedClarinets::uses (id)) return ExtendedClarinets::registers (id);
    if (Saxophones::uses (id)) return Saxophones::registers (id);
    return DoubleReed::uses (id) ? DoubleReed::registers (id) : 0;
}

inline Clarinet::Hole clarinetHole (int id, int hole)
{
    if (SpecialistClarinets::uses (id)) return SpecialistClarinets::hole (id, hole);
    if (ClarinetFamily::uses (id)) return ClarinetFamily::hole (id, hole);
    if (ExtendedClarinets::uses (id)) return ExtendedClarinets::hole (id, hole);
    auto h = Clarinet::holes[std::size_t (hole)];
    h.x -= Clarinet::origin;
    return h;
}

inline double fraction (int preset, int hole)
{
    const int count = Technique::holeCount (preset);
    if (hole < 0 || hole >= count) return 1.0;
    if (Technique::clarinet (preset))
        return clarinetHole (preset, hole).x / Instruments::totalMm (preset);
    if (Saxophones::uses (preset)) return Saxophones::hole (preset, hole).x / Saxophones::length (preset);
    if (DoubleReed::uses (preset)) return DoubleReed::holes (preset)[std::size_t (hole)].x / Instruments::totalMm (preset);
    if (Flute::uses (preset))
        return Flute::hole (preset, hole).x / (Instruments::totalMm (preset) - Instruments::bank[preset].inputMm);
    return 1.0;
}

// Returns the hole count for a closed fingering.
inline int firstOpen (int preset, unsigned openMask)
{
    const int count = Technique::holeCount (preset);
    openMask &= ~registerMask (preset);
    int first = 0;
    while (first < count && !(openMask & (1u << first))) ++first;
    return first;
}

inline double soundingFraction (int preset, unsigned openMask, unsigned halfMask)
{
    const auto first = firstOpen (preset, openMask);
    if (first == Technique::holeCount (preset)) return 1.0;

    // The bend control estimates a span from the active opening.
    // The waveguide itself retains every chimney and the full foot.
    if (Flute::historical (preset))
    {
        const auto h = Flute::hole (preset, first);
        const double radius = h.diameter * .5;
        const double area = (halfMask & (1u << first)) ? .5 : 1.;
        const double boreRadius = Instruments::bank[preset].sections.begin()->diameterMm * .5;
        const double extension = (h.height + 1.4 * radius) * boreRadius * boreRadius / (radius * radius * area);
        return std::min (1., (h.x + extension) / (Instruments::totalMm (preset) - Instruments::bank[preset].inputMm));
    }
    return fraction (preset, first) + ventCorrection;
}

// Keep the complete downstream column and place a junction at every
// chimney. Fractions remain nominal where no measured layout is available.
// The same physical stations are used for every fingering of a given body.
inline void network (std::vector<Bore::Segment>& tube, Bore::Mount& mount, int map,
                     const Technique::Note& note, double length, bool factory)
{
    const auto add = [&] (double position, double opening, bool cork = false)
    {
        if (position <= 0 || position >= mount.rest) return;
        double start = 0;
        for (std::size_t i = 0; i < tube.size(); ++i)
        {
            const auto section = tube[i];
            const auto end = start + section.length;
            if (position > end + 1e-10) { start = end; continue; }
            const double radius = section.radius;
            if (position > start + 1e-10 && position < end - 1e-10)
            {
                tube[i].length = position - start;
                tube.insert (tube.begin() + std::ptrdiff_t (i + 1), { end - position, radius });
            }
            // Approximate pad cavity depth or physical chimney height.
            const double depth = cork ? Instruments::bank[map].inputMm * 0.001
                                      : std::clamp (0.45 * radius, 0.002, 0.008);
            const double width = cork ? radius : (mount.embouchure ? 0.65 : 0.50) * radius;
            mount.vents[std::size_t (mount.ventCount++)] = { position, width, depth, opening };
            return;
        }
    };
    // Represent the sealed headjoint stub at the nearest practical
    // junction downstream of the embouchure.
    if (mount.aperture > 0)
    {
        add (mount.aperture, 0, true);
        mount.vents[0].radius = tube[1].radius;
    }
    else if (factory && mount.embouchure) add (0.010, 0, true);
    const int count = Technique::holeCount (map);
    const double scale = length;
    for (int hole = 0; hole < count; ++hole)
    {
        const auto bit = 1u << hole;
        const double opening = !(note.openMask & bit) ? 0 : (note.halfMask & bit) ? 0.5 : 1;
        const auto prior = mount.ventCount;
        add (mount.aperture + fraction (map, hole) * (scale - mount.aperture) + (mount.rest - length), opening);
        if (mount.aperture > 0 && mount.ventCount > prior)
        {
            const auto drilling = Flute::hole (map, hole);
            auto& vent = mount.vents[std::size_t (prior)];
            vent.radius = drilling.diameter * .0005;
            vent.chimney = drilling.height * .001;
        }
        if (factory && DoubleReed::uses (map) && mount.ventCount > prior)
        {
            const auto& drilling = DoubleReed::holes (map)[std::size_t (hole)];
            auto& vent = mount.vents[std::size_t (prior)];
            vent.radius = drilling.radius * .001;
            vent.chimney = drilling.height * .001;
        }
        if (factory && Saxophones::uses (map) && mount.ventCount > prior)
        {
            const auto& drilling = Saxophones::hole (map, hole);
            auto& vent = mount.vents[std::size_t (prior)];
            vent.radius = drilling.radius * .001;
            vent.chimney = drilling.height * .001;
        }
        if (factory && Technique::clarinet (map) && mount.ventCount > prior)
        {
            const auto measured = clarinetHole (map, hole);
            auto& vent = mount.vents[std::size_t (prior)];
            vent.radius = measured.radius * .001;
            vent.chimney = measured.height * .001;
        }
    }
}
}
