#pragma once
#include "ClarinetFamily.h"
#include <initializer_list>

// Developed centre lines in mm. See todo/extended-clarinets.md for
// specimen anchors and estimates. The first cylinder replaces the inlet.
namespace ExtendedClarinets
{
constexpr bool uses (int id) { return id >= 46 && id <= 48; }

template <typename C> inline constexpr std::initializer_list<C> basset {
    {77,14.8}, {75,15.3}, {416,15.8}, {332,15.8}, {70,18.9}, {75,43}
};
template <typename C> inline constexpr std::initializer_list<C> alto {
    {86,16.5}, {114,16.75}, {430,17}, {245,17}, {60,20.5}, {80,51}
};
template <typename C> inline constexpr std::initializer_list<C> contrabass {
    {162,32.1}, {395,33}, {1140,33.9}, {190,33.9}, {824,33.9}, {179,40.95}, {220,106}
};

template <typename Map> constexpr Map map (int id)
{
    return id == 46 ? Map {41,77,28,53} : id == 47 ? Map {42,75,25,54} : Map {22,58,29,34};
}

constexpr unsigned registers (int id) { return id == 48 ? 1u | (1u << 28) : 1u; }

constexpr Clarinet::Hole hole (int id, int index)
{
    if (index == 28) return { 395, 2.8, 19 }; // upper speaker on the neck
    if (index >= 24)
    {
        constexpr Clarinet::Hole extension[][4] {
            { {758,7.1,5.8}, {803,7.4,6}, {852,7.7,6}, {905,8,6} },
            { {850,7.9,6} },
            { {2260,14,11}, {2395,14.5,11}, {2538,15,12}, {2690,15.5,12} }
        };
        return extension[id-46][index-24];
    }
    const auto h = Clarinet::holes[std::size_t (index)];
    const double scale = id == 46 ? 1.335 : id == 47 ? 1.50 : 4.0;
    const double width = id == 46 ? 15.8/14.5 : id == 47 ? 17/14.5 : 33.9/14.5;
    return { (h.x - Clarinet::origin) * scale, h.radius * width, h.height * width };
}

template <typename Tube, typename Cylinders> void refine (Tube& result, int id, const Cylinders& sections)
{
    const auto end = sections.end();
    for (auto it = sections.begin(); it != end-2; ++it)
        result.push_back ({ it->lengthMm * .001, it->diameterMm * .0005 });
    const auto taper = [&] (double length, double start, double finish, int slices)
    {
        for (int j = 0; j < slices; ++j)
            result.push_back ({ length * .001 / slices,
                                (start + (finish - start) * ((j + .5) / slices)) * .0005 });
    };
    const double throat = id == 46 ? 22 : id == 47 ? 24 : 48;
    taper ((end-2)->lengthMm, (end-3)->diameterMm, throat, 4);
    taper ((end-1)->lengthMm, throat, id == 46 ? 64 : id == 47 ? 78 : 164, 8);
}

template<class Note> inline void configure (int id, int midi, Note& note)
{
    const int step = midi - (id == 46 ? 41 : id == 47 ? 42 : 22);
    const int extra = id == 47 ? 1 : 4;
    note.openMask = ClarinetFamily::pads (step, extra, id == 48 ? 7 : 0);
    const bool upper = step >= extra + 19;
    // Relax the extension and low clarion. Use a firmer setting from
    // written F4 (throat) and E5 (upper clarion) through each break.
    note.bassRegister = step - extra < (upper ? 24 : 13);
    note.harmonic = upper ? 3 : 1;
    note.air = upper ? 1.08f : .91f;
    note.tension = upper ? .53f : .24f;
}

template<class Note> constexpr double centre (int id, const Note& note)
{
    const bool low = note.harmonic == 1;
    if (id == 46) return note.bassRegister ? (low ? 154 : 455) : (low ? 210 : 530);
    if (id == 47) return low ? 175 : (note.bassRegister ? 475 : 510);
    return note.bassRegister ? (low ? 55 : 154) : (low ? 65 : 178);
}
}
