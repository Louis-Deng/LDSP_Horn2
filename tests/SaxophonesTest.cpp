#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>
#include <complex>
#include <cstdio>

// Probe normalized input impedance from a pulse with matched source.
static void probe (Bore& bore, int id, int key, int rate)
{
    std::vector<float> impulse (std::size_t (rate / 5));
    for (std::size_t i = 0; i < impulse.size(); ++i)
    {
        const float drive = i ? 0.f : 1.f;
        impulse[i] = bore.process (drive, true) - drive;
    }
    assert (bore.healthy());
    std::printf ("%d %d %d", id, key, rate);
    double a = 0, b = 0;
    int peaks = 0;
    for (int hz = 50; hz < 1800 && peaks < 3; ++hz)
    {
        const auto advance = std::polar (1., -2 * std::numbers::pi * hz / rate);
        std::complex<double> value {};
        for (auto it = impulse.rbegin(); it != impulse.rend(); ++it)
            value = value * advance + double (*it);
        const auto z = std::abs ((1. + value) / (1. - value));
        if (a < b && z < b && b > 1)
        {
            ++peaks;
            std::printf (" %d:%.2f", hz - 1, b);
        }
        a = b;
        b = z;
    }
    std::puts ("");
    assert (peaks >= 2);
}

int main()
{
    for (int id : {16,17})
        for (int rate : {44100,48000,96000})
        {
            const auto map = Technique::mapFor (id);
            assert (map.lowest == (id == 16 ? 49 : 44) && map.highest == map.lowest + 31);
            assert (std::abs (Instruments::totalMm (id) - Saxophones::length (id)) < 1e-6);
            std::array<Bore, 32> bank;
            for (int step = 0; step < 32; ++step)
            {
                const int k = map.lowest + step;
                auto tube = Instruments::geometry (id);
                auto m = PlayingBore::configure (tube, id, k, Instruments::Source::reed);
                assert (std::abs (m.rest * 1000 - Saxophones::length (id)) < 1e-6);
                assert (m.ventCount == 24 && m.registerMask == 3);
                const auto mask = Technique::lookup (id, k).openMask;
                assert ((mask & 3) == (step < 16 ? 0 : step < 23 ? 2 : 1));
                if (step >= 16 && step < 28)
                    assert ((mask & ~3u) == Technique::lookup (id, k-12).openMask);
                for (int i = 0; i < m.ventCount; ++i)
                {
                    const auto& v = m.vents[std::size_t (i)];
                    const auto d = Saxophones::hole (id, i);
                    assert (std::abs (v.position * 1000 - d.x) < 1e-6);
                    assert (std::abs (v.radius * 1000 - d.radius) < 1e-6);
                    assert (std::abs (v.chimney * 1000 - d.height) < 1e-6);
                    if (i) assert (v.position > m.vents[std::size_t (i-1)].position);
                }
                bank[std::size_t (step)].prepare (rate, tube, 0, m);
                if (step == 0 || step == 4 || step == 16 || step == 22 || step == 23)
                {
                    m.reflection = 0;
                    Bore passive;
                    passive.prepare (rate, tube, 0, m);
                    probe (passive, id, k, rate);
                }
            }
            for (bool guide : { true, false })
            {
                HornVoice voice;
                voice.prepare (rate);
                for (int step = 0; step < 64; ++step)
                {
                    const int n = step < 32 ? step : 63 - step;
                    auto& bore = bank[std::size_t (n)];
                    voice.noteOn (map.lowest + n, .8f, id, Technique::lookup (id, map.lowest + n));
                    voice.selectFactory (bore);
                    voice.setSustainControls (80, 0, 64, 8192);
                    double energy = 0;
                    for (int i = 0; i < rate / 16; ++i)
                        for (float v : voice.processStereo (true, guide, false)) energy += v*v;
                    assert (bore.healthy() && std::isfinite (energy) && energy > 1e-10);
                }
            }
        }
}
