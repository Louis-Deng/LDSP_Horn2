#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>
#include <complex>
#include <cstdio>

// Matched source. Measure return before enabling the reed.
static void diagnostic (int id, int key, int rate, std::vector<Bore::Segment>& tube, Bore::Mount mount)
{
    mount.reflection = 0;
    Bore bore;
    bore.prepare (rate,tube,0,mount);
    std::vector<float> reflection (std::size_t (rate / 4));
    for (std::size_t i=0; i<reflection.size(); ++i)
    {
        const float input = i == 0 ? .001f : 0;
        reflection[i] = (bore.process (input,true) - input) * 1000;
    }
    assert (bore.healthy());
    std::printf ("%d %d %d",id,key,rate);
    int count = 0;
    double a = 0, b = 0;
    for (int f=20; f<=1600 && count<3; ++f)
    {
        const auto phase = std::polar (1.,-2 * std::numbers::pi * f / rate);
        std::complex<double> r {};
        for (auto i=reflection.rbegin(); i != reflection.rend(); ++i)
            r = phase * r + double (*i);
        const double z = std::abs ((1.+r) / (1.-r));
        if (b > a && b > z && b > 1.1)
        {
            std::printf (" %d:%.1f",f-1,b);
            ++count;
        }
        a=b;
        b=z;
    }
    std::puts ("");
    assert (count >= 2);
}

int main()
{
    for (int id : {40,41,42,46,47,48})
        for (int rate : {44100,48000,96000})
        {
            const auto map = Technique::mapFor (id);
            const int count = map.highest - map.lowest + 1, extra = id == 47 ? 1 : (id == 42 || id == 46 || id == 48) ? 4 : 0;
            std::vector<Bore> bank (static_cast<std::size_t> (count));
            const auto speakers = ToneHoles::registerMask (id);
            for (int step=0; step<count; ++step)
            {
                const int midi = map.lowest + step;
                const auto note = Technique::lookup (id,midi);
                assert (note.playable);
                auto tube = Instruments::geometry (id);
                const auto m = PlayingBore::configure (tube,id,midi,Instruments::Source::reed);
                assert (m.ventCount == map.holes && m.registerMask == speakers);
                assert (std::abs (1000 * m.rest - Instruments::totalMm (id)) < .0001);
                for (int h=0; h<m.ventCount; ++h)
                {
                    const auto v = m.vents[std::size_t (h)];
                    const auto d = ToneHoles::clarinetHole (id,h);
                    assert (std::abs (v.position * 1000 - d.x) < 1.e-6);
                    assert (std::abs (v.radius * 1000 - d.radius) < 1.e-6);
                    assert (std::abs (v.chimney * 1000 - d.height) < 1.e-6);
                }
                if (step >= extra + 19)
                {
                    assert ((note.openMask & ~speakers) == Technique::lookup (id,midi-19).openMask);
                    assert (note.openMask & speakers);
                }
                if (extra && step <= extra)
                    assert (note.openMask == ((1u << step)-1u) << (24+extra-step));
                if (step == 0 || step == extra || step == extra + 19 ||
                    (id == 42 && (step == 27 || step == 28)) ||
                    (id == 48 && (step == 29 || step == 30)))
                    diagnostic (id,midi,rate,tube,m);
                bank[std::size_t (step)].prepare (rate,tube,0,m);
            }
            for (bool waveguide : {true,false})
            {
                HornVoice voice;
                voice.prepare (rate);
                for (int j=0; j<2*count; ++j)
                {
                    const int step = j<count ? j : 2*count-1-j;
                    const int key = map.lowest + step;
                    auto& bore = bank[std::size_t (step)];
                    voice.noteOn (key,.8f,id,Technique::lookup (id,key));
                    voice.selectFactory (bore);
                    voice.setSustainControls (80,0,64,8192);
                    double energy = 0;
                    for (int i=0; i<rate/16; ++i)
                        for (float x : voice.processStereo (true,waveguide,false))
                            energy += x*x;
                    assert (bore.healthy() && std::isfinite (energy) && energy > 1.e-10);
                }
            }
        }
}
