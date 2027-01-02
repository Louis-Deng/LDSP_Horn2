#pragma once
#include "ModernSlides.h"
#include "ConcertValves.h"
#include "Saxophones.h"

#include "Flute.h"
#include <array>
#include "ExtendedClarinets.h"
#include "SpecialistClarinets.h"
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
    bool bassRegister = false;
    unsigned halfMask = 0; // partially open subset of openMask
};

struct Map { int lowest, highest, holes, demo; };
inline constexpr std::array<Map, 59> maps {{
    { 0, 127, 0, 60 }, // Custom
    { 62, 86, 6, 72 }, { 62, 86, 7, 69 }, { 62, 86, 7, 67 }, // nominal D flutes
    { 50, 82, 24, 60 }, // B flat clarinet
    { 56, 87, 21, 65 }, // B flat soprano sax
    { 58, 89, 22, 67 }, // oboe
    { 40, 70, 0, 58 }, { 45, 75, 0, 63 }, // B flat tenor and E flat alto
    { 60, 96, 16, 72 }, { 74, 103, 13, 86 }, // C flute and piccolo
    { 52, 83, 22, 64 }, { 34, 65, 22, 46 }, // English horn and bassoon
    { 52, 82, 0, 58 }, { 35, 65, 0, 53 }, { 28, 58, 0, 46 }, // three-valve subset
    { 49, 80, 24, 58 },
    { 44, 75, 24, 53 },
    ModernSlides::map<Map> (18),
    ModernSlides::map<Map> (19),
    CONCERT_VALVE_MAP(20),
    CONCERT_VALVE_MAP(21),
    CONCERT_VALVE_MAP(22),
    CONCERT_VALVE_MAP(23),
    CONCERT_VALVE_MAP(24),
    CONCERT_VALVE_MAP(25),
    CONCERT_VALVE_MAP(26),
    CONCERT_VALVE_MAP(27),
    CONCERT_VALVE_MAP(28),
    { 56, 87, 22, 65 },
    ModernSlides::map<Map> (30),
    ModernSlides::map<Map> (31),
    CONCERT_VALVE_MAP(32),
    CONCERT_VALVE_MAP(33),
    CONCERT_VALVE_MAP(34),
    CONCERT_VALVE_MAP(35),
    CONCERT_VALVE_MAP(36),
    CONCERT_VALVE_MAP(37),
    CONCERT_VALVE_MAP(38),
    { 36, 68, 24, 46 },
    ClarinetFamily::map<Map> (40),
    ClarinetFamily::map<Map> (41),
    ClarinetFamily::map<Map> (42),
    { 22, 53, 22, 34 },
    { 55, 91, 15, 67 },
    { 48, 84, 15, 60 },
    ExtendedClarinets::map<Map> (46),
    ExtendedClarinets::map<Map> (47),
    ExtendedClarinets::map<Map> (48),
    { 45, 77, 24, 57 },
    { 45, 77, 23, 57 },
    SpecialistClarinets::map<Map> (51),
    SpecialistClarinets::map<Map> (52),
    SpecialistClarinets::map<Map> (53),
    SpecialistClarinets::map<Map> (54),
    { 32, 64, 25, 44 },
    { 61, 93, 25, 73 },
    CONCERT_VALVE_MAP(57),
    CONCERT_VALVE_MAP(58)
}};

inline constexpr bool clarinet (int id)
{
    return id == 4 || ClarinetFamily::uses (id) || ExtendedClarinets::uses (id) || SpecialistClarinets::uses (id);
}

inline constexpr bool slideMap (int id) { return ModernSlides::uses (id) || id == 7 || id == 8; }
inline constexpr bool valveMap (int id) { return ConcertValves::uses (id) || (id >= 13 && id <= 15); }

// Incremental lengths relative to the open tube. Combined valves
// retain the shortfall of fixed loops. No automatic slide corrections.
inline double valveExtension (int id, unsigned mask, int valve)
{
    if (ConcertValves::uses (id)) return ConcertValves::extension (id, mask, valve);
    constexpr double lengths[][4] {
        { 1400, 175, 85, 280 },
        { 3700, 450, 220, 740 },
        { 5500, 673, 327, 1065 }
    };
    if (!valveMap (id) || valve < 0 || valve >= 3 || !(mask & (1u << valve))) return 0;
    const auto& dimensions = lengths[id - 13];
    return dimensions[valve + 1] / dimensions[0];
}

