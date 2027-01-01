#pragma once
#include "Clarinet.h"
#include <algorithm>
#include <initializer_list>

namespace ClarinetFamily
{
inline constexpr bool uses (int id) { return id >= 40 && id <= 42; }

// Estimated equivalents from the mouthpiece substitution through the bell.
// Dimensions and hole coordinates share a single acoustic origin in mm.
template<class C> inline constexpr std::initializer_list<C> a {
    { 79,14.7 }, { 31,14.55 }, { 39,14.85 }, { 363,14.35 },
    { 41,14.65 }, { 40,16.1 }, { 27,20.4 }, { 71,41.5 }
};
template<class C> inline constexpr std::initializer_list<C> eb {
    { 58,13.6 }, { 22,13.55 }, { 24,13.8 }, { 251,13.5 },
    { 29,13.8 }, { 30,15.3 }, { 22,18.5 }, { 51,35.5 }
};
template<class C> inline constexpr std::initializer_list<C> bass {
    { 103,22.6 }, { 132,23 }, { 408,23.5 }, { 422,23.4 },
    { 288,24 }, { 84,28 }, { 82,38 }, { 108,82 }
};

template<class Map> inline constexpr Map map (int id)
{
    return id == 40 ? Map {49,81,24,61} : id == 41 ? Map {55,87,24,67} : Map {34,70,29,50};
}
inline constexpr double length (int id) { return id == 40 ? 691 : id == 41 ? 487 : 1627; }
inline constexpr unsigned registers (int id) { return id == 42 ? 1u | (1u << 28) : 1u; }

template<class Tube> inline void refine (Tube& result, int id)
{
    struct Stage { double length, from, to; int cells; };
    constexpr Stage rec[] { {79,14.7,14.7,1},{31,14.7,14.4,2},{39,15.35,14.35,3},
        {363,14.35,14.35,1},{41,14.35,14.95,3},{40,14.95,17.25,3},{27,17.25,23.55,2},{71,23.55,59.45,7} };
    constexpr Stage small[] { {58,13.6,13.6,1},{22,13.6,13.5,2},{24,14.1,13.5,2},
        {251,13.5,13.5,1},{29,13.5,14.1,2},{30,14.1,16.5,3},{22,16.5,20.5,2},{51,20.5,50.5,5} };
    constexpr Stage low[] { {103,22.6,22.6,1},{132,22.5,23.5,6},{408,23.5,23.5,1},
        {422,23.4,23.4,1},{288,23.4,24.6,6},{84,24.6,31.4,4},{82,31.4,44.6,5},{108,44.6,119.4,10} };
    const auto& path = id == 40 ? rec : id == 41 ? small : low;
    for (auto s : path)
        for (int i=0; i<=s.cells; ++i)
            result.push_back ({ s.length * (i == 0 || i == s.cells ? .0005 : .001) / s.cells,
                                (s.from + (s.to - s.from) * i / s.cells) * .0005 });
}

// Fixed drillings estimated from Boehm joint layout. See todo/clarinet-family.md.
inline constexpr Clarinet::Hole aHoles[] {
    {149,1.4,13},{165,2.35,7},{192,2.75,7.3},{202,2.65,7.3},
    {213,2.55,7.3},{231,2.4,6.5},{240,3.85,10.8},{243,2.4,6.9},
    {254,2.45,8.8},{274,2.4,6.9},{289,3.3,8.9},{292,2.8,7},
    {294,2.85,6.8},{314,4,7.5},{326,2.45,7.3},{357,3.6,6.5},
    {374,4.1,9},{379,4,6.1},{402,3.9,9},{426,4.9,8.7},
    {461,5.45,6.3},{490,6,5.5},{525,5.65,5.4},{566,5.9,4.6}
};
inline constexpr Clarinet::Hole ebHoles[] {
    {104,1.25,11},{114,2.2,6.2},{134,2.55,6.3},{141,2.35,6.2},
    {149,2.4,6.3},{161,2.15,5.8},{168,3.45,9},{171,2.1,5.9},
    {178,2.2,7.6},{192,2.1,5.8},{202,3,7.5},{205,2.5,6},
    {207,2.55,6.1},{219,3.5,6.4},{228,2.2,6.2},{250,3.15,5.9},
    {262,3.65,7.5},{266,3.55,5.5},{282,3.5,7.6},{298,4.4,7.7},
    {323,4.8,5.2},{344,5.45,4.8},{369,5.15,4.7},{399,5.25,4}
};
inline constexpr Clarinet::Hole bassHoles[] {
    {315,2,18},{323,3.9,12},{370,4.7,11},{386,4.6,11},
    {407,4.45,11},{441,4.3,10},{456,6.6,15},{463,4.2,10},
    {483,4.4,13},{520,4.1,10},{547,5.7,13},{554,4.8,11},
    {559,5,10},{598,6.7,12},{619,4.2,11},{679,6,10},
    {711,7.1,12},{721,6.8,10},{764,6.7,13},{808,8.2,12},
    {873,9,10},{927,10.2,9},{992,9.4,9},{1071,10,8},
    {1153,10.5,8},{1228,11,8},{1305,11.5,7},{1392,12,6},
    {219,1.85,16} // Neck speaker, placed last to keep the Boehm mask intact.
};
inline constexpr Clarinet::Hole hole (int id, int index)
{
    return id == 40 ? aHoles[index] : id == 41 ? ebHoles[index] : bassHoles[index];
}

// Step zero is the lowest physical key. Each added low note closes one
// extension pad. The speaker handoff is indexed by upper-register fingering.
inline constexpr unsigned pads (int step, int extra, int dualSwitch)
{
    const int written = step - extra;
    unsigned mask = 0;
    for (int i=0; i<extra; ++i)
        if (step >= extra - i) mask |= 1u << (24+i);
    if (written < 0) return mask;
    if (written < 19) return mask | Clarinet::fingering (written);
    const int upper = written - 19;
    const unsigned speaker = dualSwitch > 0 && upper >= dualSwitch ? 1u << (24+extra) : 1u;
    return mask | Clarinet::fingering (upper) | speaker;
}

template<class Note> inline void configure (int id, int midi, Note& note)
{
    const int step = midi - (id == 40 ? 49 : id == 41 ? 55 : 34);
    const int extra = id == 42 ? 4 : 0;
    note.openMask = pads (step,extra,id == 42 ? 5 : 0);
    const bool upper = step >= extra + 19;
    note.bassRegister = step - extra < 13; // below written F4
    note.harmonic = upper ? 3 : 1;
    note.air = upper ? 1.08f : .91f;
    note.tension = upper ? .53f : .24f;
}
template<class Note> inline constexpr double centre (int id, const Note& note)
{
    const auto harmonic = note.harmonic;
    return id == 42 ? (harmonic == 1 ? (note.bassRegister ? 105. : 135.) : 365.)
         : id == 41 ? (harmonic == 1 ? 348. : 950.)
                    : (harmonic == 1 ? 246. : 670.);
}
}
