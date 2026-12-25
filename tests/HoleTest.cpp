#include "../source/audio-components/PlayingBore.h"
#include "../Source/audio-components/Profile.h"
#include "../Source/audio-components/HornVoice.h"
#include <cassert>
#include <numeric>

static double length (const std::vector<Bore::Segment>& sections)
{
    return std::accumulate (sections.begin(), sections.end(), 0.0,
                            [] (double a, auto s) { return a + s.length; });
}

int main()
{
    for (int id = 1; id <= Instruments::count; ++id)
    {
        Profile p;
        p.instrument = id;
        const auto& preset = Instruments::bank[id];
        p.fingering = id;
        p.setPlayingOffsets (preset.inputMm, 12.0);
        assert (p.outputMm == (Technique::holeCount (id) ? preset.outputMm : 12.0));
        assert (ToneHoles::firstOpen (id, 0) == Technique::holeCount (id));
        p.setPlayingOffsets (preset.inputMm, preset.outputMm);
        const auto full = p.activeGeometry();
        const double span = length (full);
        double previous = 0;
        for (int i = 0; i < Technique::holeCount (id); ++i)
        {
            assert (ToneHoles::firstOpen (id, 3u << i) == i);
            const double station = ToneHoles::fraction (id, i);
            assert (station > previous && station < 1);
            previous = station;
        }

        for (int midi = 0; midi < 128; ++midi)
        {
            const auto note = Technique::lookup (id, midi);
            if (!note.playable) continue;
            auto sections = full;
            ToneHoles::apply (sections, id, note.openMask, note.halfMask);
            const auto ratio = ToneHoles::soundingFraction (id, note.openMask, note.halfMask);
            assert (std::abs (length (sections) / span - ratio) < 1e-9);
            assert (!sections.empty() && sections.size() <= full.size());
            for (std::size_t i = 0; i < sections.size(); ++i)
            {
                assert (sections[i].length > 0 && sections[i].length <= full[i].length);
                assert (sections[i].radius == full[i].radius);
            }
            const int reg = note.harmonic == 8 ? 36 : note.harmonic == 4 ? 24 : note.harmonic == 3 ? 19 :
                            note.harmonic == 2 ? 12 : 0;
            const int steps = Technique::holeCount (id) ? midi - Technique::mapFor (id).lowest - reg : 0;
            assert (std::abs (length (sections) / span - std::exp2 (-steps / 12.0)) < 1e-9);
            Bore bore;
            bore.prepare (48000, sections);
            for (int i = 0; i < 2000; ++i)
                assert (std::isfinite (bore.process (i == 0 ? 1.f : 0.f, true)));
            assert (bore.healthy());

            sections = full;
            const auto mount = PlayingBore::configure (sections, id, midi, preset.source);
            assert (std::abs (length (sections) / span - ratio * note.lengthRatio) < 1e-9);
            if (note.lengthRatio > 1.0)
                for (std::size_t i = 0; i < full.size(); ++i)
                    if (i != PlayingBore::variableSection (id, full.size()))
                        assert (sections[i].length == full[i].length);
            for (bool waveguide : { false, true })
            {
                HornVoice voice;
                voice.prepare (48000);
                bore.prepare (48000, sections, 0, mount);
                const bool installed = voice.install (bore);
                assert (installed);
                voice.setPickups (false, Instruments::pickupFraction (preset.source, 0), 1.0);
                voice.noteOn (midi, 0.8f, id, note);
                float sustained = 0, outlet = 0;
                for (int i = 0; i < 12000; ++i)
                {
                    const auto sample = voice.processStereo (preset.source == Instruments::Source::reed,
                                                       waveguide, preset.source == Instruments::Source::jet);
                    assert (std::isfinite (sample[0]) && std::isfinite (sample[1]));
                    if (i >= 6000)
                    {
                        sustained = std::max (sustained, std::abs (sample[0]));
                        outlet = std::max (outlet, std::abs (sample[1]));
                    }
                }
                assert (sustained > 1e-5f && outlet > 1e-5f);
            }
        }
    }
}
