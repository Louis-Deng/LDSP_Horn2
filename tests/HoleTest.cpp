#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Bore/Profile.h"
#include "../Source/Audio/Voice/HornVoice.h"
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
            const auto registers = ToneHoles::registerMask (id);
            const unsigned bit = 1u << i;
            assert (ToneHoles::firstOpen (id, bit) == ((registers & bit) ? Technique::holeCount (id) : i));
            const double station = ToneHoles::fraction (id, i);
            // The extra neck speaker follows the extension bits in the pad chart.
            if ((i == 28 && (id == 42 || id == 48)) || (id == 54 && i == 25))
                assert (station > 0 && station < ToneHoles::fraction (id, 0));
            else
                assert (station > previous && station < 1);
            previous = station;
        }

        for (int midi = 0; midi < 128; ++midi)
        {
            const auto note = Technique::lookup (id, midi);
            if (!note.playable) continue;
            auto sections = full;
            const auto mount = PlayingBore::configure (sections, id, midi, preset.source);
            assert (std::abs (length (sections) - (span + mount.aperture) * note.lengthRatio) < 1e-9);
            const int stub = preset.source == Instruments::Source::jet ? 1 : 0;
            assert (mount.ventCount == Technique::holeCount (id) + stub);
            if (stub) assert (mount.vents[0].opening == 0);
            for (int i = 0; i < Technique::holeCount (id); ++i)
            {
                auto vent = mount.vents[std::size_t (i + stub)];
                assert (vent.position > 0 && vent.position < mount.rest);
                assert (vent.chimney > 0 && vent.radius > 0);
                assert (vent.opening == ((note.halfMask >> i) & 1 ? 0.5 : (note.openMask >> i) & 1));
                double x = 0;
                for (auto section : sections)
                {
                    x += section.length;
                    if (x >= vent.position - 1e-10) break;
                }
                assert (std::abs (x - vent.position) < 1e-9);
            }
            if (const auto cents = Instruments::concertCents[id]; cents != 0)
            {
                auto shifted = full;
                const auto tuned = PlayingBore::configure (shifted, id, midi, preset.source, cents);
                assert (tuned.ventCount == mount.ventCount && tuned.registerMask == mount.registerMask);
                assert (tuned.valveMask == mount.valveMask && tuned.slide == mount.slide);
                for (int i = stub; i < tuned.ventCount; ++i)
                {
                    const auto& a = mount.vents[std::size_t (i)];
                    const auto& b = tuned.vents[std::size_t (i)];
                    assert (a.opening == b.opening && a.radius == b.radius && a.chimney == b.chimney);
                    assert (std::abs ((b.position - a.position) - (tuned.rest - mount.rest)) < 1e-9);
                }
            }
            if (id == 4)
            {
                assert (std::abs (span - 0.652) < 1e-9);
                assert (std::abs (mount.rest - 0.652) < 1e-9);
                assert (std::abs (mount.vents[23].position - 0.5317) < 1e-9);
            }
            Bore bore;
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
