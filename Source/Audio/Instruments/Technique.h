#pragma once

#include "Flute.h"
#include <array>
#include "Clarinet.h"
#include "Soprano.h"
#include "DoubleReed.h"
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
    Soprano::Register saxRegister = Soprano::Register::low;
    DoubleReed::Register reedRegister = DoubleReed::Register::low;
    int jetGroup = 0;
    unsigned halfMask = 0; // partially open subset of openMask
};

struct Map { int lowest, highest, holes, demo; };
inline constexpr std::array<Map, 16> maps {{
    { 0, 127, 0, 60 }, // Custom
    { 62, 86, 6, 72 }, { 62, 86, 7, 69 }, { 62, 86, 7, 67 }, // nominal D flutes
    { 50, 82, 24, 60 }, // B flat clarinet
    { 56, 87, 21, 65 }, // B flat soprano sax
    { 58, 89, 22, 67 }, // oboe
    { 40, 70, 0, 58 }, { 45, 75, 0, 63 }, // B flat tenor and E flat alto
    { 60, 96, 16, 72 }, { 74, 103, 13, 86 }, // C flute and piccolo
    { 52, 83, 22, 64 }, { 34, 65, 22, 46 }, // English horn and bassoon
    { 52, 82, 0, 58 }, { 35, 65, 0, 53 }, { 28, 58, 0, 46 } // three-valve subset
}};

inline constexpr bool slideMap (int id) { return id == 7 || id == 8; }
inline constexpr bool valveMap (int id) { return id >= 13 && id <= 15; }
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
        const float height = float (offset / 12) / 3.0f;
        // Dimensionless synthesis controls. Higher registers use a faster
        // jet and a more focused aperture, independent of note velocity.
        note.air = 0.86f + 0.16f * float (offset / 12) + 0.1f * height;
        note.tension = 0.18f + 0.60f * height;
    }
    else if (preset == 9 || preset == 10)
    {
        const int written = offset + (preset == 10 ? 2 : 0);
        note.jetGroup = written < 7 ? 0 : written < 14 ? 1 : written < 20 ? 2
                      : written < 26 ? 3 : written < (preset == 10 ? 30 : 32) ? 4 : 5;
        note.openMask = Flute::pads (written) & ((1u << map.holes) - 1u);
        note.harmonic = written < 14 ? 1 : written < 26 ? 2 : 4;
        note.tension = 0.2f * float (note.harmonic);
    }
    else if (preset == 5)
    {
        note.openMask = Soprano::fingering (offset);
        note.saxRegister = offset < 8 ? Soprano::Register::low
                         : offset < 16 ? Soprano::Register::middle
                         : offset < 28 ? Soprano::Register::octave : Soprano::Register::palm;
        note.harmonic = offset < 16 ? 1 : 2;
        note.air = offset < 16 ? 0.91f : 1.065f;
        note.tension = offset < 16 ? 0.24f : 0.485f;
    }
    else if (DoubleReed::uses (preset))
    {
        const bool upper = offset >= DoubleReed::breakAt (preset);
        using Band = DoubleReed::Register;
        note.reedRegister = !upper ? (offset < (preset == 12 ? 11 : 7) ? Band::low : Band::middle)
                                   : offset < 26 ? Band::octave : Band::high;
        note.openMask = DoubleReed::fingering (preset, offset);
        note.halfMask = note.openMask & DoubleReed::half (preset);
        note.harmonic = upper ? 2 : 1;
        note.air = upper ? .985f : .83f;
        note.tension = upper ? .585f : .34f;
    }
    else if (preset == 4)
    {
        const bool upper = offset >= 19;
        note.harmonic = upper ? 3 : 1;
        note.openMask = Clarinet::fingering (upper ? offset - 19 : offset) | (upper ? Clarinet::speaker : 0u);
        const float height = upper ? 19.0f / 24.0f : 0.0f;
        note.air = 0.91f + 0.15f * height + (upper ? 0.08f : 0.0f);
        note.tension = 0.24f + 0.49f * height;
    }
    else
    {
        // Nearest semitones for harmonics 2..8. Choose the shortest usable
        // tubing extension and avoid the flat seventh partial.
        constexpr int partials[] { 0, 0, 12, 19, 24, 28, 31, 34, 36 };
        const int fundamental = fundamentalMidi (preset, midi);
        for (int h = 2; h <= 8; ++h)
        {
            if (h == 7) continue;
            const int lower = fundamental + partials[h] - midi;
            if (lower < 0 || lower > 6) continue;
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
