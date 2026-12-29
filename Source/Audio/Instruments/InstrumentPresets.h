#pragma once
#include "../Bore/Bore.h"
#include <initializer_list>

namespace Instruments
{
struct Cylinder { double lengthMm, diameterMm; };
enum class Source { manual, jet, reed, lip, stopped };
struct Preset { Source source; const char* label; std::initializer_list<Cylinder> sections; double inputMm = 0, outputMm = 0; };

// Presets in display order. See todo/plan.md for sources and reductions.
inline constexpr Preset bank[] {
    { Source::manual, "Custom", {} },
    { Source::jet, "Lissieu flute", { { 519.4, 16 } }, 17 },
    { Source::jet, "Assisi flute", { { 307, 19.2 }, { 290, 15.7 } }, 17 },
    { Source::jet, "Haka flute", { { 339.5, 18.5 }, { 322.5, 16.7 } }, 17 },
    { Source::reed, "Clarinet body", { { 77, 14.8 }, { 28.5, 14.7 }, { 35, 15.05 }, { 340, 14.5 }, { 33.5, 14.8 },
                         { 39, 16 }, { 13.2, 17.65 }, { 19.8, 20.3 }, { 66, 41.1 } } },
    { Source::reed, "Soprano sax", { { 20, 12.8 }, { 24, 7.2 }, { 590, 27.12 }, { 50, 49.5 }, { 27, 72 } } },
    { Source::reed, "Oboe cone", { { 134.5, 5.5 }, { 115.5, 8.5 }, { 128, 11.66 }, { 128, 14.99 } }, 19 },
    { Source::lip, "Franck tenor", { { 1659.5, 9.4 }, { 365, 12.3 }, { 513, 23.4 }, { 140, 77.25 } } },
    { Source::lip, "Fiebig alto", { { 1229, 9.6 }, { 185.5, 11.9 }, { 447, 16.2 }, { 140, 61.25 } } },
    // Nominal orchestral models, not measurements of historic specimens.
    // The nominal 660/295 mm half-wave spans included end effects.
    // With jet transit, wall dispersion and radiation explicit, shorten
    // both nominal headjoints by three inlet radii (shared empirical fit).
    { Source::jet, "Concert flute", { { 140, 18 }, { 510, 19 } }, 17 },
    { Source::jet, "Piccolo", { { 132.5, 11 }, { 155, 10 } }, 9 },
    { Source::reed, "English horn", { { 190, 6 }, { 200, 10 }, { 200, 14 }, { 200, 18 } } },
    { Source::reed, "Bassoon", { { 440, 5 }, { 700, 12 }, { 700, 23 }, { 700, 34 } } },
    { Source::lip, "Bb trumpet", { { 86, 9 }, { 1121, 11.64 }, { 147, 19.75 }, { 126, 48.25 } } },
    { Source::lip, "Horn in F", { { 300, 9 }, { 2400, 12 }, { 800, 24 }, { 200, 85 } } },
    { Source::lip, "BBb tuba", { { 500, 14 }, { 2500, 20 }, { 1800, 44 }, { 700, 114 } } }
};
inline constexpr double maxLengthMm = 6000.0;
inline constexpr int count = int (std::size (bank)) - 1;

// Use the retained instrument body even when editing changes its menu to
// Custom. The percentages span the accessible region, never the cork stub.
inline constexpr double pickupFraction (Source body, double percent)
{
    const double start = body == Source::reed ? 0.33 : body == Source::lip ? 0.85 : 0.0;
    return std::lerp (start, 1.0, std::clamp (percent, 0.0, 100.0) / 100.0);
}

inline const char* name (int id) { return bank[id].label; }
inline int segmentCount (int id) { return int (bank[id].sections.size()); }
inline double totalMm (int id)
{
    double total = 0;
    for (auto section : bank[id].sections) total += section.lengthMm;
    return total;
}

inline int lengthMm (int id) { return int (std::round (totalMm (id))); }

inline std::vector<Bore::Segment> geometry (int id)
{
    std::vector<Bore::Segment> result;
    result.reserve (bank[id].sections.size());
    for (auto section : bank[id].sections)
        result.push_back ({ section.lengthMm / 1000, section.diameterMm / 2000 });
    return result;
}
}
