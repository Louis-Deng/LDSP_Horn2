#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>
#include <complex>
#include <cstdio>

// Matched-source impedance of a fixed fingering, normalized to inlet Zc.
static int firstPeak (int id, int midi, int rate)
{
    auto sections = Instruments::geometry (id);
    auto mount = PlayingBore::configure (sections, id, midi, Instruments::Source::reed);
    mount.reflection = 0;
    Bore passive;
    passive.prepare (rate, sections, 0, mount);
    std::vector<float> impulse (std::size_t (rate / 3));
    for (std::size_t n = 0; n < impulse.size(); ++n)
    {
        const float drive = n ? 0.f : 1.f;
        impulse[n] = passive.process (drive, true) - drive;
    }
    assert (passive.healthy());
    double previous = 0, before = 0;
    int first = 0;
    std::printf ("%d,%d,%d", id, midi, rate);
    for (int f = 10; f < 200; ++f)
    {
        const auto w = std::polar (1., -2 * std::numbers::pi * f / rate);
        std::complex<double> r {};
        for (auto i = impulse.rbegin(); i != impulse.rend(); ++i)
            r = r * w + double (*i);
        const auto z = std::abs ((1. + r) / (1. - r));
        if (previous > 1 && before < previous && previous > z)
        {
            std::printf (",%d:%.2f", f - 1, previous);
            if (!first) first = f - 1;
        }
        before = previous;
        previous = z;
    }
    std::puts ("");
    return first;
}

int main()
{
    for (int id : {39,43})
    {
        const auto map = Technique::mapFor (id);
        const bool sax = id == 39;
        assert (map.lowest == (sax ? 36 : 22) && map.highest == (sax ? 68 : 53));
        assert (Technique::lookup (id, map.lowest).openMask == 0);
        assert (Technique::lookup (id, map.lowest + 1).openMask == (1u << (map.holes - 1)));
        for (int rate : {44100, 48000, 96000})
        {
            const int closed = firstPeak (id, map.lowest, rate);
            const int next = firstPeak (id, map.lowest + 1, rate);
            assert (closed > 0 && next > closed);
            const int count = map.highest - map.lowest + 1;
            std::vector<Bore> bank (static_cast<std::size_t> (count));
            for (int n = 0; n < count; ++n)
            {
                auto tube = Instruments::geometry (id);
                auto m = PlayingBore::configure (tube, id, map.lowest + n, Instruments::Source::reed);
                assert (std::abs (m.rest * 1000 - (sax ? 2260 : 5500)) < 1e-5);
                assert (m.ventCount == (sax ? 24 : 22) && m.registerMask == (sax ? 3 : 7));
                for (int i = 1; i < m.ventCount; ++i)
                    assert (m.vents[std::size_t (i)].position > m.vents[std::size_t (i-1)].position);
                const auto mask = Technique::lookup (id, map.lowest + n).openMask;
                if (sax) assert ((mask & 3u) == (n < 17 ? 0u : n < 24 ? 2u : 1u));
                else assert (bool (mask & 7u) == (n >= 20));
                bank[std::size_t (n)].prepare (rate, tube, 0, m);
            }
            for (bool guide : {true, false})
            {
                HornVoice voice;
                voice.prepare (rate);
                for (int step = 0; step < 2 * count; ++step)
                {
                    const int offset = step < count ? step : 2 * count - step - 1;
                    const int key = map.lowest + offset;
                    auto& bore = bank[std::size_t (offset)];
                    voice.noteOn (key, .8f, id, Technique::lookup (id, key));
                    voice.selectFactory (bore);
                    voice.setSustainControls (80, 0, 64, 8192);
                    double energy = 0;
                    for (int i = 0; i < rate / (step ? 20 : 4); ++i)
                        for (float v : voice.processStereo (true, guide, false)) energy += v * v;
                    assert (bore.healthy() && std::isfinite (energy) && energy > 0);
                }
            }
        }
    }
}
