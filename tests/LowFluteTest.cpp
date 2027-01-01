#include "../Source/Audio/Bore/Profile.h"
#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>
#include <complex>
#include <cstdio>

// Offline matched-source reflectance, normalized to the aperture. Use
// impedance minima because the jet excites an open-open air column.
static void measure (int id, int rate, int key, const std::vector<float>& response)
{
    std::vector<double> z;
    for (int f = 0; f <= 620; ++f)
    {
        std::complex<double> r {};
        const auto advance = std::polar (1., -2 * std::numbers::pi * f / rate);
        for (auto x = response.rbegin(); x != response.rend(); ++x)
            r = r * advance + double (*x);
        z.push_back (std::abs ((1. + r) / (1. - r)));
    }
    std::printf ("%d,%d,%d", id, rate, key);
    int count = 0;
    for (int f = 20; f < 620 && count < 2; ++f)
    {
        if (z[f] > .55 || z[f] >= z[f-1] || z[f] > z[f+1]) continue;
        int lo = f, hi = f;
        while (lo > 0 && z[lo] < 1.414 * z[f]) --lo;
        while (hi < 620 && z[hi] < 1.414 * z[f]) ++hi;
        std::printf (",%d/%.4f/%d", f, z[f], hi-lo);
        ++count;
    }
    std::puts ("");
    assert (count == 2);
}

int main()
{
    for (int id : { 44, 45 })
    {
        const auto& preset = Instruments::bank[id];
        const auto range = Technique::mapFor (id);
        const int low = id == 44 ? 55 : 48;
        assert (range.lowest == low && range.highest == low + 36 && range.holes == 15);
        const auto note = [=] (int offset) { return Technique::lookup (id, low + offset); };
        assert (!note (-1).playable && !note (37).playable);
        assert (note (0).openMask == 0 && note (1).openMask == (1u << 14));
        assert ((note (2).openMask ^ note (14).openMask) == 4);
        assert (note (4).openMask == note (16).openMask);
        assert (note (4).jetGroup != note (16).jetGroup);
        Profile profile;
        profile.instrument = profile.fingering = id;
        profile.type = preset.source;
        profile.setPlayingOffsets (preset.inputMm, 0);
        std::vector<Bore> bank (37);
        for (int offset = 0; offset <= 36; ++offset)
        {
            const int key = low + offset;
            auto body = profile.activeGeometry();
            auto mount = PlayingBore::configure (body, id, key, preset.source);
            assert (mount.embouchure && mount.movingKeys() && mount.ventCount == 16);
            assert (mount.vents[0].chimney == preset.inputMm * .001);
            assert (mount.vents[0].radius == body[1].radius);
            assert (std::abs (body.back().radius * 2000 - (id == 44 ? 26 : 32)) < 1e-8);
            for (int h = 0; h < 15; ++h)
            {
                const auto& vent = mount.vents[h+1];
                const auto hole = Flute::hole (id, h);
                assert (vent.position > mount.vents[h].position && vent.position < mount.rest);
                assert (std::abs ((vent.position - mount.aperture) * 1000 - hole.x) < 1e-8);
                assert (std::abs (vent.radius * 2000 - hole.diameter) < 1e-8);
            }
            bank[offset].prepare (48000, body, 0, mount);
            mount.reflection = 0;
            for (int rate : { 44100, 48000, 96000 })
            {
                Bore bore;
                bore.prepare (rate, body, 0, mount);
                std::vector<float> response (std::size_t (rate / 5));
                double energy = 0;
                for (std::size_t n = 0; n < response.size(); ++n)
                {
                    const float input = n ? 0.f : 1.f;
                    response[n] = bore.process (input, true) - input;
                    energy += response[n] * response[n];
                }
                assert (energy > 0 && energy <= 1.001 && bore.healthy());
                if (offset == 0 || (rate == 48000 && (offset == 1 || offset == 4)))
                    measure (id, rate, key, response);
            }
        }
        HornVoice voice;
        voice.prepare (48000);
        float previous = 0;
        for (int frames : { 24000, 2400 })
            for (int offset : { 0, 2, 4, 4, 16, 25, 26, 31, 36, 0 })
            {
                voice.selectFactory (bank[offset]);
                voice.noteOn (low + offset, .8f, id, note (offset));
                voice.setSustainControls (80, 0, 64, 8192);
                double energy = 0;
                for (int frame = 0; frame < frames; ++frame)
                {
                    const auto sample = voice.process (false, true, true);
                    assert (std::isfinite (sample) && std::abs (sample-previous) < .25);
                    previous = sample;
                    energy += sample * sample;
                }
                assert (energy > 1e-9 && bank[offset].healthy());
            }
        voice.noteOff (low);
        for (int frame = 0; frame < 24000; ++frame)
            previous = voice.process (false, true, true);
        assert (std::abs (previous) < 1e-5);
        const auto render = [&] (int label)
        {
            HornVoice player;
            player.prepare (48000);
            player.selectFactory (bank[4]);
            auto fingering = note (4);
            fingering.concertMidi = label;
            player.noteOn (label, .8f, id, fingering);
            std::vector<float> samples (14000);
            for (auto& x : samples) x = player.process (false, true, true);
            return samples;
        };
        assert (render (52) == render (76));
    }
}
