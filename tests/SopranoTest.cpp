#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>

int main()
{
    using namespace Soprano;
    for (int rate : {44100, 48000, 96000})
    {
        std::array<Bore, 32> bank;
        for (int k = 56; k <= 87; ++k)
        {
            auto tube = Instruments::geometry (5);
            auto m = PlayingBore::configure (tube, 5, k, Instruments::Source::reed);
            assert (std::abs (m.rest - .711) < 1e-9 && m.ventCount == 21);
            assert (std::abs (tube.back().radius - .045) < 1e-9);
            assert (m.registerMask == registers);
            const auto note = Technique::lookup (5, k);
            const auto vent = k < 72 ? 0u : k < 79 ? body : neck;
            assert ((note.openMask & registers) == vent);
            assert (ToneHoles::firstOpen (5, vent) == 21);
            if (k >= 72 && k <= 83)
                assert (note.openMask == (Technique::lookup (5, k-12).openMask | vent));
            for (std::size_t i = 0; i < holes.size(); ++i)
            {
                const auto v = m.vents[i];
                assert (std::abs (1000*v.position - holes[i].x) < 1e-8);
                assert (std::abs (1000*v.radius - holes[i].radius) < 1e-8);
                assert (std::abs (1000*v.chimney - holes[i].height) < 1e-8);
            }
            bank[std::size_t (k-56)].prepare (rate, tube, 0, m);
        }
        auto& low = bank[4];
        for (int i = 0; i < rate/100; ++i) low.process (.03f, true);
        const auto pressure = low.feedback (true);
        assert (std::abs (pressure) > 1e-7);
        const bool moved = bank[16].continueFingering (low);
        assert (moved && bank[16].feedback (true) == pressure);
        for (bool guide : {true, false})
        {
            HornVoice voice;
            voice.prepare (rate);
            for (int step = 0; step < 64; ++step)
            {
                const int k = step < 32 ? 56 + step : 119 - step;
                auto& bore = bank[std::size_t (k-56)];
                voice.noteOn (k, .8f, 5, Technique::lookup (5, k));
                voice.selectFactory (bore);
                voice.setSustainControls (80, 0, 64, 8192);
                double energy = 0;
                for (int i = 0; i < rate/16; ++i)
                    for (float v : voice.processStereo (true, guide, false)) energy += v*v;
                assert (bore.healthy() && std::isfinite (energy) && energy > 1e-10);
            }
        }
    }
    auto custom = Instruments::geometry (5);
    custom.front().radius *= 1.02;
    const auto m = PlayingBore::configure (custom, 5, 79, Instruments::Source::reed);
    assert (!m.registerMask && std::abs (custom.front().radius - .0064*1.02) < 1e-9);
}
