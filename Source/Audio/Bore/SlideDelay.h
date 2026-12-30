#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

// Two telescoping legs, with a separate wave in each direction. The
// fixed leg sections and the return bow remain in the main waveguide.
class SlideDelay
{
public:
    void prepare (double rest, double samplesPerMetre)
    {
        // Reserve the longest position (six semitones of extension)
        // plus interpolation room, including tuning-slide headroom.
        history.resize (std::size_t (std::ceil (.23 * rest * samplesPerMetre)) + 2);
    }

    void reset (double samples) noexcept
    {
        std::fill (history.begin(), history.end(), Frame {});
        cursor = 0;
        travel = samples;
    }

    void advance (double target) noexcept
    {
        // A 4 m/s maximum hand speed gives a continuous delay through
        // a slur. A fresh attack starts at its selected position.
        constexpr double step = 4.0 / 347.23;
        travel += std::clamp (target - travel, -step, step);
        const double delay = std::clamp (travel, 0., double (history.size() - 2));
        const auto whole = std::size_t (delay);
        fraction = delay - double (whole);
        if (++cursor == history.size()) cursor = 0;
        near = cursor >= whole ? cursor - whole : cursor + history.size() - whole;
        far = near ? near - 1 : history.size() - 1;
    }

    double pass (double input, unsigned channel) noexcept
    {
        history[cursor][channel] = input;
        return std::lerp (history[near][channel], history[far][channel], fraction);
    }

private:
    using Frame = std::array<double, 4>;
    std::vector<Frame> history;
    std::size_t cursor {}, near {}, far {};
    double travel {}, fraction {};
};
