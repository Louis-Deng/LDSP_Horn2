#pragma once
#include "Soprano.h"
#include <initializer_list>

namespace Saxophones
{
inline constexpr bool uses (int id) { return id == 5 || id == 16 || id == 17 || id == 39; }

// Schenkelaars survey, tip origin in mm. The last part of each flare is estimated.
template<class Cylinder>
inline constexpr std::initializer_list<Cylinder> alto {
    {44.3, 16.4}, {25.7, 16.1}, {65, 13.15}, {124, 18.75},
    {140, 27}, {158, 35.5}, {243, 47}, {121, 57}, {93, 70}, {61, 101}
};
template<class Cylinder>
inline constexpr std::initializer_list<Cylinder> tenor {
    {50.5, 20.4}, {21.5, 17.3}, {50, 12.75}, {125, 18.5},
    {78, 24.75}, {217, 32.25}, {290, 46}, {315, 63}, {151, 80}, {143, 119}
};
// Low-A baritone. Estimated unfolding with a long upper loop and a nearly
// parallel bell extension. The last pad vents that extension on low Bb.
template<class Cylinder>
inline constexpr std::initializer_list<Cylinder> baritone {
    {62, 22}, {32, 19}, {140, 16.25}, {200, 23.5}, {180, 32},
    {350, 44}, {400, 61}, {410, 81}, {265, 92}, {120, 103}, {101, 151}
};
inline constexpr double length (int id)
{
    return id == 39 ? 2260 : id == 16 ? 1075 : id == 17 ? 1441 : Soprano::length;
}

struct Station { double x, diameter; };
inline constexpr Station altoBore[] {
    {0,16.4},{44.3,16.4},{70,16.1},{70,11.8},{93,12},{117,13.5},
    {135,14.5},{151,16},{193,19},{209,20},{247,22},{259,23},
    {364,29},{399,31},{469,35},{557,40},{646,45},{732,50},
    {800,54},{859,57},{921,60},{1014,80},{1050,99},{1075,122}
};
inline constexpr Station tenorBore[] {
    {0,20.4},{50.5,20.4},{72,17.3},{72,12},{97,12.3},{122,13.5},
    {147,15.3},{172,17.3},{197,19.4},{222,21.4},{247,23.5},
    {276,24.6},{325,26},{361,28},{399,30},{466,34},{542,38},
    {586,40.4},{725,48},{832,54},{995,63},{1147,72},{1298,88},
    {1358,102},{1400,122},{1441,150}
};
inline constexpr Station baritoneBore[] {
    {0,22},{62,22},{94,19},{94,14.5},{163,15.8},{234,18},
    {334,23.5},{434,29},{614,35},{964,53},{1364,69},{1774,92},
    {1935,93},{2039,92},{2159,114},{2210,145},{2260,190}
};
template<class Tube>
inline void refine (Tube& result, int id)
{
    const auto append = [&] (const auto& stations)
    {
        auto a = stations[0];
        for (auto b : stations)
        {
            const auto dx = b.x - a.x;
            const int n = int (dx / 30) + 1;
            if (dx > 0)
                for (int i = 0; i < n; ++i)
                {
                    const auto diameter = a.diameter + (b.diameter - a.diameter) * (i + .5) / n;
                    result.push_back ({dx * .001 / n, diameter * .0005});
                }
            a = b;
        }
        result.back().radius = a.diameter * .0005;
    };
    if (id == 16) append (altoBore);
    else if (id == 39) append (baritoneBore);
    else append (tenorBore);
}

// Axial position, measured diameter and chimney length. Preserve separate
// side keys even when they are closed throughout the basic playing chart.
struct Drilling { double x, diameter, height; };
inline constexpr Drilling altoHoles[] {
    {131,2.5,4.9},{265,2.5,7.4},{276,12.3,2.3},{291,12.2,2.3},
    {305,12.2,2.3},{324,12.2,2.3},{344,9.3,2.3},{364,20.2,2.3},
    {375.5,18.8,2.3},{398.5,14.8,2.3},{434.5,20.9,2.3},{437.5,19,2.3},
    {468.5,25,2.3},{503.5,20.9,2.3},{537.5,21,2.3},{569,19.3,2.3},
    {576,29.6,2.3},{623.5,25,2.3},{667.5,34.8,2.3},{712,31.8,2.5},
    {757,34.1,2.5},{835,30.7,2.5},{886,38.2,2.2},{944,39,2.2}
};
inline constexpr Drilling tenorHoles[] {
    {177,2.5,5},{353,3,9},{354,12.5,2.2},{380,13,2.2},
    {408,13.5,2.2},{444,15.5,2.2},{465,11.5,2.2},{506,24.4,2.2},
    {525,23.1,2.2},{558,21.8,2.2},{600,21,2.5},{601,23.5,2.5},
    {645,30.2,2.5},{693,25,2.5},{744,25,2.5},{786,25.4,2.5},
    {791,33.6,2.6},{850,26.4,2.6},{910,39.5,2.6},{967,30.6,3.5},
    {1032,36.8,3},{1118,33.1,3},{1197,42,3.5},{1269,41.3,3.5}
};
// Estimated effective chimney dimensions, not an SX90 pad survey.
// The alternate side F# hole is omitted to keep 24 acoustic junctions.
inline constexpr Drilling baritoneHoles[] {
    {261,3,6.5},{470,3.7,10},{486,16,3.2},{524,16,3.2},
    {565,17,3.2},{603,18,3.2},{640,15,3.2},{719,27,3.2},
    {748,26,3.2},{801,27,3.2},{859,30,3.5},{868,24,3.5},
    {933,35,3.5},{1010,29,3.5},{1086,30,3.5},{1168,41,3.5},
    {1259,34,3.5},{1358,48,4},{1445,42,4},{1544,49,4},
    {1670,43,4.5},{1793,54,5},{1905,57,5},{2022,62,5}
};
inline constexpr Soprano::Hole hole (int id, int i)
{
    if (id == 5) return Soprano::holes[std::size_t (i)];
    const auto d = id == 39 ? baritoneHoles[i] : id == 16 ? altoHoles[i] : tenorHoles[i];
    return { d.x, d.diameter * .5, d.height };
}
inline constexpr unsigned registers (int id) { return id == 5 ? Soprano::registers : 3u; }
inline constexpr unsigned fingering (int id, int offset)
{
    if (id == 5) return Soprano::fingering (offset);
    if (id == 39)
    {
        if (offset == 0) return 0;
        --offset;
    }
    const int step = offset < 16 ? offset : offset - 12;
    unsigned mask = offset < 16 ? 0 : offset < 23 ? 2u : 1u;
    if (id == 39)
    {
        constexpr int keys[] {22,21,20,19,18,17,16,15,14,13,12,10,9,7,6,5,4,3,2};
        mask |= 1u << 23;
        for (int n = 1; n <= step; ++n)
            if (n == step || (n != 3 && n != 5 && n != 10))
                mask |= 1u << keys[n-1];
        return mask;
    }
    const int keys[] {23,22,21,20,19,18,17,16,14,13,12,id == 16 ? 10 : 11,9,7,6,5,4,3,2};
    for (int n = 1; n <= step; ++n)
        if (n == step || (n != 3 && n != 5 && n != 10))
            mask |= 1u << keys[n-1];
    return mask;
}
inline constexpr Soprano::Response response (int id, Soprano::Register band)
{
    if (band == Soprano::Register::neckOctave)
    {
        if (id == 39) return {279,.72,3.6};
        band = Soprano::Register::octave;
    }
    if (id == 39)
    {
        constexpr Soprano::Response bariReed[] {{63,.52,2.1},{127,1,1.9},{268,.83,2},{455,.29,5.5}};
        return bariReed[int (band)];
    }
    if (id == 16 || id == 17)
    {
        constexpr Soprano::Response altoReed[] {{150,.9,1.85},{245,1.1,1.85},{580,1.1,1.85},{870,.42,2.8}};
        constexpr Soprano::Response tenorReed[] {{108,.72,1.85},{185,1.1,1.85},{365,.85,1.85},{600,.34,4.3}};
        return (id == 16 ? altoReed : tenorReed)[int (band)];
    }
    return Soprano::response (band);
}
}
