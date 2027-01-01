#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>
#include <cstdio>

static Bore::Mount prepare (Bore& bore, int id, int midi, double rate)
{
    auto path = Instruments::geometry (id);
    const auto mount = PlayingBore::configure (path, id, midi, Instruments::Source::lip);
    const auto& b = ConcertValves::body (id);
    const auto note = Technique::lookup (id, midi);
    assert (note.playable && note.harmonic >= 2 && note.harmonic <= 8);
    assert (int (note.valves) == mount.valveMask);
    assert (std::abs (mount.rest * 1000 - b.length) < 1.e-6);
    double actual = 0;
    for (auto s : path)
    {
        assert (s.length > 0 && s.radius > 0);
        actual += s.length;
    }
    assert (std::abs (actual - mount.rest * note.lengthRatio) < 1.e-9);
    bore.prepare (rate, path, 0, mount);
    return mount;
}

int main()
{
    for (int id = 20; id <= 38; ++id)
    {
        if (!ConcertValves::uses (id)) continue;
        auto map = Technique::mapFor (id);
        const auto& b = ConcertValves::body (id);
        unsigned used = 0;
        for (int midi = map.lowest; midi <= map.highest; ++midi)
        {
            auto note = Technique::lookup (id, midi);
            used |= note.valves;
            for (int rate : { 44100,48000,96000 })
            {
                Bore passive;
                prepare (passive, id, midi, rate);
                assert (passive.healthy());
            }
        }
        assert (used == (1u << ConcertValves::ports (id)) - 1);
        if (b.returns[0])
            assert (ConcertValves::extension (id, 9, 0) > ConcertValves::extension (id, 1, 0));
        Bore bores[2];
        HornVoice voice;
        voice.prepare (48000);
        for (int frames : { 4800,30720 })
        {
            double previous = 0, maxJump = 0;
            int quiet = 0;
            for (int midi = map.lowest; midi <= map.highest; ++midi)
            {
                auto& bore = bores[midi % 2];
                prepare (bore, id, midi, 48000);
                auto note = Technique::lookup (id, midi);
                voice.selectFactory (bore);
                voice.noteOn (midi, .8f, id, note);
                voice.setSustainControls (80,0,64,8192);
                double energy = 0;
                for (int n=0; n<frames; ++n)
                {
                    const auto x = voice.process (false,true);
                    assert (std::isfinite (x));
                    maxJump = std::max (maxJump, std::abs (x - previous));
                    previous = x;
                    if (n >= frames / 2) energy += x*x;
                }
                assert (bore.healthy());
                if (energy < 1.e-10) ++quiet;
            }
            voice.noteOff (map.highest);
            for (int i=0; i<48000; ++i) previous = voice.process (false,true);
            assert (std::abs (previous) < 1.e-5);
            assert (!quiet && maxJump < .25);
            std::printf ("%d %d quiet %d maxJump %.6f\n", id,frames,quiet,maxJump);
            std::fflush (stdout);
            voice.reset();
        }
    }
}
