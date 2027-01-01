#include "../Source/Audio/Instruments/Technique.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>

int main()
{
    using namespace Technique;
    assert (!lookup (-1, 60).playable && !lookup (int (maps.size()), 60).playable);
    constexpr int expected[] { 128, 25, 25, 25, 33, 32, 32, 31, 31, 37, 30, 32, 32, 31, 31, 31, 32, 32, 35, 36, 36, 31, 36, 31, 31, 31, 36, 36, 36, 32, 31, 37, 35, 31, 31, 31, 31, 31, 36, 33, 33, 33, 37, 32, 37, 37, 37, 34, 37, 33, 33, 33, 33, 37, 34, 33, 33, 36, 36 };
    static_assert (std::size (expected) == maps.size());
    for (int id = 0; id < int (maps.size()); ++id)
    {
        int count = 0;
        assert (lookup (id, example (id)).playable);
        for (int key = -1; key <= 128; ++key)
        {
            const auto note = lookup (id, key);
            if (!note.playable) continue;
            ++count;
            constexpr int roots[] { 0, 62, 62, 62, 50, 56, 58, 34, 39, 60, 74, 52, 34, 46, 29, 22, 49, 44, 34, 34, 34, 48, 34, 46, 46, 34, 24, 29, 27, 56, 39, 29, 58, 50, 51, 34, 51, 39, 22, 36, 49, 55, 34, 22, 55, 48, 41, 42, 22, 45, 45, 52, 54, 45, 30, 32, 61, 34, 29 };
            assert (fundamentalMidi (id, key) == (id ? roots[id] : key));
            assert (key >= 0 && key <= 127);
            assert ((note.openMask >> holeCount (id)) == 0);
            assert ((note.halfMask & ~note.openMask) == 0);
            assert (note.air > 0 && note.tension >= 0 && note.tension <= 1);
            if (slideMap (id) || valveMap (id))
            {
                if (id >= 16)
                {
                    assert (note.lengthRatio >= 1 && note.valves < 32);
                    assert ((note.position != 0) == slideMap (id));
                    continue;
                }
                if (slideMap (id)) assert (note.position >= 1 && note.position <= 7);
                else assert (note.position == 0 && note.valves <= 7);
                const int fundamental = roots[id];
                // Combined valve paths are physically short of an ideal chromatic extension.
                constexpr int steps[] { 0, 2, 1, 3, 3, 5, 4, 6 };
                const int lower = slideMap (id) ? note.position - 1 : steps[note.valves];
                assert (fundamental + std::lround (12 * std::log2 (note.harmonic)) - lower == key);
            }
        }
        assert (count == expected[id]);
    }
    assert (lookup (1, 63).halfMask != 0);
    assert (lookup (2, 63).openMask == 64 && lookup (3, 75).openMask == 64);
    assert (lookup (2, 74).harmonic == 2 && lookup (2, 86).harmonic == 4);
    assert (lookup (4, 69).harmonic == 3 && lookup (4, 69).openMask == (lookup (4, 50).openMask | Clarinet::speaker));
    assert (lookup (5, 72).openMask == (lookup (5, 60).openMask | Soprano::body));
    assert (lookup (6, 74).harmonic == 2 && lookup (6, 86).harmonic == 2);
    assert (!lookup (13, 83).playable && lookup (13, 65).harmonic == 3);
    assert (lookup (7, 40).position == 7 && lookup (8, 51).position == 1);

    // Hold geometry and breath constant to check that key changes do not reseed the pressure history.
    HornVoice held, legato;
    for (auto* voice : { &held, &legato })
    {
        voice->prepare (48000);
        voice->noteOn (62, 0.8f, 1, lookup (1, 62));
    }
    for (int sample = 0; sample < 18240; ++sample)
    {
        if (sample == 8640) legato.noteOn (63, 0.8f, 1, lookup (1, 62));
        if (sample == 9600) legato.noteOff (62);
        assert (held.process (false, false) == legato.process (false, false));
    }
}
