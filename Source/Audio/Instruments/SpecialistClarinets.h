#pragma once
#include "ClarinetFamily.h"
#include <initializer_list>

// Unfolded acoustic paths from the equivalent inlet in mm.
// See todo/specialist-clarinets.md for catalogue anchors and estimates.
namespace SpecialistClarinets
{
constexpr bool uses (int id) { return id >= 51 && id <= 54; }

struct Stage
{
    double length, start, end;
    int cells;
};
using Path = std::array<Stage, 8>;
inline constexpr Path cPath {{
    {67,14.4,14.4,1}, {34.8,14,14,1}, {31.2,14.45,13.9,3}, {294,13.9,13.9,1},
    {32,13.9,14.5,2}, {32,14.5,16.2,3}, {21,16.2,21.4,2}, {70,21.4,56,8}
}};
inline constexpr Path dPath {{
    {60,13.6,13.6,1}, {26,13.2,13.2,1}, {25,13.9,13.3,2}, {259,13.3,13.3,1},
    {27,13.3,13.9,2}, {31,13.9,15.7,3}, {24,15.7,20.9,2}, {64,20.9,52,7}
}};
inline constexpr Path bassetPath {{
    {79,14.9,14.9,1}, {47.8,14.7,14.7,1}, {31.2,15.3,14.55,3}, {376,14.55,14.55,1},
    {157,14.55,14.85,5}, {44,14.85,17.35,3}, {34,17.35,23.7,4}, {81,23.7,62,9}
}};
inline constexpr Path contraPath {{
    {126,23.2,23.2,1}, {298,23.2,24.3,7}, {606,24.3,24.3,1}, {512,24.3,24.3,1},
    {170,24.3,25.7,5}, {84,25.7,32.5,5}, {95,32.5,50,6}, {129,50,140,12}
}};

template<class Cylinder> constexpr Cylinder average (Stage s)
{
    return { s.length, (s.start + s.end) * .5 };
}
template<class T, const Path& p>
inline constexpr std::initializer_list<T> sections {
    average<T> (p[0]), average<T> (p[1]), average<T> (p[2]), average<T> (p[3]),
    average<T> (p[4]), average<T> (p[5]), average<T> (p[6]), average<T> (p[7])
};
template<class T> inline constexpr auto c = sections<T, cPath>;
template<class T> inline constexpr auto d = sections<T, dPath>;
template<class T> inline constexpr auto basset = sections<T, bassetPath>;
template<class T> inline constexpr auto contra = sections<T, contraPath>;

template<class Tube> void refine (Tube& result, int id)
{
    const auto& path = id == 51 ? cPath : id == 52 ? dPath : id == 53 ? bassetPath : contraPath;
    for (auto s : path)
        for (int j = 0; j <= s.cells; ++j)
            result.push_back ({ s.length * (j == 0 || j == s.cells ? .0005 : .001) / s.cells,
                                (s.start + (s.end - s.start) * j / s.cells) * .0005 });
}

// Axial station, radius and effective chimney height in mm.
// First bit is the body speaker, then the 23 Boehm openings.
inline constexpr Clarinet::Hole cHoles[] {
    {125,1.35,12}, {138,2.2,6.7}, {161,2.65,6.7}, {169,2.55,6.7},
    {178,2.4,6.7}, {194,2.35,6}, {201,3.7,10}, {204,2.25,6.4},
    {214,2.35,8.3}, {230,2.2,6.4}, {242,3.1,8.3}, {245,2.55,6.4},
    {247,2.75,6.4}, {264,3.7,6.9}, {273,2.3,6.7}, {300,3.4,6.1},
    {314,3.85,8.4}, {319,3.7,5.8}, {338,3.65,8.4}, {357,4.6,8.5},
    {386,5.1,5.7}, {410,5.75,4.8}, {438,5.3,4.9}, {472,5.5,4.2}
};
inline constexpr Clarinet::Hole dHoles[] {
    {111,1.25,11.7}, {122,2.15,6.3}, {143,2.5,6.3}, {151,2.45,6.3},
    {159,2.3,6.4}, {172,2.2,5.75}, {179,3.5,9.65}, {181,2.15,6.1},
    {190,2.25,7.9}, {205,2.1,6.2}, {216,3,7.9}, {218,2.45,6.1},
    {220,2.6,6.2}, {235,3.55,6.6}, {243,2.2,6.45}, {267,3.15,5.8},
    {279,3.7,8.05}, {283,3.6,5.6}, {300,3.5,8.1}, {318,4.4,8},
    {343,4.9,5.4}, {365,5.5,4.5}, {391,5.1,4.7}, {421,5.3,4}
};
inline constexpr Clarinet::Hole bassetHoles[] {
    {150,1.4,13}, {164,2.35,7}, {192,2.8,7.3}, {202,2.7,7.3},
    {213,2.55,7.45}, {231,2.4,6.5}, {240,3.95,10.8}, {243,2.4,6.9},
    {254,2.5,8.9}, {274,2.35,7}, {289,3.4,9}, {292,2.75,6.9},
    {294,2.9,7}, {314,4.05,7.6}, {325,2.5,7.35}, {357,3.6,6.6},
    {374,4.15,9}, {379,4,6.25}, {401,3.95,9.1}, {425,5,9},
    {460,5.5,6.3}, {489,6.25,5.3}, {523,5.9,5.4}, {564,6.1,4.8},
    {601,6.35,5.2}, {638,6.55,5.2}, {677,6.8,5.3}, {719,7.15,5.5}
};
inline constexpr Clarinet::Hole contraHoles[] {
    {484,2.25,19}, {521,4,12}, {601,4.8,12}, {630,4.7,12},
    {661,4.5,12}, {712,4.3,11}, {738,6.6,17}, {746,4.1,11},
    {779,4.3,14}, {834,4,11}, {875,5.6,14}, {884,4.7,11},
    {892,5,11}, {949,6.75,12}, {981,4.2,12}, {1070,6,11},
    {1118,7,14}, {1133,6.9,10}, {1197,6.7,14}, {1264,8.3,13},
    {1361,9.3,10}, {1443,10.6,9}, {1539,9.9,9}, {1658,10.4,8},
    {1771,11.5,8}, {351,2,17} // Low E vent and upstream automatic neck speaker.
};

constexpr Clarinet::Hole hole (int id, int index)
{
    return id == 51 ? cHoles[index] : id == 52 ? dHoles[index]
         : id == 53 ? bassetHoles[index] : contraHoles[index];
}

template<class Map> constexpr Map map (int id)
{
    return id == 51 ? Map {52,84,24,64} : id == 52 ? Map {54,86,24,66}
         : id == 53 ? Map {45,81,28,57} : Map {30,63,26,42};
}
constexpr unsigned registers (int id) { return id == 54 ? 1u | (1u << 25) : 1u; }

template<class Note> void configure (int id, int midi, Note& note)
{
    const int step = midi - (id == 51 ? 52 : id == 52 ? 54 : id == 53 ? 45 : 30);
    const int extra = id == 53 ? 4 : id == 54 ? 1 : 0;
    note.openMask = ClarinetFamily::pads (step, extra, id == 54 ? 5 : 0);
    const bool upper = step - extra >= 19;
    note.bassRegister = step - extra < (upper ? 24 : 13);
    note.harmonic = upper ? 3 : 1;
    note.air = upper ? 1.08f : .91f;
    note.tension = upper ? .53f : .24f;
}

template<class Note> constexpr double centre (int id, const Note& note)
{
    const bool low = note.harmonic == 1;
    if (id == 51) return low ? 288 : (note.bassRegister ? 805 : 903);
    if (id == 52) return low ? 323 : (note.bassRegister ? 882 : 1000);
    if (id == 53) return note.bassRegister ? (low ? 181 : 568) : (low ? 246 : 746);
    return note.bassRegister ? (low ? 78 : 218) : (low ? 100 : 238);
}
}
