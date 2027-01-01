#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>
#include <complex>
#include <cstdio>

// Probe matched-inlet impedance before attaching the player. Measure
// normalized peak heights on the actual assembled tube, with the pads.
static void probe (int id, int key, int rate, const std::vector<Bore::Segment>& body,
                   Bore::Mount mount)
{
    Bore bore;
    mount.reflection = 0;
    bore.prepare (rate, body, 0, mount);
    std::vector<float> response (std::size_t (rate / 4));
    for (auto& sample : response)
    {
        const float input = &sample == response.data() ? .001f : 0.f;
        sample = (bore.process (input, true) - input) * 1000;
    }
    assert (bore.healthy());
    std::printf ("%d %d %d", id, key, rate);
    double a = 0, b = 0;
    int found = 0;
    for (int f = 15; f <= 1300 && found < 3; ++f)
    {
        const auto phase = std::polar (1., -2 * std::numbers::pi * f / rate);
        std::complex<double> r {};
        for (auto it = response.rbegin(); it != response.rend(); ++it)
            r = phase * r + double (*it);
        const auto z = std::abs ((1. + r) / (1. - r));
        if (b > 1.1 && b > a && b > z)
        {
            ++found;
            std::printf (" %d/%.1f", f - 1, b);
        }
        a = b;
        b = z;
    }
    std::puts ("");
    assert (found >= 2);
}

int main()
{
    for (int id : { 51, 52, 53, 54 })
    {
        const int extra = id == 53 ? 4 : id == 54 ? 1 : 0;
        const auto map = Technique::mapFor (id);
        const int count = map.highest - map.lowest + 1;
        assert (count == 33 + extra);
        for (int rate : { 44100, 48000, 96000 })
        {
            std::vector<Bore> bank (static_cast<std::size_t> (count));
            for (int step = 0; step < count; ++step)
            {
                const int key = map.lowest + step;
                const auto note = Technique::lookup (id, key);
                assert (note.playable && note.concertMidi == key);
                auto body = Instruments::geometry (id);
                const auto mount = PlayingBore::configure (body, id, key, Instruments::Source::reed);
                assert (mount.ventCount == map.holes);
                assert (mount.registerMask == (id == 54 ? 1u | (1u << 25) : 1u));
                assert (std::abs (mount.rest * 1000 - Instruments::totalMm (id)) < 1.e-6);
                if (step <= extra)
                    assert (note.openMask == ((1u << step) - 1) << (24 + extra - step));
                if (step >= extra + 19)
                {
                    const unsigned speaker = id == 54 && step >= extra + 24 ? 1u << 25 : 1u;
                    const auto lower = Technique::lookup (id, key - 19);
                    assert (note.openMask == (lower.openMask | speaker));
                    assert (note.harmonic == 3 && lower.harmonic == 1);
                }
                if (step == 0 || step == extra || step == extra + 19 ||
                    (id == 54 && (step == 24 || step == 25)))
                    probe (id, key, rate, body, mount);
                bank[std::size_t (step)].prepare (rate, body, 0, mount);
            }
            for (bool waveguide : { true, false })
            {
                HornVoice voice;
                voice.prepare (rate);
                for (int j = 0; j < 2 * count; ++j)
                {
                    const int step = j < count ? j : 2 * count - 1 - j;
                    const int key = map.lowest + step;
                    auto& bore = bank[std::size_t (step)];
                    voice.noteOn (key, .8f, id, Technique::lookup (id, key));
                    voice.selectFactory (bore);
                    voice.setSustainControls (80, 0, 64, 8192);
                    double energy = 0;
                    for (int i = 0; i < rate / 16; ++i)
                        for (auto x : voice.processStereo (true, waveguide, false))
                            energy += x * x;
                    assert (bore.healthy() && std::isfinite (energy) && energy > 1.e-10);
                }
            }
        }
    }
}
