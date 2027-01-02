#pragma once
#include <algorithm>
#include <cmath>
#include <iterator>
#include <cstddef>

// See todo/concert-valves.md for measured anchors and estimates.
namespace ConcertValves
{
struct Body
{
    const char* name;
    int fundamental, low, high;
    double length;
    double cup, rim, throatLength, throat, back, exit;
    double lead, tuning, port, bore, fourth, fifth;
    double returnEnd, bellStem, stemEnd, flare, bell;
    double loops[5];
    double returns[3]; // Additional compensation paths or F-side increments.

    constexpr double returnLength() const
    {
        return length - cup - throatLength - back - lead - tuning - 3 * port - bellStem - flare;
    }
};

inline constexpr Body data[] {
    // Double horn rests on the short B-flat side. Rotor 4 selects the F side.
    { "F/Bb double horn", 34,35,70,2750, 27,17.48,6,3.98,35,7.3, 530,340,54,12,12,0,
      20,750,45,260,305, {338,164,540,950,0}, {112,56,200} },
    { "C trumpet", 48,54,84,1250, 14,16.8,6,3.66,66,8.7, 204,190,32,11.73,0,0,
      12.4,304,32,117,123, {153,75,247}, {} },
    { "Bb euphonium", 34,35,70,2750, 28,26,9,7,56,11, 335,201,64,14.98,16.8,0,
      31,790,89,257,304, {337,164,533,923}, {113,55,179} },
    { "Bb cornet", 46,52,82,1390, 17,16.7,6,3.8,47,8.4, 244,211,32,11.9,0,0,
      14,346,35,127,125.5, {171,83,270}, {} },
    { "Bb flugelhorn", 46,52,82,1380, 22,17,7,4.5,50,9, 165,178,31,11,0,0,
      19.5,383,49,157,151.8, {169,82,268}, {} },
    { "Bb baritone horn", 34,40,70,2780, 24,24.5,8,6,58,10.5, 298,278,46,12,0,0,
      22,702,62,210,211, {341,165,539}, {} },
    { "CC contrabass tuba", 24,25,60,4900, 35,32,12,8.2,54,13, 588,326,79,19,20,23,
      53,1350,156,468,500, {600,292,950,1640,798}, {} },
    { "F bass tuba", 29,30,65,3700, 33,31,11,8,53,13, 480,275,76,19,20,20.5,
      40,1150,125,354,420, {453,220,718,1239,605}, {} },
    { "Eb bass tuba", 27,28,63,4120, 33,31.5,11,8,53,13, 505,346,78,17.3,18.5,0,
      46,1180,134,397,432, {505,245,800,1380}, {169,82,268} },
    // Piccolo A leadpipe is selected by bit 4. Its extra run is lumped at the equal-bore block.
    { "Bb/A piccolo trumpet", 58,60,94,698, 11,16,5,3.55,47,8, 122,72,28,10.5,10.5,10.5,
      11.3,156,25,89,94, {86,42,136,234,42}, {} },
    { "D trumpet", 50,56,86,1118, 13,16.5,6,3.65,64,8.5, 194,182,30,11.65,0,0,
      12.2,262,30,113,123, {137,64,218}, {} },
    { "Eb trumpet", 51,57,87,1055, 13,16.5,6,3.65,64,8.5, 194,119,30,11.65,0,0,
      12.2,262,30,113,123, {129,64,205}, {} },
    { "Bb bass trumpet", 34,40,70,2780, 23,25,9,6.5,55,11, 393,360,45,14,0,0,
      16,632,52,202,210, {341,166,540}, {} },
    { "Eb soprano cornet", 51,57,87,1048, 16,16.3,6,3.7,46,8, 176,141,28,11.3,0,0,
      13.8,275,31,121,120, {128,62,204}, {} },
    { "Eb tenor horn", 39,45,75,2080, 23,19.8,7,5.2,51,9, 270,233,38,11.73,0,0,
      21,548,60,192,205, {255,124,404}, {} },
    { "Compensating BBb tuba", 22,23,58,5510, 36,32,12,8.1,53,13, 605,360,85,18.54,20,0,
      56,1625,174,461,483, {675,328,1069,1845}, {226,110,358} },
    // Alexander 108. Estimated developed sections and branches in todo/wagner-tubas.md.
    { "Bb tenor Wagner tuba", 34,35,70,2900, 27,17.48,6,3.98,35,7.3, 486,316,56,12.5,12.5,0,
      26,790,64,227,230, {355,172,563,971}, {} },
    // Alexander 111 with a descending fifth on the fourth rotor.
    { "F bass Wagner tuba", 29,30,65,3800, 27,17.48,6,3.98,35,7.3, 588,453,64,13.5,13.5,0,
      31,1030,74,260,250, {465,226,737,1890}, {} }
};

inline constexpr bool wagner (int id) { return id == 57 || id == 58; }
inline constexpr bool uses (int id) { return (id >= 20 && id <= 28) || (id >= 32 && id <= 38) || wagner (id); }
inline constexpr const Body& body (int id) { return data[wagner (id) ? id - 41 : id < 32 ? id - 20 : id - 23]; }
inline constexpr int fundamental (int id) { return body (id).fundamental; }
inline constexpr int ports (int id)
{
    return !uses (id) ? 3 : body (id).fifth ? 5 : body (id).fourth ? 4 : 3;
}

inline constexpr double extension (int id, unsigned mask, int v)
{
    if (!uses (id) || v < 0 || v >= ports (id) || !(mask & (1u << v))) return 0;
    const auto& b = body (id);
    return (b.loops[v] + (v < 3 && (mask & 8) ? b.returns[v] : 0.0)) / b.length;
}

template<class Note>
inline void configure (int id, int midi, Note& note)
{
    const auto& b = body (id);
    const bool longHorn = id == 20 && midi < 49;
    const bool longPipe = id == 32 && midi < 70;
    const int base = b.fundamental - (longHorn ? 5 : longPipe ? 1 : 0);
    // Written chromatic chart descending from each open register.
    constexpr unsigned normal[] { 0,2,1,3,6,5,7 };
    constexpr unsigned fourth[] { 0,2,1,3,6,8,10,9,11,14,13,15 };
    // F Wagner tuba uses 13 and 123 before the fifth-lowering rotor.
    constexpr unsigned wagnerBass[] { 0,2,1,3,6,5,7,8,10,11,14,15 };
    // Flat whole-step fifth alongside a perfect-fourth valve.
    constexpr unsigned five[] { 0,2,1,3,6,8,10,24,26,25,27,30 };
    constexpr int steps[] { 0,0,12,19,24,28,31,34,36 };
    for (int h = 2; h <= 8; ++h)
    {
        const int d = base + steps[h] - midi;
        if (d < 0 || d > (ports (id) == 3 || id == 20 ? 6 : 11)) continue;
        note.harmonic = h;
        note.valves = id == 58 ? wagnerBass[d]
                    : id == 26 || id == 27 ? five[d]
                    : (id == 20 || ports (id) == 3 ? normal[d] : fourth[d]);
        // Broad embouchure changes for the extended low register and
        // the lower part of the third partial, as on the modern slides.
        if (h == 2) note.bassRegister = d >= (id == 58 ? 4 : 5);
        else if (h == 3) note.bassRegister = d >= 4;
        else if (h == 4 && (id == 22 || id == 25 || id == 57)) note.bassRegister = d >= 3;
        if (longHorn) note.valves |= 8;
        if (longPipe) note.valves |= 16;
        for (int v = 0; v < ports (id); ++v) note.lengthRatio += extension (id, note.valves, v);
        note.tension = .21f + .105f * float (h - 2);
        note.air = .88f + .045f * float (h - 2);
        return;
    }
    note.playable = false;
}

// Mechanical response families shared across all combinations in a band.
template<class Note>
inline double centre (int id, const Note& note)
{
    // Mechanical lip resonances in Hz, in body order. A relaxed setting
    // spans the lower part of a register. Zero uses the regular setting.
    struct Response { double regular[7], relaxed[3]; };
    constexpr Response response[] {
        {{ 54,143,204,267,336,407,469 }, {}},           // double horn, short side
        {{ 158,323,434,574,757,899,1112 }, {0,281}},   // C trumpet
        {{ 77,154,205,268,345,407,476 }, {61,134,190}}, // euphonium
        {{ 145,274,390,531,675,802,973 }, {}},          // cornet
        {{ 145,274,390,547,675,802,964 }, {}},          // flugelhorn
        {{ 70,144,205,255,325,395,462 }, {0,0,190}},    // baritone horn
        {{ 43,89,112,150,192,228.8,272 }, {36,76}},       // CC tuba
        {{ 58,111,145,200,256,302,359 }, {46,97}},      // F tuba
        {{ 53,103,133,178,227,273,325 }, {42,89}},      // E-flat tuba
        {{ 288,571,824,1080,1390,2015,2093 }, {248,530}}, // piccolo trumpet
        {{ 185,355,500,663,873,1020,1275 }, {0,330}},   // D trumpet
        {{ 185,380,535,710,910,1070,1369 }, {0,355}},   // E-flat trumpet
        {{ 70,144,205,268,325,395,462 }, {}},           // bass trumpet
        {{ 185,380,535,710,910,1070,1369 }, {0,355}},   // soprano cornet
        {{ 97,194,260,361,469,536,646 }, {0,168}},      // tenor horn
        {{ 40,76,97,130.34,165,201,245 }, {32,69}},        // compensating tuba
        {{ 70,131,189,252,315,374,455 }, {53,0,185}},          // tenor Wagner tuba
        {{ 55,105,141,192,240,284,343 }, {42,101}}           // bass Wagner tuba
    };
    static_assert (std::size (response) == std::size (data));
    // The F side's third partial spans a separate, lower register.
    if (id == 20 && note.harmonic == 3 && (note.valves & 8u))
        return note.bassRegister ? 97 : 114;
    const auto& row = response[&body (id) - data];
    const auto index = std::clamp (note.harmonic, 2, 8) - 2;
    if (note.bassRegister && index < 3 && row.relaxed[index] > 0)
        return row.relaxed[index];
    return row.regular[index];
}

inline double coupling (int id, int band)
{
    if (id == 32 && band >= 7) return 1.7;
    if ((id == 33 || id == 34 || id == 36) && band == 8) return .68;
    constexpr double treble[] { .88,.385,.385,.94,.94,.455,.455 };
    constexpr double middle[] { .42,.38,.34,.65,.99,.99,.99 };
    constexpr double low[] { .425,.34,.95,.95,.95,.95,.95 };
    const auto* row = (id >= 26 && id <= 28) || id == 38 ? low
                    : wagner (id) || id == 20 || id == 22 || id == 25 || id == 35 || id == 37 ? middle : treble;
    return row[std::clamp (band,2,8)-2];
}

template<class Tube>
inline std::size_t refine (Tube& tube, int id)
{
    Tube result;
    const auto taper = [&] (int index, double from, double to, int count, double exponent)
    {
        for (int i = 0; i < count; ++i)
            result.push_back ({ tube[index].length / count, std::lerp (from, to, std::pow ((i+.5)/count, exponent)) });
    };
    if (id == 20 || wagner (id)) taper (0, tube[0].radius, tube[1].radius, 4, 1.);
    else for (double k : { 1.,.82,.54 }) result.push_back ({ tube[0].length / 3, tube[0].radius * k });
    result.push_back (tube[1]);
    taper (2, tube[1].radius, tube[2].radius, 5, 1.);
    taper (3, tube[2].radius, tube[3].radius, 12, 1.);
    const auto index = result.size();
    result.push_back (tube[4]);
    const auto& b = body (id);
    const double portLength = 3 * b.port * .001 / ports (id);
    for (int i = 0; i < ports (id); ++i)
        result.push_back ({ portLength, .0005 * (i == 4 ? b.fifth : i == 3 ? b.fourth : b.bore) });
    taper (8, result.back().radius, tube[8].radius, 20, 1.);
    taper (9, tube[8].radius, tube[9].radius, 28, 1.65);
    const double outlet = tube[10].radius * (id == 20 ? .8 : 1.);
    taper (10, tube[9].radius, outlet, 14, 2.7);
    result.back().radius = outlet;
    tube.swap (result);
    return index;
}
}

// Keep the initializer-list backing storage in the static preset bank.
#define CONCERT_VALVE_MAP(id) { ConcertValves::body(id).low, ConcertValves::body(id).high, 0, ConcertValves::fundamental(id) + 12 }
#define CONCERT_VALVE_PRESET(id) { Source::lip, ConcertValves::body(id).name, { \
    { ConcertValves::body(id).cup, ConcertValves::body(id).rim }, \
    { ConcertValves::body(id).throatLength, ConcertValves::body(id).throat }, \
    { ConcertValves::body(id).back, ConcertValves::body(id).exit }, \
    { ConcertValves::body(id).lead, ConcertValves::body(id).bore }, \
    { ConcertValves::body(id).tuning, ConcertValves::body(id).bore }, \
    { ConcertValves::body(id).port, ConcertValves::body(id).bore }, \
    { ConcertValves::body(id).port, ConcertValves::body(id).bore }, \
    { ConcertValves::body(id).port, ConcertValves::body(id).bore }, \
    { ConcertValves::body(id).returnLength(), ConcertValves::body(id).returnEnd }, \
    { ConcertValves::body(id).bellStem, ConcertValves::body(id).stemEnd }, \
    { ConcertValves::body(id).flare, ConcertValves::body(id).bell } } }
