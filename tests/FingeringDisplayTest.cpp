#include "../Source/Plugin/FingeringDisplay.h"
#include <cassert>
#include <string_view>

int main()
{
    int woodwinds = 0;
    for (int preset = 0; preset < int (Technique::maps.size()); ++preset)
        for (int midi = -1; midi <= 127; ++midi)
        {
            const auto note = Technique::lookup (preset, midi);
            const auto contacts = FingeringDisplay::lookup (preset, note);
            const std::string_view pattern (contacts.fingers);
            if (!note.playable || !Technique::holeCount (preset))
            {
                assert (pattern == "------");
                continue;
            }
            ++woodwinds;
            assert (pattern.size() == 6 && pattern.find_first_not_of ("X-H") == pattern.npos);
        }
    assert (woodwinds == 303);

    const auto check = [] (int preset, int midi, std::string_view expected)
    {
        const auto note = Technique::lookup (preset, midi);
        assert (note.playable && FingeringDisplay::lookup (preset, note).fingers == expected);
    };
    check (1, 62, "XXXXXX");
    check (1, 63, "XXXXXH");
    check (1, 69, "XX----");
    check (2, 63, "XXXXXX"); // separate D-sharp key
    check (3, 73, "------");
    check (4, 50, "XXXXXX");
    check (4, 65, "------"); // written G4
    check (4, 69, "XXXXXX"); // register break
    check (5, 70, "-X----"); // written C5
    check (5, 84, "------"); // palm keys
    check (6, 74, "HXXXXX");
    check (9, 74, "-XXXXX");
    check (10, 86, "-XXXXX"); // written D5
    check (11, 67, "HXXXXX"); // written D5
    check (11, 83, "XX-XX-");
    check (12, 55, "HXXXXX");
    check (12, 65, "X-XXX-");
}
