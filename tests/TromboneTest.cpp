#include "../Source/Audio/Bore/FactoryBores.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>

// A slide moves two legs at the same speed. No note label or frequency
// is needed to check delay, stored energy or state transfer.
int main()
{
    SlideDelay delay;
    delay.prepare (2, 100);
    delay.reset (2.25);
    for (int n = 0; n < 100; ++n)
    {
        delay.advance (2.25);
        for (unsigned channel = 0; channel < 4; ++channel)
        {
            const double value = delay.pass (n == 0 ? channel + 1. : 0., channel);
            assert (value == (channel + 1.) * (n == 2 ? .75 : n == 3 ? .25 : 0.));
        }
    }
    for (int id : { 7, 8 })
    {
        const int low = Technique::mapFor (id).lowest;
        const auto lip = Instruments::Source::lip;
        const auto tube = Instruments::geometry (id);
        auto closed = tube;
        auto first = PlayingBore::configure (closed, id, low + 6, lip);
        assert (first.slide >= 0 && first.extra == 0);
        const auto leg = std::size_t (first.slide);
        assert (std::abs (closed.front().radius * 2000 - (id == 7 ? 22.8 : 20)) < 1e-9);
        assert (std::abs (closed.back().radius * 2000 - (id == 7 ? 120 : 102)) < 1e-9);
        for (int key = low; key <= low + 30; ++key)
        {
            auto extended = tube;
            const auto mount = PlayingBore::configure (extended, id, key, lip);
            assert (closed.size() == extended.size() && first.slide == mount.slide);
            for (std::size_t i = 0; i < extended.size(); ++i)
            {
                const double travel = (i == leg || i == leg + 2) ? .5 * mount.extra : 0;
                assert (std::abs (extended[i].length - closed[i].length - travel) < 1e-9);
                assert (extended[i].radius == closed[i].radius);
            }
        }
        for (double rate : { 32000., 44100., 48000., 96000. })
        {
            Bore a, b;
            auto extended = tube;
            auto seventh = PlayingBore::configure (extended, id, low, lip);
            a.prepare (rate, closed, 0, first);
            b.prepare (rate, extended, 0, seventh);
            for (int i = 0; i < 32; ++i) a.process (i == 0 ? .01f : 0.f, true);
            assert (b.continueFingering (a));
            double energy = 0;
            for (int i = 0; i < rate / 5; ++i)
            {
                b.process (0.f, true);
                energy += std::abs (b.feedback (true));
            }
            assert (b.healthy() && energy > 1e-6);
        }

        FactoryBores bank;
        bank.prepare (48000);
        Profile p;
        p.instrument = p.fingering = id;
        p.type = lip;
        HornVoice voice;
        voice.prepare (48000);
        voice.setPickups (false, .85, 1.);
        double previous = 0;
        for (int duration : { 24000, 2400 })
            for (int offset : { 6, 6, 0, 3, 6, 13, 18, 22, 25, 28, 30, 6 })
            {
                p.midi = low + offset;
                auto* body = bank.find (p);
                assert (body);
                voice.noteOn (p.midi, .8f, id, Technique::lookup (id, p.midi));
                voice.setSustainControls (80, 0, 64, 8192);
                voice.selectFactory (*body);
                double energy = 0;
                for (int i = 0; i < duration; ++i)
                {
                    const double x = voice.process (false, true);
                    assert (std::isfinite (x) && std::abs (x - previous) < .25);
                    previous = x;
                    if (i >= duration / 2) energy += x * x;
                }
                assert (body->healthy() && energy > 1e-9);
            }
        voice.noteOff (p.midi);
        for (int i = 0; i < 24000; ++i) previous = voice.process (false, true);
        assert (std::abs (previous) < 1e-5);
    }
}
