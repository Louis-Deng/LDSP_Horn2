#pragma once
#include <initializer_list>

namespace Flute
{
constexpr bool historical (int map) { return map >= 1 && map <= 3; }
constexpr bool low (int map) { return map == 44 || map == 45; }
constexpr bool uses (int map) { return historical (map) || map == 9 || map == 10 || low (map); }

// C-foot reductions, cork included in section one. See todo/low-flutes.md.
template <typename Cylinder> inline constexpr std::initializer_list<Cylinder> altoTube {
    { 285, 23 }, { 540, 26 }
};
template <typename Cylinder> inline constexpr std::initializer_list<Cylinder> bassTube {
    { 406, 29 }, { 849, 32 }
};

// Aperture axes and effective depth including radiation, in mm.
// All three values for the two low flutes are estimates.
struct Aperture { double major, minor, depth; };
constexpr Aperture inlet (int map)
{
    switch (map)
    {
        case 1: return { 8, 7.8, 13 };
        case 2: return { 9.1, 8.2, 14 };
        case 3: return { 9.04, 8.53, 15 };
        case 9: return { 11.6, 10.3, 15 };
        case 44: return { 14.6, 12.2, 18.2 };
        case 45: return { 16, 13, 21 };
        default: return { 7.6, 6.5, 7.8 };
    }
}

// From the embouchure centre in mm. Rindel Table 1, Jupiter B foot.
// Piccolo stations and both sets of chimney heights are estimates.
struct Hole { double x, diameter, height; };
inline constexpr Hole concert[] {
    {202,6.5,3}, {218,6.5,3}, {236,6.5,3}, {267,13,3},
    {286,13,3}, {309,13,3}, {331,13,3}, {354,13,3},
    {378,13,3}, {404,13,3}, {430,13,3}, {460,13,3},
    {490,15,3.5}, {524,15,3.5}, {558,15,3.5}, {594,15,3.5}
};
// Estimated G alto stations from the embouchure centre, in mm.
// The first three are vents; the larger foot keys include low C.
inline constexpr Hole alto[] {
    { 260, 8.5, 3.6 }, { 282, 8.5, 3.6 }, { 306, 9, 3.6 },
    { 349, 17, 4 }, { 374, 17, 4 }, { 404, 17, 4 },
    { 433, 17, 4 }, { 464, 17, 4 }, { 496, 17.5, 4 },
    { 530, 17.5, 4 }, { 565, 17.5, 4 }, { 605, 18, 4 },
    { 645, 19.3, 4.5 }, { 690, 19.3, 4.5 }, { 735, 19.3, 4.5 }
};
// The curved bass head is unfolded along its centreline.
inline constexpr Hole bass[] {
    { 398, 10, 4.5 }, { 430, 10, 4.5 }, { 467, 11, 4.5 },
    { 529, 19, 5 }, { 567, 19, 5 }, { 611, 19, 5 },
    { 656, 19.5, 5 }, { 703, 19.5, 5 }, { 750, 20, 5 },
    { 802, 20, 5 }, { 856, 20, 5 }, { 918, 21, 5 },
    { 978, 22, 5.5 }, { 1048, 22, 5.5 }, { 1117, 22, 5.5 }
};
inline constexpr Hole piccolo[] {
    {101,3.6,2}, {109,3.6,2}, {118,3.6,2}, {133.5,7.5,2},
    {143,7.5,2}, {154.5,7.5,2}, {165.5,7.5,2}, {177,7.5,2},
    {189,8.6,2}, {202,8.6,2}, {215,8.6,2}, {230,8.6,2}, {245,9.5,2}
};
// Fixed estimates from early flute proportions. See todo/early-flutes.md.
inline constexpr Hole lissieu[] {
    {210,6.5,4}, {244,6,4}, {277,5.8,4}, {331,6.5,4}, {365,6,4}, {398,5.5,4}
};
inline constexpr Hole assisi[] {
    {242,7,4.5}, {282,6.5,4.5}, {320,5.6,4.5}, {383,7,4.5},
    {422,6.4,4.5}, {459,5.6,4.5}, {515,6,4.5}
};
inline constexpr Hole haka[] {
    {270,7,4.5}, {313,6.5,4.5}, {356,5.6,4.5}, {426,7,4.5},
    {469,6.4,4.5}, {511,5.6,4.5}, {573,6,4.5}
};
constexpr Hole hole (int map, int index)
{
    switch (map)
    {
        case 1: return lissieu[index];
        case 2: return assisi[index];
        case 3: return haka[index];
        case 9: return concert[index];
        case 44: return alto[index];
        case 45: return bass[index];
        default: return piccolo[index];
    }
}

// Broad lip settings shared across each group of fingerings.
// Motion centre in Hz, pressure in kPa and lip-to-edge span in mm.
struct Jet { double centre, pressure, span; };
constexpr Jet jet (int map, int group)
{
    // Shared low, upper first, low second, upper second and high settings.
    constexpr Jet renaissance[] {
        {365,.34,4.5}, {545,.44,4}, {735,.6,3.6}, {980,.75,3}, {1240,.93,2.5}
    };
    constexpr Jet transitional[] {
        {310,.32,4.6}, {445,.4,4.4}, {610,.55,4}, {810,.68,3.6}, {1010,.85,3}
    };

    constexpr Jet longBore[] {
        {285,.3,4.8}, {410,.38,4.6}, {570,.52,4.2}, {755,.66,3.8}, {910,.83,3.2}
    };
    if (map == 1) return renaissance[group];
    if (map == 2) return transitional[group];
    if (map == 3) return longBore[group];
    constexpr Jet altoJet[] {
        { 245, .29, 5.8 }, { 355, .38, 5.7 }, { 530, .55, 5.1 },
        { 735, .70, 4.6 }, { 1140, .91, 3.2 }, { 1530, 1.08, 2.0 }
    };
    if (map == 44) return altoJet[group];
    constexpr Jet bassJet[] {
        { 164, .27, 8.1 }, { 240, .33, 8 }, { 355, .48, 7.1 },
        { 485, .60, 6.3 }, { 755, .80, 4.4 }, { 1040, .96, 2.8 }
    };
    if (map == 45) return bassJet[group];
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
