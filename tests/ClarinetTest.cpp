#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>

int main()
{
    for (int rate : {44100, 48000, 96000})
    {
        std::array<Bore, 33> bank;
        for (int k = 50; k <= 82; ++k)
        {
            auto tube = Instruments::geometry (4);
            auto mount = PlayingBore::configure (tube, 4, k, Instruments::Source::reed);
            assert (mount.registerMask == Clarinet::speaker && mount.ventCount == 24);
            assert (std::abs (tube.back().radius - .030) < 1e-9);
            assert (std::abs (mount.vents[0].position - .1407) < 1e-9);
            assert (std::abs (mount.vents[0].radius - .0014) < 1e-9);
            for (std::size_t j = 0; j < 24; ++j)
            {
                const auto& v = mount.vents[j];
                auto h = Clarinet::holes[j];
                assert (std::abs (v.position * 1000 + 12 - h.x) < 1e-8);
                assert (std::abs (v.radius * 1000 - h.radius) < 1e-8);
                assert (std::abs (v.chimney * 1000 - h.height) < 1e-8);
            }
            if (k >= 69)
                assert (Technique::lookup (4, k).openMask ==
                        (Technique::lookup (4, k-19).openMask | Clarinet::speaker));
            bank[std::size_t (k-50)].prepare (rate, tube, 0, mount);
        }
        // A slur preserves the incoming pressure, including across the break.
        auto& low = bank[0];
        for (int n = 0; n < rate/100; ++n) low.process (0.03f, true);
        const auto pressure = low.feedback (true);
        assert (std::abs (pressure) > 1e-7);
        const auto moved = bank[19].continueFingering (low);
        assert (moved && bank[19].feedback (true) == pressure);
        for (bool guide : {true, false})
        {
            HornVoice voice;
            voice.prepare (rate);
            for (int step = 0; step < 66; ++step)
            {
                const int k = step < 33 ? 50 + step : 115 - step;
                auto& bore = bank[std::size_t (k - 50)];
                voice.noteOn (k, .8f, 4, Technique::lookup (4, k));
                voice.selectFactory (bore);
                voice.setSustainControls (80, 0, 64, 8192);
                double energy = 0;
                for (int i = 0; i < rate / 16; ++i)
                {
                    auto y = voice.processStereo (true, guide, false);
                    for (float x : y) energy += x*x;
                }
                assert (bore.healthy() && std::isfinite (energy) && energy > 1e-10);
            }
        }
    }
}
