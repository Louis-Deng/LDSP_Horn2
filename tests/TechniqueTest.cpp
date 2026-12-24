#include "../source/audio-components/Technique.h"
#include <cassert>

int main()
{
    using namespace Technique;
    assert (!lookup (-1, 60).playable && !lookup (10, 60).playable);
    constexpr int expected[] { 128, 25, 25, 25, 33, 32, 32, 7, 31, 31 };
    for (int id = 0; id < 10; ++id)
    {
        int count = 0;
        assert (lookup (id, example (id)).playable);
        for (int key = -1; key <= 128; ++key)
        {
            const auto note = lookup (id, key);
            if (!note.playable) continue;
            ++count;
            assert (key >= 0 && key <= 127);
            assert ((note.openMask >> holeCount (id)) == 0);
            assert ((note.halfMask & ~note.openMask) == 0);
            assert (note.air > 0 && note.tension >= 0 && note.tension <= 1);
            if (id >= 8)
            {
                assert (note.position >= 1 && note.position <= 7);
                const int fundamental = id == 8 ? 34 : 39;
                assert (std::lround (fundamental + 12 * std::log2 (note.harmonic / note.lengthRatio)) == key);
            }
        }
        assert (count == expected[id]);
    }
    assert (lookup (1, 63).halfMask != 0);
    assert (lookup (2, 63).openMask == 64 && lookup (3, 75).openMask == 64);
    assert (lookup (2, 74).harmonic == 2 && lookup (2, 86).harmonic == 4);
    assert (lookup (4, 69).harmonic == 3 && lookup (4, 69).openMask == lookup (4, 50).openMask);
    assert (lookup (5, 72).openMask == lookup (5, 60).openMask);
    assert (lookup (6, 74).harmonic == 2 && lookup (6, 86).harmonic == 4);
    assert (!lookup (7, 75).playable && lookup (7, 81).harmonic == 3);
    assert (lookup (8, 40).position == 7 && lookup (9, 51).position == 1);
}
