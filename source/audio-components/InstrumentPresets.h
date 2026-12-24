#pragma once
#include "../../Source/audio-components/Bore.h"
#include <initializer_list>

namespace Instruments
{
struct Cylinder { double lengthMm, diameterMm; };
struct Preset { const char* label; std::initializer_list<Cylinder> sections; };

// Stable host IDs in display order. See todo/plan.md for sources and reductions.
inline constexpr Preset bank[] {
    { "Custom", {} },
    { "Lissieu flute", { { 502.4, 16 } } },
    { "Assisi flute", { { 290, 19.2 }, { 290, 15.7 } } },
    { "Haka flute", { { 322.5, 18.5 }, { 322.5, 16.7 } } },
    { "Clarinet body", { { 28.5, 14.7 }, { 35, 15.05 }, { 340, 14.5 }, { 33.5, 14.8 },
                         { 39, 16 }, { 13.2, 17.65 }, { 19.8, 20.3 } } },
    { "Soprano sax F4", { { 99, 12.21 }, { 99, 18.22 }, { 99, 24.24 }, { 99, 30.25 } } },
    { "Oboe cone", { { 115.5, 5.5 }, { 115.5, 8.5 }, { 128, 11.66 }, { 128, 14.99 } } },
    { "Lab trumpet", { { 3, 15.64 }, { 17.7, 9.645 }, { 65.3, 6.075 }, { 241, 11.64 },
                        { 147, 19.75 }, { 126, 48.25 } } },
    { "Franck tenor", { { 1659.5, 9.4 }, { 365, 12.3 }, { 513, 23.4 }, { 140, 77.25 } } },
    { "Fiebig alto", { { 1229, 9.6 }, { 185.5, 11.9 }, { 447, 16.2 }, { 140, 61.25 } } }
};
inline constexpr int count = int (std::size (bank)) - 1;

inline const char* name (int id) { return bank[id].label; }
inline int segmentCount (int id) { return int (bank[id].sections.size()); }
inline int lengthMm (int id)
{
    double total = 0;
    for (auto section : bank[id].sections) total += section.lengthMm;
    return int (std::round (total));
}

inline std::vector<Bore::Segment> geometry (int id)
{
    std::vector<Bore::Segment> result;
    result.reserve (bank[id].sections.size());
    for (auto section : bank[id].sections)
        result.push_back ({ section.lengthMm / 1000, section.diameterMm / 2000 });
    return result;
}
}
