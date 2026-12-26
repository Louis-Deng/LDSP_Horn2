#pragma once

#include <array>
#include <cmath>

namespace Technique
{
// Sounding MIDI at A440. The wind masks describe acoustic openings ordered
// from the input, not the fingers on a key mechanism. See todo/plan.md.
struct Note
{
    bool playable = false;
    int concertMidi = -1; // Unrestricted has no tuning target.
    unsigned openMask = 0;
    int harmonic = 1;
    float air = 1.0f, tension = 0.0f;
    double lengthRatio = 1.0;
    int position = 0; // slide, 1 = closed
    unsigned valves = 0; // bits 0, 1 and 2 are valves 1, 2 and 3
    unsigned halfMask = 0; // partially open subset of openMask
};

struct Map { int lowest, highest, holes, demo; };
inline constexpr std::array<Map, 17> maps {{
    { 0, 127, 0, 60 }, // Custom
    { 62, 86, 6, 72 }, { 62, 86, 7, 69 }, { 62, 86, 7, 67 }, // nominal D flutes
    { 50, 82, 18, 60 }, // B flat clarinet
    { 56, 87, 15, 65 }, // B flat soprano sax
    { 58, 89, 15, 67 }, // oboe
    { 74, 98, 0, 74 }, // valveless 600 mm lab trumpet, sparse partials
    { 40, 70, 0, 58 }, { 45, 75, 0, 63 }, // B flat tenor and E flat alto
    { 60, 96, 11, 72 }, { 74, 103, 11, 86 }, // C flute and piccolo
    { 52, 83, 15, 64 }, { 34, 65, 15, 46 }, // English horn and bassoon
    { 52, 82, 0, 58 }, { 35, 65, 0, 53 }, { 28, 58, 0, 46 } // three-valve subset
}};

inline constexpr bool slideMap (int id) { return id == 8 || id == 9; }
inline constexpr bool valveMap (int id) { return id >= 14 && id <= 16; }
inline constexpr Map mapFor (int preset)
{
    return preset >= 0 && preset < int (maps.size()) ? maps[static_cast<unsigned> (preset)]
                                                      : Map { 1, 0, 0, 60 };
}
inline constexpr int holeCount (int preset) { return mapFor (preset).holes; }
inline constexpr int example (int preset) { return mapFor (preset).demo; }

// Slide brass uses the first-position fundamental. Woodwinds use
// their lowest mapped note. Unrestricted playing retains direct MIDI pitch.
inline constexpr int fundamentalMidi (int preset, int midi)
{
    if (preset == 0) return midi;
    if (preset == 7) return 62;
    return mapFor (preset).lowest - (slideMap (preset) || valveMap (preset) ? 6 : 0);
}

inline Note lookup (int preset, int midi)
{
    const auto map = mapFor (preset);
    if (midi < map.lowest || midi > map.highest) return {};
    Note note;
    note.playable = true;
    if (preset == 0) return note;
    note.concertMidi = midi;
    const int offset = midi - map.lowest;
    const float height = float (offset) / float (map.highest - map.lowest);

    if (preset <= 3)
    {
        // Six-hole D scale, simplified forked accidentals. In these literals
        // the rightmost bit is the hole nearest the embouchure.
        constexpr unsigned scale[] {
            0b000000, 0b100000, 0b100000, 0b010000, 0b110000, 0b111000,
            0b000100, 0b111100, 0b010010, 0b111110, 0b111101, 0b111111
        };
        note.openMask = scale[offset % 12];
        if (offset % 12 == 1)
        {
            if (preset == 1) note.halfMask = 0b100000;
            else note.openMask = 1u << 6; // Assisi and Haka D sharp key
        }
        note.harmonic = 1 << (offset / 12);
        // Dimensionless synthesis controls. Higher registers use a faster
        // jet and a more focused aperture, independent of note velocity.
        note.air = 0.86f + 0.16f * float (offset / 12) + 0.1f * height;
        note.tension = 0.18f + 0.60f * height;
    }
    else if (preset == 10 || preset == 11)
    {
        const int opened = offset % 12;
        note.openMask = ((1u << opened) - 1u) << (map.holes - opened);
        note.harmonic = 1 << (offset / 12);
        note.air = (preset == 11 ? 0.94f : 0.86f) + 0.14f * float (offset / 12) + 0.1f * height;
        note.tension = 0.20f + 0.62f * height;
    }
    else if (preset <= 6 || preset == 12 || preset == 13)
    {
        // Equivalent chromatic tone holes. Clarinet opens the register vent
        // at the twelfth. Conical reeds repeat an octave higher from the
        // first register break and use a fourth partial for the high keys.
        const bool clarinet = preset == 4;
        const int shift = clarinet ? (offset >= 19 ? 19 : 0)
                                   : (offset >= 28 ? 24 : offset >= 16 ? 12 : 0);
        note.harmonic = shift == 19 ? 3 : (1 << (shift / 12));
        const int opened = offset - shift;
        note.openMask = ((1u << opened) - 1u) << (map.holes - opened);
        const bool doubleReed = preset == 6 || preset == 12 || preset == 13;
        note.air = (doubleReed ? 0.83f : 0.91f) + 0.15f * height
                   + (shift ? 0.08f : 0.0f);
        note.tension = (doubleReed ? 0.34f : 0.24f) + 0.49f * height;
    }
    else
    {
        // Nearest semitones for harmonics 2..8. Choose the shortest usable
        // slide position and avoid the flat seventh on the slide instruments.
        // The short lab trumpet has no valves, so only its natural series
        // is available. c/(2L) gives a nominal D4 fundamental.
        constexpr int partials[] { 0, 0, 12, 19, 24, 28, 31, 34, 36 };
        const bool variable = slideMap (preset) || valveMap (preset);
        const int fundamental = fundamentalMidi (preset, midi);
        for (int h = 2; h <= 8; ++h)
        {
            if (variable && h == 7) continue;
            const int lower = fundamental + partials[h] - midi;
            if (lower < 0 || lower > (variable ? 6 : 0)) continue;
            note.harmonic = h;
            note.position = slideMap (preset) ? lower + 1 : 0;
            constexpr unsigned valveMasks[] { 0, 2, 1, 3, 6, 5, 7 };
            if (valveMap (preset)) note.valves = valveMasks[lower];
            note.lengthRatio = std::exp2 (double (lower) / 12.0);
            note.tension = 0.21f + 0.105f * float (h - 2);
            note.air = 0.88f + 0.045f * float (h - 2);
            return note;
        }
        return {};
    }
    return note;
}
}
