#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>

int main()
{
    for (int id : {6, 11, 12, 29, 43, 49, 50})
    {
        const int low = Technique::mapFor (id).lowest;
        const int count = Technique::mapFor (id).highest - low + 1;
        const int holes = Technique::holeCount (id);
        const int change = DoubleReed::breakAt (id);
        const auto mask = DoubleReed::registers (id);
        assert (ToneHoles::firstOpen (id, mask) == holes);
        for (int rate : {44100, 48000, 96000})
        {
            std::vector<Bore> bank (static_cast<std::size_t> (count));
            for (int i = 0; i < count; ++i)
            {
                auto tube = Instruments::geometry (id);
                auto mount = PlayingBore::configure (tube, id, low+i, Instruments::Source::reed);
                const auto note = Technique::lookup (id, low+i);
                assert (mount.registerMask == mask && mount.ventCount == holes);
                const bool flick = (id == 12 || id == 43) && i >= change+3 && i < change+9;
                assert (mount.flickVent == (flick ? 1 : -1));
                assert (std::abs (1000*mount.rest - Instruments::totalMm (id)) < 1e-8);
                assert ((note.openMask & mask) != 0u || i < change);
                assert (bool (note.halfMask) == (i >= change && i < change+3));
                if (i >= change && i < change+12)
                    assert ((note.openMask & ~mask) == Technique::lookup (id, low+i-12).openMask);
                for (std::size_t j = 0; j < std::size_t (holes); ++j)
                {
                    const auto h = DoubleReed::holes (id)[j];
                    const auto v = mount.vents[j];
                    assert (h.height > 0 && h.radius > 0);
                    assert (std::abs (1000*v.position - h.x) < 1e-8);
                    assert (std::abs (1000*v.radius - h.radius) < 1e-8);
                    assert (std::abs (1000*v.chimney - h.height) < 1e-8);
                }
                bank[std::size_t (i)].prepare (rate, tube, 0, mount);
            }
            auto& first = bank[0];
            for (int n = 0; n < rate/50; ++n) first.process (.03f, true);
            const auto pressure = first.feedback (true);
            assert (std::abs (pressure) > 1e-8);
            auto& next = bank[std::size_t (change)];
            const bool moved = next.continueFingering (first);
            assert (moved && next.feedback (true) == pressure);
            for (bool guide : {false, true})
            {
                HornVoice voice;
                voice.prepare (rate);
                for (int step = 0; step < 2*count; ++step)
                {
                    const int i = step < count ? step : 2*count-1-step;
                    auto& bore = bank[std::size_t (i)];
                    voice.noteOn (low+i, .8f, id, Technique::lookup (id, low+i));
                    voice.selectFactory (bore);
                    voice.setSustainControls (80, 0, 64, 8192);
                    double energy = 0;
                    for (int n = 0; n < rate/(guide ? 8 : 24); ++n)
                        for (float v : voice.processStereo (true, guide, false)) energy += v*v;
                    assert (bore.healthy() && std::isfinite (energy) && energy > 1e-12);
                }
            }
        }
        auto edited = Instruments::geometry (id);
        edited.front().radius *= 1.02;
        const double radius = edited.front().radius;
        const auto m = PlayingBore::configure (edited, id, low, Instruments::Source::reed);
        assert (m.registerMask == 0 && edited.front().radius == radius);
    }
}
