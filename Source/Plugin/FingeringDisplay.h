#pragma once
#include "../Audio/Instruments/Technique.h"

// Editor only. Equivalent bore vents can move in groups under one key.
// Show the index, middle and ring contacts on each hand, in that order.
// X = down, - = up, H = partial. Thumb, little finger and side keys omitted.
namespace FingeringDisplay
{
struct Pattern
{
    char fingers[7] = "------";
};

// Main contacts by written semitone, using one common fingering per note.
// Reference: The Woodwind Fingering Guide, https://www.wfg.woodwind.org/
// Basic charts for Boehm flute and clarinet, sax, oboe and Heckel bassoon.
// The oboe alternate chart supplies the English horn's highest written F#.
inline constexpr Pattern flute[] {
    // C4
    { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXX-" }, { "XXXX--" },
    { "XXX--X" }, { "XXX---" }, { "XXX---" }, { "XX----" }, { "X--X--" }, { "X-----" },
    // C5
    { "X-----" }, { "------" }, { "-XXXXX" }, { "-XXXXX" }, { "XXXXX-" }, { "XXXX--" },
    { "XXX--X" }, { "XXX---" }, { "XXX---" }, { "XX----" }, { "X--X--" }, { "X-----" },
    // C6 to C7
    { "X-----" }, { "------" }, { "-XX---" }, { "XXXXXX" }, { "XX-XX-" }, { "X-XX--" },
    { "X-X--X" }, { "XXX---" }, { "-XX---" }, { "-X-X--" }, { "------" }, { "X-X---" },
    { "XXXX--" }
};
inline constexpr Pattern clarinet[] {
    // E3 to Bb4. The same main contacts recur a twelfth higher.
    { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXX-" },
    { "XXXX--" }, { "XXX-X-" }, { "XXX---" }, { "XXX---" }, { "XX----" }, { "XX----" },
    { "X-----" }, { "------" }, { "X-----" }, { "------" }, { "------" }, { "------" },
    { "------" }
};
inline constexpr Pattern sax[] {
    // Bb3 to C#5. Repeat from D4 for the octave register.
    { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" },
    { "XXXXX-" }, { "XXXX--" }, { "XXX-X-" }, { "XXX---" }, { "XXX---" }, { "XX----" },
    { "XX----" }, { "X-----" }, { "-X----" }, { "------" }
};
inline constexpr Pattern oboe[] {
    // Bb3 to B4
    { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" },
    { "XXXXX-" }, { "XXXXX-" }, { "XXXX--" }, { "XXX---" }, { "XXX---" }, { "XX----" },
    { "XX-X--" }, { "X-----" },
    // C5
    { "X--X--" }, { "HXXXXX" }, { "HXXXXX" }, { "HXXXXX" }, { "XXXXX-" }, { "XXXXX-" },
    { "XXXX--" }, { "XXX---" }, { "XXX---" }, { "XX----" }, { "XX-X--" }, { "X-----" },
    // C6 to F#6
    { "X--X--" }, { "-XXX--" }, { "HXX---" }, { "HXX-XX" }, { "HXX-XX" }, { "HX--XX" },
    { "XX-XX-" }
};
inline constexpr Pattern bassoon[] {
    // Bb1 to B2
    { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" },
    { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXXX" }, { "XXXXX-" },
    { "XXXXX-" }, { "XXXX--" },
    // C3
    { "XXX---" }, { "XXX---" }, { "XX----" }, { "X-X---" }, { "X-----" }, { "------" },
    { "HXXXXX" }, { "HXXXXX" }, { "HXXXXX" }, { "XXXXX-" }, { "XXXXX-" }, { "XXXX--" },
    // C4 to F4
    { "XXX---" }, { "XXX---" }, { "XX----" }, { "XX-XXX" }, { "X-XXXX" }, { "X-XXX-" }
};

inline Pattern lookup (int preset, const Technique::Note& note)
{
    const auto map = Technique::mapFor (preset);
    const int midi = note.concertMidi;
    if (!note.playable || !map.holes || midi < map.lowest || midi > map.highest) return {};
    if (preset <= 3)
    {
        // Directly covered holes. The optional seventh vent has its own key.
        Pattern result;
        for (unsigned i = 0; i < 6; ++i)
        {
            const unsigned bit = 1u << i;
            result.fingers[i] = note.halfMask & bit ? 'H' : note.openMask & bit ? '-' : 'X';
        }
        return result;
    }

    switch (preset)
    {
        case 4: return clarinet[(midi + 2 - 52) % 19];
        case 5:
        {
            const int written = midi + 2;
            if (written >= 86) return {}; // palm keys
            return sax[written - 58 - (written >= 74 ? 12 : 0)];
        }
        case 6:  return oboe[midi - 58];
        case 9:  return flute[midi - 60];
        case 10: return flute[midi - 12 - 60];
        case 11: return oboe[midi + 7 - 58];
        case 12: return bassoon[midi - 34];
        default: return {};
    }
}
}
