#include "../Source/Audio/Bore/FactoryBores.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>

int main()
{
    for (int id : { 9, 10 })
    {
        const auto& preset = Instruments::bank[id];
        const auto map = Technique::mapFor (id);
        Profile profile;
        profile.instrument = profile.fingering = id;
        profile.type = preset.source;
        profile.setPlayingOffsets (preset.inputMm, 0);
        const int transpose = id == 9 ? 0 : 12;
        auto note = [=] (int written) { return Technique::lookup (id, written + transpose); };
        assert ((note (62).openMask ^ note (74).openMask) == 4);
        assert ((note (63).openMask ^ note (75).openMask) == 4);
        assert ((note (86).openMask & 4) != 0);
        assert (note (64).openMask == note (76).openMask);
        assert (note (64).jetGroup != note (76).jetGroup);
        for (int key = map.lowest; key <= map.highest; ++key)
        {
            auto tube = profile.activeGeometry();
            const auto mount = PlayingBore::configure (tube, id, key, preset.source);
            assert (mount.movingKeys() && !mount.registerMask && mount.ventCount == map.holes + 1);
            const auto area = std::numbers::pi * tube.front().radius * tube.front().radius;
            assert (std::abs (area * 1e6 - (id == 9 ? 93.84 : 38.80)) < .01);
            assert (mount.vents[0].radius == tube[1].radius);
            assert (mount.vents[0].chimney == preset.inputMm * .001);
            for (int i = 0; i < map.holes; ++i)
            {
                const auto h = Flute::hole (id, i);
                const auto v = mount.vents[std::size_t (i + 1)];
                assert (std::abs ((v.position - mount.aperture) * 1000 - h.x) < 1e-8);
                assert (std::abs (v.radius * 2000 - h.diameter) < 1e-8);
            }
        }

        FactoryBores bank;
        bank.prepare (48000);
        HornVoice voice;
        voice.prepare (48000);
        float previous = 0;
        for (int duration : { 12000, 1440 })
            for (int written : { 62, 64, 64, 74, 76, 85, 86, 91, 67 })
            {
                const auto key = written + transpose;
                profile.midi = key;
                auto* body = bank.find (profile);
                assert (body && body->healthy());
                voice.selectFactory (*body);
                voice.noteOn (key, .8f, id, note (written));
                voice.setSustainControls (80, 0, 64, 8192);
                double energy = 0;
                for (int i = 0; i < duration; ++i)
                {
                    const float x = voice.process (false, true, true);
                    assert (std::isfinite (x) && std::abs (x - previous) < .25);
                    previous = x;
                    if (i >= duration / 2) energy += x * x;
                }
                assert (energy > 1e-8 && body->healthy());
            }
        voice.noteOff (67 + transpose);
        for (int i = 0; i < 24000; ++i)
            assert (std::isfinite (previous = voice.process (false, true, true)));
        assert (std::abs (previous) < 1e-5);

        // Relabelling an unchanged fingering must leave the signal identical.
        auto render = [&] (int label)
        {
            HornVoice test;
            test.prepare (48000);
            auto tube = profile.activeGeometry();
            auto mount = PlayingBore::configure (tube, id, 64 + transpose, preset.source);
            Bore bore;
            bore.prepare (48000, tube, 0, mount);
            assert (test.install (bore));
            auto n = note (64);
            n.concertMidi = label;
            test.noteOn (label, .8f, id, n);
            std::vector<float> samples (12000);
            for (auto& x : samples) x = test.process (false, true, true);
            return samples;
        };
        assert (render (64) == render (84));
    }
}
