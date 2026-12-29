#include "../Source/Audio/Bore/Bore.h"
#include <cassert>
#include <complex>
#include <cstdio>

// Passive test with a rigid flow source, 600 mm cylinder and 3 mm chimney.
// No register filter, player, pitch label or microphone processing.
struct Peak { double hz = 0, power = 0; };

static Peak measure (int rate, double station, double radius, double low, double high, bool guide)
{
    Bore::Mount mount;
    mount.acoustic = true;
    mount.rest = mount.sounding = 0.6;
    mount.ventCount = 1;
    mount.vents[0] = {station, radius, 0.003, 1};
    Bore tube;
    tube.prepare (rate, {{station, 0.0075}, {0.6 - station, 0.0075}}, 0, mount);
    std::vector<float> response (std::size_t (rate / 2));
    for (std::size_t i = 0; i < response.size(); ++i)
        response[i] = tube.process (i == 0 ? 1.f : 0.f, guide);
    assert (tube.healthy());
    Peak best;
    for (double f = low; f <= high; f += 0.125)
    {
        auto rotation = std::polar (1., -2 * std::numbers::pi * f / rate);
        std::complex<double> sum {};
        for (auto it = response.rbegin(); it != response.rend(); ++it)
            sum = sum * rotation + double (*it);
        if (std::norm (sum) > best.power) best = {f, std::norm (sum)};
    }
    assert (best.hz > low && best.hz < high);
    return best;
}

int main()
{
    for (bool guide : {false, true})
    {
        double previous = 0;
        for (int rate : {44100, 48000, 96000})
        {
            const auto a = measure (rate, .199, .004, 342, 356, guide);
            const auto b = measure (rate, .200, .004, 342, 356, guide);
            const auto c = measure (rate, .201, .004, 342, 356, guide);
            std::printf ("%d Hz, vent at 199/200/201 mm: %.3f %.3f %.3f Hz\n", rate, a.hz, b.hz, c.hz);
            assert (a.hz > b.hz && b.hz > c.hz);
            if (previous > 0) assert (std::abs (b.hz - previous) < 0.5);
            previous = b.hz;
        }
        // A vent near the third-mode pressure node preserves that peak
        // much better than one in a region of higher pressure.
        const auto plain = measure (48000, .2, 0, 410, 445, guide);
        const auto node = measure (48000, .2, .0015, 410, 445, guide);
        const auto away = measure (48000, .3, .0015, 440, 480, guide);
        assert (std::abs (node.hz - plain.hz) < 1);
        assert (node.power > 10 * away.power);
    }
}
