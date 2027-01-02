#pragma once
#include "ModernSlides.h"
#include "ConcertValves.h"
#include "Saxophones.h"
#include "DoubleReed.h"
#include "Flute.h"
#include "ExtendedClarinets.h"
#include "SpecialistClarinets.h"
#include "../Bore/Bore.h"
#include <initializer_list>

namespace Instruments
{
struct Cylinder { double lengthMm, diameterMm; };
enum class Source { manual, jet, reed, lip, stopped };
struct Preset { Source source; const char* label; std::initializer_list<Cylinder> sections; double inputMm = 0, outputMm = 0; };

// Presets in persistent ID order. See todo/plan.md for sources and reductions.
inline constexpr Preset bank[] {
    { Source::manual, "Custom", {} },
    { Source::jet, "Lissieu flute", { { 519.4, 16 } }, 17 },
    { Source::jet, "Assisi flute", { { 307, 19.2 }, { 290, 15.7 } }, 17 },
    { Source::jet, "Haka flute", { { 339.5, 18.5 }, { 322.5, 16.7 } }, 17 },
    { Source::reed, "Clarinet body", { { 77, 14.8 }, { 28.5, 14.7 }, { 35, 15.05 }, { 340, 14.5 }, { 33.5, 14.8 },
                         { 39, 16 }, { 13.2, 17.65 }, { 19.8, 20.3 }, { 66, 41.1 } } },
    { Source::reed, "Soprano sax", { { 20, 12.8 }, { 24, 7.2 }, { 590, 27.12 }, { 50, 49.5 }, { 27, 72 } } },
    { Source::reed, "Oboe cone", { { 24, 4.1 }, { 46, 3.375 }, { 212, 7.4 }, { 235, 14.15 }, { 63, 20 }, { 32, 26 } } },
    // Carter 4896 and 5946. Cup, throat, backbore, mouthpipe, legs
    // and bow, receiver, neck and bell. See todo/trombones.md.
    { Source::lip, "Franck tenor", {
        { 26.5, 22.8 }, { 9.5, 5.2 }, { 46, 8.4 }, { 20, 10.2 },
        { 741, 9.4 }, { 105, 10.4 }, { 741, 9.4 }, { 28.5, 10.4 },
        { 365, 12.3 }, { 513, 34.5 }, { 140, 120 } } },
    { Source::lip, "Fiebig alto", {
        { 23, 20 }, { 9, 5 }, { 42, 8 }, { 20, 11.3 },
        { 525.5, 9.6 }, { 94, 10.4 }, { 525.5, 9.6 }, { 41.5, 10.4 },
        { 144, 11.9 }, { 447, 20.5 }, { 140, 102 } } },
    // Cork to first trill, then cylindrical body. See todo/flutes.md.
    { Source::jet, "Concert flute", { { 219, 16.65 }, { 436, 18.85 } }, 17 },
    { Source::jet, "Piccolo", { { 98, 10 }, { 172, 11.5 } }, 8 },
    { Source::reed, "English horn", { { 28, 4.4 }, { 28, 3.1 }, { 75, 4.6 }, { 299, 8.75 }, { 305, 15.05 }, { 95, 21.05 }, { 36, 35.5 }, { 32, 35 } } },
    { Source::reed, "Bassoon", { { 28, 7.45 }, { 27, 3.6 }, { 295, 6.9 }, { 482, 13.65 }, { 328, 18.4 }, { 45, 19.85 }, { 325, 22.25 }, { 612, 29.6 }, { 298, 35.4 } } },
    // Lip plane to bell. Cup, throat, backbore, leadpipe, tuning section,
    // three ports, return and two flare sections. See todo/valved-brass.md.
    { Source::lip, "Bb trumpet", { { 14, 16.46 }, { 6, 3.65 }, { 66, 8.7 },
        { 230, 11.65 }, { 250, 11.65 }, { 32, 11.65 }, { 32, 11.65 }, { 32, 11.65 },
        { 300, 12.3 }, { 318, 31 }, { 120, 123 } } },
    { Source::lip, "Horn in F", { { 27, 17.48 }, { 6, 3.98 }, { 35, 7.3 },
        { 620, 12 }, { 430, 12 }, { 44, 12 }, { 44, 12 }, { 44, 12 },
        { 1120, 21 }, { 1070, 45 }, { 260, 305 } } },
    { Source::lip, "BBb tuba", { { 35, 32.06 }, { 12, 8.1 }, { 53, 13 },
        { 570, 18.5 }, { 250, 18.5 }, { 60, 18.5 }, { 60, 18.5 }, { 60, 18.5 },
        { 2380, 52 }, { 1580, 165 }, { 440, 443 } } },
    { Source::reed, "Eb alto sax", Saxophones::alto<Cylinder> },
    { Source::reed, "Bb tenor sax", Saxophones::tenor<Cylinder> },
    { Source::lip, "Bb/F tenor trombone", ModernSlides::tenor<Cylinder> },
    { Source::lip, "Bass trombone", ModernSlides::bass<Cylinder> },
    CONCERT_VALVE_PRESET(20),
    CONCERT_VALVE_PRESET(21),
    CONCERT_VALVE_PRESET(22),
    CONCERT_VALVE_PRESET(23),
    CONCERT_VALVE_PRESET(24),
    CONCERT_VALVE_PRESET(25),
    CONCERT_VALVE_PRESET(26),
    CONCERT_VALVE_PRESET(27),
    CONCERT_VALVE_PRESET(28),
    { Source::reed, "Oboe d'amore in A", { {24.7,3.6}, {27,3.3}, {247.4,7.35}, {283.1,14.2}, {59,27.85}, {36.1,28} } },
    { Source::lip, "Eb alto trombone", ModernSlides::alto<Cylinder> },
    { Source::lip, "F contrabass trombone", ModernSlides::contrabass<Cylinder> },
    CONCERT_VALVE_PRESET(32),
    CONCERT_VALVE_PRESET(33),
    CONCERT_VALVE_PRESET(34),
    CONCERT_VALVE_PRESET(35),
    CONCERT_VALVE_PRESET(36),
    CONCERT_VALVE_PRESET(37),
    CONCERT_VALVE_PRESET(38),
    { Source::reed, "Eb baritone sax", Saxophones::baritone<Cylinder> },
    { Source::reed, "A clarinet", ClarinetFamily::a<Cylinder> },
    { Source::reed, "Eb clarinet", ClarinetFamily::eb<Cylinder> },
    { Source::reed, "Bb bass clarinet", ClarinetFamily::bass<Cylinder> },
    { Source::reed, "Contrabassoon", DoubleReed::contrabassoon<Cylinder> },
    { Source::jet, "G alto flute", Flute::altoTube<Cylinder>, 23 },
    { Source::jet, "C bass flute", Flute::bassTube<Cylinder>, 29 },
    { Source::reed, "F basset horn", ExtendedClarinets::basset<Cylinder> },
    { Source::reed, "Eb alto clarinet", ExtendedClarinets::alto<Cylinder> },
    { Source::reed, "Bb contrabass clarinet", ExtendedClarinets::contrabass<Cylinder> },
    { Source::reed, "Bass oboe", { {32,5.9}, {28,3.985}, {146,6.2}, {428,12}, {439,21.9}, {135,30.5}, {74,45} } },
    { Source::reed, "Heckelphone", { {34,7.6}, {24.5,4.82}, {179,8.25}, {433,16.7}, {450,30.1}, {110,41}, {61,61.5}, {51,57} } },
    { Source::reed, "C clarinet", SpecialistClarinets::c<Cylinder> },
    { Source::reed, "D clarinet", SpecialistClarinets::d<Cylinder> },
    { Source::reed, "A basset clarinet", SpecialistClarinets::basset<Cylinder> },
    { Source::reed, "Eb contra-alto clarinet", SpecialistClarinets::contra<Cylinder> },
    { Source::reed, "Bb bass sax", Saxophones::bass<Cylinder> },
    { Source::reed, "Eb sopranino sax", Saxophones::sopranino<Cylinder> },
    CONCERT_VALVE_PRESET(57),
    CONCERT_VALVE_PRESET(58)
};
inline constexpr double maxLengthMm = 6000.0;
inline constexpr int count = int (std::size (bank)) - 1;

// Fixed concert settings in persistent preset order. See todo/expansion-tuning.md.
// The five historical instruments retain their original reference.
inline constexpr float concertCents[] {
    0, 0, 0, 0, -16, 19, -8, 0, 0, -10, -36.5f, -8, -29, 25, -37, 18,
    // C1
    22, 35, 9, 15, -20, 46, -5, 35, 30, 15, -25, -10, -20, 5, -10, 20,
    50, 42, 50, 8, 50, -15, -15,
    // C2
    1, 2, 7, -12, -10, -13, -16, -21, -20, -31,
    // C3
    -40, 2, 10, 13, 8, 7, -1, 17, 20, 26
};
static_assert (std::size (concertCents) == std::size (bank));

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
