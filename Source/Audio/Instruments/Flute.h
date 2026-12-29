#pragma once

namespace Flute
{
constexpr bool uses (int map) { return map == 9 || map == 10; }

// From the embouchure centre in mm. Rindel Table 1, Jupiter B foot.
// Piccolo stations and both sets of chimney heights are estimates.
struct Hole { double x, diameter, height; };
inline constexpr Hole concert[] {
    {202,6.5,3}, {218,6.5,3}, {236,6.5,3}, {267,13,3},
    {286,13,3}, {309,13,3}, {331,13,3}, {354,13,3},
    {378,13,3}, {404,13,3}, {430,13,3}, {460,13,3},
    {490,15,3.5}, {524,15,3.5}, {558,15,3.5}, {594,15,3.5}
};
inline constexpr Hole piccolo[] {
    {101,3.6,2}, {109,3.6,2}, {118,3.6,2}, {133.5,7.5,2},
    {143,7.5,2}, {154.5,7.5,2}, {165.5,7.5,2}, {177,7.5,2},
    {189,8.6,2}, {202,8.6,2}, {215,8.6,2}, {230,8.6,2}, {245,9.5,2}
};
constexpr Hole hole (int map, int index) { return map == 9 ? concert[index] : piccolo[index]; }

// Broad lip settings shared across each group of fingerings.
// Motion centre in Hz, pressure in kPa and lip-to-edge span in mm.
struct Jet { double centre, pressure, span; };
constexpr Jet jet (int map, int group)
{
    constexpr Jet flute[] { {330,.32,4.5}, {475,.4,4.5}, {710,.6,4}, {980,.76,3.6}, {1520,1,2.5}, {2080,1.25,1.55} };
    constexpr Jet small[] { {715,.62,3}, {995,.72,2.7}, {1420,.9,2.9}, {2080,1.1,2.1}, {2960,1.35,1.7}, {3200,1.5,1.6} };
    return map == 9 ? flute[group] : small[group];
}

// Acoustic openings in written order from C4. D5 and Eb5 vent
// through the C# pad. Upper cross fingerings retain the lower bore.
constexpr unsigned pads (int written)
{
    constexpr unsigned scale[] {
        0x8000,0xc000,0xe000,0xf000,0xf800,0xfc00,
        0xfa00,0xff00,0xff80,0xff40,0xff20,0xff30,0xff38,0xff3c
    };
    constexpr unsigned high[] {
        0xef04,0xf080,0xf840,0xfc20,0xf630,0xff08,0xff84,0xfcc4,0xfce2,0xff30,0x7c88
    };
    if (written < 14) return scale[written];
    if (written < 26) return scale[written - 12] | (written < 16 ? 4u : 0u);
    return high[written - 26];
}
}
