#pragma once
#include <array>

namespace Soprano
{
// Axial coordinates in mm from the mouthpiece tip. The cone starts at
// 44 mm. Szwarcberg et al. Table 1 gives both octave vents from that seat.
// Main and palm drillings are estimates, see todo/soprano.md.
// Broad embouchure settings, shared within each playing range.
// The palm keys still use the second bore mode.
enum class Register { low, middle, octave, palm, neckOctave };
struct Response { double centre, damping, motion; };
inline constexpr Response response (Register band)
{
    switch (band)
    {
        case Register::low:    return { 220, 0.9, 1.85 };
        case Register::middle: return { 365, 1.1, 1.85 };
        case Register::neckOctave:
        case Register::octave: return { 860, 1.1, 1.85 };
        case Register::palm:   return { 1300, 0.42, 2.8 };
    }
    return {};
}

struct Hole { double x, radius, height; };
inline constexpr double length = 711;
inline constexpr std::array<Hole, 21> holes {{
    {84,.85,4}, {153,3.0,3}, {166,3.1,3}, {174,1.4,4},
    {181,3.3,3}, {196,3.4,3}, {210,4.8,3}, {228,5,3},
    {249,5.3,3.2}, {270,5.5,3.2}, {294,5.8,3.4}, {319,6,3.4},
    {345,6.5,3.5}, {373,6.8,3.5}, {401,7.2,3.6}, {430,7.6,3.6},
    {459,8,3.8}, {492,8.4,3.8}, {535,9,4}, {579,9.5,4}, {620,10,4}
}};
inline constexpr unsigned neck = 1u, body = 1u << 3, registers = neck | body;

// Count main keys from the bell, skipping the body octave vent.
inline constexpr unsigned key (int n) { return 1u << (n >= 18 ? 20 - n : 21 - n); }
inline constexpr unsigned fingering (int offset)
{
    const int step = offset < 16 ? offset : offset - 12;
    unsigned mask = offset < 16 ? 0 : offset < 23 ? body : neck;
    // Low C#, Eb and G# pads return to closed above their own fingerings.
    for (int n = 1; n <= step; ++n)
        if (n == step || (n != 3 && n != 5 && n != 10)) mask |= key (n);
    return mask;
}
}
