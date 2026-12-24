#include "../source/audio-components/ToneHoles.h"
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
        p.setOffsets (preset.inputMm, preset.outputMm);
        const auto full = p.activeGeometry();
        const double span = length (full);
        double previous = 0;
        for (int i = 0; i < Technique::holeCount (id); ++i)
        {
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
            assert (!sections.empty() && sections.size() <= full.size());
            for (std::size_t i = 0; i < sections.size(); ++i)
            {
                assert (sections[i].length > 0 && sections[i].length <= full[i].length);
                assert (sections[i].radius == full[i].radius);
            }
            const int reg = note.harmonic == 4 ? 24 : note.harmonic == 3 ? 19 :
                            note.harmonic == 2 ? 12 : 0;
            const int steps = id <= 6 ? midi - Technique::mapFor (id).lowest - reg : 0;
            assert (std::abs (length (sections) / span - std::exp2 (-steps / 12.0)) < 1e-9);
            Bore bore;
            bore.prepare (48000, sections);
            for (int i = 0; i < 2000; ++i)
                assert (std::isfinite (bore.process (i == 0 ? 1.f : 0.f, true)));
            assert (bore.healthy());

            for (auto& section : sections) section.length *= note.lengthRatio;
            for (bool waveguide : { false, true })
            {
                HornVoice voice;
                voice.prepare (48000);
                bore.prepare (48000, sections);
                const bool installed = voice.install (bore);
                assert (installed);
                voice.noteOn (midi, 0.8f * note.air, note.tension, note.harmonic);
                float sustained = 0;
                for (int i = 0; i < 12000; ++i)
                {
                    const auto sample = voice.process (preset.source == Instruments::Source::reed,
                                                       waveguide, preset.source == Instruments::Source::jet);
                    assert (std::isfinite (sample));
                    if (i >= 6000) sustained = std::max (sustained, std::abs (sample));
                }
                assert (sustained > 1e-5f);
            }
        }
    }
}
