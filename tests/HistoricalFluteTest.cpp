#include "../Source/Audio/Bore/FactoryBores.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>

int main()
{
    for (int id : { 1, 2, 3 })
    {
        const auto& preset = Instruments::bank[id];
        const auto map = Technique::mapFor (id);
        Profile profile;
        profile.instrument = profile.fingering = id;
        profile.type = preset.source;
        profile.setPlayingOffsets (preset.inputMm, 0);
        auto note = [=] (int key) { return Technique::lookup (id, key); };
        assert (note (62).openMask == 0 && note (74).openMask == 0);
        assert (note (62).jetGroup != note (74).jetGroup);
        assert (note (63).openMask == (id == 1 ? 32u : 64u));
        assert (note (63).halfMask == (id == 1 ? 32u : 0u));
        assert (note (65).openMask == 16);
        assert ((note (67).openMask ^ note (86).openMask) == 1);
        assert (note (68).openMask != note (80).openMask);
        assert (note (72).openMask != note (84).openMask);
        constexpr double apertureArea[] { 0, 49.009, 58.607, 60.563 };
        constexpr double span[] { 0, 502.4, 580, 645 };
        for (int key = map.lowest; key <= map.highest; ++key)
        {
            auto tube = profile.activeGeometry();
            const auto mount = PlayingBore::configure (tube, id, key, preset.source);
            assert (mount.movingKeys() && !mount.registerMask && mount.ventCount == map.holes + 1);
            const auto area = std::numbers::pi * tube.front().radius * tube.front().radius;
            assert (std::abs (area * 1e6 - apertureArea[id]) < .01);
            assert (std::abs ((mount.rest - mount.aperture) * 1000 - span[id]) < 1e-8);
            assert (mount.vents[0].opening == 0);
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

        auto edited = profile.activeGeometry();
        edited.front().radius *= 1.1;
        const auto custom = PlayingBore::configure (edited, id, 62, preset.source);
        assert (!custom.movingKeys() && custom.aperture == 0 && custom.ventCount == map.holes);

        FactoryBores bank;
        bank.prepare (48000);
        HornVoice voice;
        voice.prepare (48000);
        float previous = 0;
        for (int duration : { 12000, 1440 })
            for (int key : { 62, 64, 64, 74, 76, 80, 84, 86, 67 })
            {
                profile.midi = key;
                auto* body = bank.find (profile);
                assert (body && body->healthy());
                voice.selectFactory (*body);
                voice.noteOn (key, .8f, id, note (key));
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
        voice.noteOff (67);
        for (int i = 0; i < 24000; ++i)
            assert (std::isfinite (previous = voice.process (false, true, true)));
        assert (std::abs (previous) < 1e-5);

        // Relabelling an unchanged fingering must leave the signal identical.
        auto render = [&] (int label)
        {
            HornVoice test;
            test.prepare (48000);
            auto tube = profile.activeGeometry();
            auto mount = PlayingBore::configure (tube, id, 64, preset.source);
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