// The editor has three port sections. Additional circuits share the
// third section and must not extend the return or the flare a second time.
inline double displayedValveExtension (int id, unsigned mask, int section)
{
    if (section < 5 || section > 7) return 0;
    double extension = valveExtension (id, mask, section - 5);
    if (section == 7)
        for (int v = 3; v < ConcertValves::ports (id); ++v)
            extension += valveExtension (id, mask, v);
    return extension;
}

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
    if (ModernSlides::uses (preset)) return ModernSlides::fundamental (preset);
    if (ConcertValves::uses (preset)) return ConcertValves::fundamental (preset);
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
    if (ModernSlides::uses (preset)) return ModernSlides::note<Note> (preset, midi);
    if (ConcertValves::uses (preset))
    {
        ConcertValves::configure (preset, midi, note);
        return note;
    }
    const int offset = midi - map.lowest;


    if (Flute::historical (preset))
    {
        // Six open-hole bits from head to foot. The seventh is the
        // normally closed foot key on Assisi and Haka.
        constexpr unsigned scale[] {
             0, 64, 32, 16, 48, 56,  4, 60, 34, 62, 57, 63,
             0, 64, 32, 16, 48, 56, 52, 60, 58, 62,  5, 63, 57
        };
        note.openMask = scale[offset];
        if (preset == 1 && offset % 12 == 1)
            note.openMask = note.halfMask = 32;
        if (preset != 1 && offset != 0 && offset != 12 && offset % 12 != 3)
            note.openMask |= 64;
        note.harmonic = 1 << (offset / 12);
        note.jetGroup = offset < 6 ? 0 : offset < 12 ? 1 : offset < 18 ? 2 : offset < 22 ? 3 : 4;
        note.tension = 0.2f * float (note.harmonic);
    }
    else if (preset == 9 || preset == 10 || Flute::low (preset))
    {
        const int written = offset + (preset == 10 ? 2 : 0);
        note.jetGroup = written < 7 ? 0 : written < 14 ? 1 : written < 20 ? 2
                      : written < 26 ? 3 : written < (preset == 10 ? 30 : 32) ? 4 : 5;
        note.openMask = Flute::pads (written) & ((1u << map.holes) - 1u);
        note.harmonic = written < 14 ? 1 : written < 26 ? 2 : 4;
        note.tension = 0.2f * float (note.harmonic);
    }
    else if (Saxophones::uses (preset))
    {
        note.openMask = Saxophones::fingering (preset, offset);
        const int written = offset - (preset == 39 ? 1 : 0); // Low-A extension
        note.saxRegister = written < 8 ? Soprano::Register::low
                         : written < 16 ? Soprano::Register::middle
                         : (preset == 17 || preset == 39 || preset == 55 || preset == 56) && written >= 23 && written < 28 ? Soprano::Register::neckOctave
                         : written < 28 ? Soprano::Register::octave : Soprano::Register::palm;
        note.harmonic = written < 16 ? 1 : 2;
        note.air = written < 16 ? 0.91f : 1.065f;
        note.tension = written < 16 ? 0.24f : 0.485f;
    }
    else if (DoubleReed::uses (preset))
    {
        const bool upper = offset >= DoubleReed::breakAt (preset);
        using Band = DoubleReed::Register;
        note.reedRegister = !upper ? (offset < ((preset == 12 || preset == 43) ? 11 : 7) ? Band::low : Band::middle)
                                   : offset < 26 ? Band::octave : Band::high;
        note.openMask = DoubleReed::fingering (preset, offset);
        note.halfMask = note.openMask & DoubleReed::half (preset);
        note.harmonic = upper ? 2 : 1;
        note.air = upper ? .985f : .83f;
        note.tension = upper ? .585f : .34f;
    }
    else if (ClarinetFamily::uses (preset))
        ClarinetFamily::configure (preset, midi, note);
    else if (ExtendedClarinets::uses (preset))
        ExtendedClarinets::configure (preset, midi, note);
    else if (SpecialistClarinets::uses (preset))
        SpecialistClarinets::configure (preset, midi, note);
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
        // tubing extension. Retain the natural seventh.
        constexpr int partials[] { 0, 0, 12, 19, 24, 28, 31, 34, 36 };
        const int fundamental = fundamentalMidi (preset, midi);
        for (int h = 2; h <= 8; ++h)
        {
            const int lower = fundamental + partials[h] - midi;
            if (lower < 0 || lower > 6) continue;
            note.harmonic = h;
            note.position = slideMap (preset) ? lower + 1 : 0;
            constexpr unsigned valveMasks[] { 0, 2, 1, 3, 6, 5, 7 };
            if (valveMap (preset))
            {
                note.valves = valveMasks[lower];
                for (int valve = 0; valve < 3; ++valve)
                    note.lengthRatio += valveExtension (preset, note.valves, valve);
            }
            else note.lengthRatio = std::exp2 (double (lower) / 12.0);
            note.tension = 0.21f + 0.105f * float (h - 2);
            note.air = 0.88f + 0.045f * float (h - 2);
            return note;
        }
        return {};
    }
    return note;
}
}
