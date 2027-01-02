#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <initializer_list>

namespace ModernSlides
{
// From the lip plane, in mm. See todo/modern-slides.md for the surveyed
// anchors and estimated centreline sections. The receiver includes ports.
template <typename C> inline constexpr std::initializer_list<C> tenor {
    { 24, 25.5 }, { 9, 7 }, { 53, 11.2 }, { 115, 12.8 },
    { 710, 13.89 }, { 112, 14.1 }, { 710, 13.89 }, { 65, 14.2 },
    { 320, 15.4 }, { 493, 45 }, { 169, 220 }
};
template <typename C> inline constexpr std::initializer_list<C> bass {
    { 27, 28 }, { 10, 7.5 }, { 52, 11.8 }, { 106, 13.5 },
    { 710, 14.3 }, { 120, 14.7 }, { 710, 14.3 }, { 105, 14.8 },
    { 273, 16.3 }, { 502, 48 }, { 175, 241 }
};
template <typename C> inline constexpr std::initializer_list<C> alto {
    { 21, 23.5 }, { 8, 6 }, { 47, 9.8 }, { 85, 11.4 },
    { 511, 11.95 }, { 91, 12.25 }, { 511, 12.45 }, { 40, 12.7 },
    { 206, 13.5 }, { 400, 36 }, { 140, 181.8 }
};
template <typename C> inline constexpr std::initializer_list<C> contrabass {
    { 30, 29.5 }, { 11, 8 }, { 55, 12.8 }, { 145, 14.1 },
    { 895, 14.9 }, { 137, 15.4 }, { 895, 14.9 }, { 118, 15.5 },
    { 603, 17.5 }, { 630, 55 }, { 201, 270 }
};

inline constexpr bool uses (int id) { return id == 18 || id == 19 || id == 30 || id == 31; }

template <typename Map> constexpr Map map (int id)
{
    if (id == 18) return { 36, 70, 0, 58 };
    if (id == 19) return { 35, 70, 0, 46 };
    if (id == 30) return { 45, 75, 0, 63 };
    return { 29, 65, 0, 41 };
}
inline constexpr int fundamental (int id) { return id == 30 ? 39 : id == 31 ? 29 : 34; }

inline constexpr double rest (int id) { return id == 30 ? 2060 : id == 31 ? 3720 : id == 19 ? 2790 : 2780; }

inline constexpr double loop (int id, unsigned mask)
{
    const double first = id == 31 ? 1880 : 930;
    const double second = id == 31 ? 710 : 725;
    return ((mask & 1) ? first : 0.) + ((mask & 2) ? second : 0.);
}

struct Range { int lowest, highest, holes, demo; };

template <typename Note> Note note (int id, int key)
{
    const auto range = map<Range> (id);
    if (key < range.lowest || key > range.highest) return {};
    Note result;
    result.concertMidi = key;
    // Each rotor state has its own conventional slide scale. Prefer open
    // registers when reachable, then the shortest suitable attachment.
    constexpr int partials[] { 0, 0, 12, 19, 24, 28, 31, 34, 36 };
    const int shift[] { 0, id == 31 ? 7 : 5, id == 31 ? 3 : 4, id == 31 ? 9 : 8 };
    const double length = rest (id);
    for (unsigned mask : { 0u, 2u, 1u, 3u })
    {
        if ((id == 30 && mask) || (id == 18 && mask > 1)) continue;
        // Use the F side for long low C-sharp and D on bass.
        if (id == 19 && mask == 2 && key <= 38) continue;
        for (int h = 2; h <= 8; ++h)
        {
            const int steps = fundamental (id) + partials[h] - shift[mask] - key;
            if (steps < 0 || steps > 6) continue;
            const double path = length + loop (id, mask);
            const double extra = path * (std::exp2 (steps / 12.) - 1.);
            if (extra > (id == 30 ? 890 : id == 31 ? 1330 : 1260)) continue;
            result.playable = true;
            result.valves = mask;
            result.bassRegister = (h == 2 && mask != 0) || (h == 3 && (steps >= 4 || mask != 0));
            result.position = steps + 1;
            result.harmonic = h;
            result.lengthRatio = (path + extra) / length;
            result.tension = .21f + .105f * float (h - 2);
            result.air = .88f + .045f * float (h - 2);
            return result;
        }
    }
    return {};
}

template <typename Note> double travel (int id, const Note& state)
{
    const double length = rest (id);
    return std::max (0., length * (state.lengthRatio - 1.) - loop (id, state.valves)) * .5;
}

template <typename Tube, typename Note, typename Mount>
void extend (Tube& body, std::size_t leg, int id, const Note& state, Mount& mount)
{
    // The return from the second slide leg enters the attachment. Treat
    // each constant-bore rotor loop as a fixed addition to this receiver.
    const double fixed = loop (id, state.valves) * .001;
    body[leg + 3].length += fixed;
    mount.rest += fixed;
    mount.sounding += fixed;
    mount.extra = std::max (0., mount.extra - fixed);
    body[leg].length += .5 * mount.extra;
    body[leg + 2].length += .5 * mount.extra;
}

template <typename Note> double centre (int id, const Note& state)
{
    // Relax the lower third-partial register on all four slides.
    if (state.bassRegister && state.harmonic == 3)
        return id == 30 ? 175 : id == 31 ? 97 : 131;
    if (state.bassRegister) return id == 31 ? 39 : id == 18 ? 61 : 58;
    const int band = state.harmonic;
    constexpr double settings[][7] {
        { 81, 146, 205, 268, 325, 382, 462 },
        { 76, 146, 205, 268, 325, 382, 462 },
        { 108, 200, 273, 353, 444, 539, 630 },
        { 54, 110, 155, 205, 249, 291, 342 }
    };
    return settings[id == 30 ? 2 : id == 31 ? 3 : id - 18][std::clamp (band, 2, 8) - 2];
}
}
