#pragma once
#include <array>
#include <span>
#include <initializer_list>

namespace DoubleReed
{
inline constexpr bool uses (int id) { return id == 49 || id == 50 || id == 29 || id == 6 || id == 11 || id == 12 || id == 43; }

// Unfolded low-Bb contrabassoon, with a C bell. Details in todo/contrabassoon.md.
template<class Cylinder>
inline constexpr std::initializer_list<Cylinder> contrabassoon {
    {48,10}, {390,6.5}, {900,13.5}, {960,25}, {180,31.5}, {926,38},
    {175,44.5}, {952,51}, {165,57.5}, {620,62}, {184,68}
};
template<class Tube>
inline void refineContra (Tube& result)
{
    constexpr double ends[] {10,8.5,18.5,30.5,32.5,43.5,45.5,56.5,58.5,65.5,70.5};
    constexpr double lengths[] {48,390,900,960,180,926,175,952,165,620,184};
    for (unsigned i = 0; i < std::size (ends); ++i)
    {
        const auto start = i == 0 ? 10. : i == 1 ? 4.5 : ends[i-1];
        const int count = 1 + int (lengths[i] / 67);
        for (int j = 0; j < count; ++j)
        {
            const double diameter = start + (ends[i]-start) * (j + .5) / count;
            result.push_back ({lengths[i] * .001 / count, diameter * .0005});
        }
    }
    result.back().radius = ends[10] * .0005;
}

// Shared embouchure bands, independent of the bore and MIDI label.
enum class Register { low, middle, octave, high };
struct Response { double centre, damping, motion; };
inline constexpr Response response (int id, Register band)
{
    if (id == 49 || id == 50)
    {
        constexpr Response bass[] {{113,.54,11},{176,.64,6},{324,.78,4},{650,.55,5}};
        constexpr Response heckel[] {{106,.51,11},{162,.61,6},{315,.76,4},{570,.51,5}};
        return (id == 49 ? bass : heckel)[int (band)];
    }
    if (id == 43)
    {
        constexpr Response contra[] {{31,.33,9.6},{64,.45,5.6},{103,.5,4.6},{162,.48,4}};
        return contra[int (band)];
    }
    constexpr Response bands[][4] {
        { {225,0.60,13}, {320,0.74,9.9}, {490,0.81,6.6}, {1080,0.51,6.5} },
        { {267,0.56,13}, {380,0.75,6}, {732,0.74,4}, {1280,0.51,6.5} },
        { {190,0.63,13}, {270,0.72,6}, {492,0.9,4.3}, {913,0.50,6.7} },
        { {67,0.38,12}, {126,0.44,5.6}, {203,0.49,4.6}, {312,0.5,4} }
    };
    return bands[id == 29 ? 0 : id == 6 ? 1 : id == 11 ? 2 : 3][int (band)];
}

// From reed tip, in mm. Composite layouts, not original drilling charts.
// The three small register openings are excluded from the outlet marker.
struct Hole { double x, radius, height; };
using Layout = std::array<Hole, 22>;
inline constexpr Layout oboe {{
    {92,.55,4}, {127,.65,4}, {149,1.55,4}, {161,1.6,4}, {173,1.75,4},
    {182,1.25,4}, {189,2.2,4}, {202,2.3,4}, {215,2.4,4}, {231,2.5,4.5},
    {249,2.6,4.5}, {269,2.7,4.5}, {291,2.8,5}, {315,3,5}, {341,3.2,5},
    {369,3.4,5}, {397,3.5,5}, {427,3.8,5}, {457,4,5}, {487,4.2,5},
    {517,4.6,5}, {548,5,5}
}};
// Estimated Conservatoire drilling layout from the reed tip. See todo/oboe-amore.md.
inline constexpr Layout amore {{
    {107,.60,4.5}, {151,.70,4.5}, {185,1.6,4.5}, {199,1.7,4.5}, {211,1.9,4.5},
    {221,1.35,4.5}, {232,2.35,4.5}, {246,2.45,4.5}, {263,2.55,4.5}, {281,2.65,5},
    {303,2.8,5}, {327,2.95,5}, {354,3.05,5}, {383,3.2,5.5}, {415,3.45,5.5},
    {449,3.65,5.5}, {484,3.8,5.5}, {519,4.1,5.5}, {552,4.35,5.5}, {584,4.6,5.5},
    {612,4.9,5.5}, {644,5.3,5.5}
}};
inline constexpr Layout englishHorn {{
    {128,.65,5}, {174,.75,5}, {224,1.7,5}, {238,1.85,5}, {250,2,5},
    {260,1.45,5}, {273,2.5,5}, {292,2.6,5}, {310,2.7,5}, {332,2.8,5},
    {356,3,5}, {383,3.2,5}, {414,3.4,5}, {448,3.6,6}, {485,3.8,6},
    {526,4,6}, {568,4.2,6}, {611,4.4,6}, {656,4.6,6}, {701,4.8,6},
    {746,5,6}, {791,5.5,6}
}};
inline constexpr Layout bassoon {{
    {303,.38,4}, {425,.55,14}, {567,.8,22.4}, {632,2.75,22.4}, {692,3.95,27.4},
    {758,3.1,31.2}, {828,3.5,21.4}, {898,3.5,22.8}, {970,4.9,28.2},
    {1028,5.1,19.5}, {1093,5,20}, {1165,5.2,20}, {1218,5.5,20},
    {1285,5.8,20}, {1366,5.5,20}, {1450,4.95,23}, {1580,7.7,7},
    {1682,6.5,8}, {1793,8.8,7}, {1920,7.5,7}, {2077,7.5,6.1}, {2220,8,6}
}};
// Approximate shank speaker keys and main chimney stations along the
// folded path. Radius and effective chimney height in mm.
inline constexpr Layout contraHoles {{
    {581,.65,6}, {878,.9,11}, {1202,1.4,15}, {1430,5.5,17}, {1532,6.1,20},
    {1645,6.7,20}, {1769,7.1,21}, {1895,7.8,21}, {2036,8.4,22},
    {2178,8.6,21}, {2330,9.4,23}, {2494,10.2,23}, {2663,10.8,24},
    {2839,11.2,22}, {3026,11.4,21}, {3226,12.8,20}, {3443,13.2,19},
    {3674,14.3,16}, {3919,15.4,16}, {4182,16.6,13}, {4469,17.6,13}, {4771,18.1,11}
}};
// Low-A mechanisms. Stations from the reed tip in mm, including
// three octave vents on the Mönnig and two on the heckelphone.
inline constexpr std::array<Hole, 24> bassOboe {{
    {161,.8,6}, {193,.9,6}, {252,1,6}, {308,2.1,6}, {328,2.2,6}, {346,2.4,6},
    {364,1.9,6}, {380,3,6}, {406,3.2,6}, {436,3.45,6}, {468,3.6,6},
    {503,3.8,6}, {541,4,6}, {583,4.2,6}, {627,4.55,6}, {673,4.7,6.5},
    {722,5,6.5}, {774,5.25,6.5}, {831,5.65,6.5}, {891,6,6.5},
    {954,6.25,6.5}, {1018,6.7,7}, {1085,7.1,7}, {1154,7.6,7}
}};
inline constexpr std::array<Hole, 23> heckelphone {{
    {205,1,7}, {268,1.15,7}, {323,2.65,7}, {343,2.8,7}, {362,3,7},
    {381,2.5,7}, {398,3.75,7}, {426,4,7}, {456,4.35,7}, {490,4.6,7},
    {527,4.85,7}, {567,5.1,7}, {610,5.45,7}, {656,5.7,7}, {704,6,7},
    {756,6.25,7.5}, {811,6.6,7.5}, {868,7.1,7.5}, {930,7.5,7.5},
    {995,8,8}, {1063,8.4,8}, {1133,9,8}, {1207,9.6,8}
}};
inline constexpr std::span<const Hole> holes (int id)
{
    if (id == 49) return bassOboe;
    if (id == 50) return heckelphone;
    return id == 43 ? contraHoles : id == 29 ? amore : id == 6 ? oboe : id == 11 ? englishHorn : bassoon;
}
inline constexpr unsigned half (int id) { return id == 49 ? 64u : (id == 12 || id == 43) ? 4u : 32u; }
inline constexpr unsigned registers (int id) { return (id == 49 ? 7u : 3u) | half (id); }
inline constexpr int breakAt (int id) { return id == 49 || id == 50 ? 16 : id == 6 ? 15 : id != 12 && id != 43 ? 14 : 20; }

inline constexpr unsigned fingering (int id, int offset)
{
    if (offset < 0 || offset >= (id == 49 || id == 50 ? 33 : 32)) return 0;
    const bool upper = offset >= breakAt (id);
    const int step = upper ? offset - 12 : offset;
    unsigned mask = 0;
    int opened = 0;
    for (int i = int (holes (id).size()) - 1; opened < step; --i)
    {
        const unsigned bit = 1u << i;
        if (registers (id) & bit) continue;
        ++opened;
        // The normally closed Eb and G# keys close again above their notes.
        const int written = opened + (id == 11 || id == 29 ? 1 : id == 49 || id == 50 ? -1 : 0);
        if (id != 12 && id != 43 && opened < step && (written == 5 || written == 10)) continue;
        mask |= bit;
    }
    if (!upper) return mask;
    const int rise = offset - breakAt (id);
    if (rise < 3) return mask | half (id);
    if (id == 12 || id == 43) return mask | 1u | (rise < 9 ? 2u : 0u);
    if (id == 49) return mask | (rise < 8 ? 4u : rise < 14 ? 2u : 1u);
    return mask | (rise < 8 ? 2u : 1u);
}
}
