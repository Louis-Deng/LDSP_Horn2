#pragma once
#include "../Instruments/Technique.h"
#include <algorithm>

// Last playable key wins. Retain the velocities and order of earlier
// keys so releases and live fingering changes can restore the right note.
class HeldKeys
{
public:
    struct Key { int midi = -1; float velocity = 0; int channel = 1; };

    void clear() noexcept { end = 0; }
    void releaseChannel (int channel) noexcept { release (-1, channel); }

    void release (int midi, int channel = 1) noexcept
    {
        const auto next = std::remove_if (keys.begin(), keys.begin() + end,
                                         [midi, channel] (Key key) {
            return key.channel == channel && (midi < 0 || key.midi == midi);
        });
        end = static_cast<std::size_t> (next - keys.begin());
    }

    void press (int midi, float velocity, int channel = 1) noexcept
    {
        if (midi < 0 || midi > 127 || channel < 1 || channel > 16) return;
        release (midi, channel);
        keys[end++] = { midi, velocity, channel };
    }

    Key current (int map) const noexcept
    {
        for (auto i = end; i > 0; --i)
            if (Technique::lookup (map, keys[i - 1].midi).playable) return keys[i - 1];
        return {};
    }

private:
    std::array<Key, 16 * 128> keys {};
    std::size_t end {};
};
