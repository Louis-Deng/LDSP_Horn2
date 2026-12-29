#pragma once
#include <array>

// Debut, Kergomard & Laloë, Table 3 (arXiv physics/0309051).
// Distances in mm from the reed tip. Hole 24 is the speaker vent.
// The measured input impedance fixture substitutes a 77 mm straight
// cylinder for the first 89 mm, moving the acoustic origin by 12 mm.
namespace Clarinet
{
struct Hole { double x, radius, height; };
inline constexpr std::array<Hole, 24> holes {{
    {152.7,1.4,13}, {166.9,2.35,7.1}, {193.4,2.8,7.1}, {202.9,2.7,7.1},
    {213.2,2.55,7.2}, {230.4,2.4,6.4}, {238.9,3.9,10.8}, {241.3,2.35,6.8},
    {252.2,2.45,8.8}, {270.5,2.3,6.9}, {284.3,3.3,8.8}, {287.1,2.7,6.8},
    {289.3,2.85,6.9}, {308.2,3.95,7.4}, {318.8,2.4,7.2}, {348.9,3.55,6.5},
    {364.8,4.05,8.9}, {369.5,3.95,6.1}, {391,3.85,8.9}, {413.1,4.85,8.9},
    {445.6,5.4,6}, {472.9,6.1,5}, {504.9,5.6,5.2}, {543.7,5.8,4.4}
}};
inline constexpr double origin = 12, length = 664 - origin;
inline constexpr unsigned bit (int number) { return 1u << (24 - number); }
inline constexpr unsigned speaker = bit (24);

// Reconstructed Boehm linkages. Table 3 supplies the drillings, not a
// pad chart. Use the same open pads for paired twelfths, plus the speaker.
inline constexpr unsigned fingering (int step)
{
    constexpr auto low = bit (1) | bit (2) | bit (3);
    constexpr auto right = low | bit (5) | bit (6) | bit (7) | bit (8) | bit (9);
    constexpr auto left = right | bit (11) | bit (14) | bit (16);
    constexpr auto throat = left | bit (18) | bit (20);
    constexpr unsigned masks[] {
        0, bit (1), bit (1) | bit (2), low, low | bit (4),
        low | bit (5), low | bit (5) | bit (6), low | bit (5) | bit (6) | bit (7),
        right, right | bit (10), right | bit (11), right | bit (11) | bit (14),
        left, left | bit (17), left | bit (20), throat,
        throat | bit (21), throat | bit (23), throat | bit (23) | speaker
    };
    return masks[step];
}
}
