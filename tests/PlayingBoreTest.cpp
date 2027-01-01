#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Bore/Profile.h"
#include <cassert>
#include <numeric>

int main()
{
    using Instruments::Source;
    // A repeated vent or slide position must select a different partial.
    // Check the combined interval against every key, including after an edit
    // that moves the section boundaries relative to the vent positions.
    auto length = [] (const auto& sections)
    {
        return std::accumulate (sections.begin(), sections.end(), 0.0,
                                [] (double total, auto section) { return total + section.length; });
    };
    for (int id = 1; id <= Instruments::count; ++id)
    {
        const auto& preset = Instruments::bank[id];
        Profile profile;
        profile.instrument = profile.fingering = id;
        profile.setPlayingOffsets (preset.inputMm, preset.outputMm);
        auto body = profile.activeGeometry();
        for (int pass = 0; pass < 2; ++pass)
        {
            if (pass == 1) body.front().length += 0.031;
            double rest = length (body);
            for (int key = 0; key < 128; ++key)
            {
                const auto note = Technique::lookup (id, key);
                if (!note.playable) continue;
                auto sections = body;
                const auto mount = PlayingBore::configure (sections, id, key, preset.source);
                const double path = length (sections);
                const double rotor = !pass && ModernSlides::uses (id) ? ModernSlides::loop (id, note.valves) * .001 : 0.;
                assert (std::abs (mount.rest - mount.aperture - rotor - rest) < 1e-9);
                assert (std::abs (mount.sounding + mount.extra - path) < 1e-9);
                for (double cents : { -50.0, 0.0, 50.0 })
                {
                    auto adjusted = body;
                    const auto tuned = PlayingBore::configure (adjusted, id, key, preset.source, cents);
                    const double expected = path * std::exp2 (-cents / 1200);
                    assert (std::abs (length (adjusted) - expected) < 1e-9);
                    assert (std::abs (tuned.sounding + tuned.extra - expected) < 1e-9);
                    assert (tuned.extra == mount.extra);
                    for (auto segment : adjusted)
                        assert (segment.length > 0 && segment.radius > 0);
                    if (preset.source == Source::lip && !pass)
                    {
                        assert (adjusted.front().length == sections.front().length);
                        assert (adjusted[1].length == sections[1].length);
                    }
                }
                // The first-open approximation is a nominal interval check.
                // The acoustic path now includes the downstream body.
                const auto ratio = ToneHoles::soundingFraction (id, note.openMask, note.halfMask);
                const double interval = 12 * std::log2 (note.harmonic * rest / (path * ratio));
                if (id == 4)
                {
                    // Measured drillings and cross-fingerings do not have
                    // an equal-tempered first-open-hole distance.
                    assert (mount.ventCount == 24);
                    assert (mount.vents[0].opening == (key >= 68 ? 1.0 : 0.0));
                }
                else if (Flute::uses (id))
                {
                    assert (mount.ventCount == Technique::holeCount (id) + (pass ? 0 : 1));
                    assert ((mount.aperture > 0) == !pass);
                    if (!pass) assert (mount.vents[0].position == mount.aperture);
                }
                else if (Saxophones::uses (id) || DoubleReed::uses (id) || Technique::clarinet (id))
                {
                    const auto mask = ToneHoles::registerMask (id);
                    assert (mount.ventCount == Technique::holeCount (id));
                    assert (mount.registerMask == (pass ? 0u : mask));
                    assert (ToneHoles::firstOpen (id, note.openMask) ==
                            ToneHoles::firstOpen (id, note.openMask & ~mask));
                }
                else if (Technique::valveMap (id))
                {
                    assert (mount.valveBody == (pass ? 0 : id));
                    double displayed = rest;
                    for (int section = 0; section < int (body.size()); ++section)
                        displayed += rest * Technique::displayedValveExtension (id, note.valves, section);
                    assert (std::abs (displayed - path) < 1.e-9);
                    assert (std::abs (path / rest - note.lengthRatio) < 1e-9);
                    if (note.valves == 7) assert (path < rest * std::sqrt (2.0));
                }
                else if (ModernSlides::uses (id)) assert (std::abs (path / rest - note.lengthRatio) < 1e-9);
                else assert (Technique::fundamentalMidi (id, key) + std::lround (interval) == key);
                assert (note.concertMidi == key);
            }
        }
    }

    // A push can exceed a tiny custom first section.
    std::vector<Bore::Segment> tiny { { 0.0001, 0.005 }, { 0.4999, 0.01 } };
    PlayingBore::configure (tiny, 0, -1, Source::manual, 50);
    assert (tiny.front().length > 0 && std::abs (length (tiny) - 0.5 * std::exp2 (-50.0 / 1200)) < 1e-9);

    for (auto type : { Source::manual, Source::jet, Source::lip, Source::reed, Source::stopped })
    {
        // 48 samples one way. Check both return signs and agreement through
        // several round trips, including the stopped pipe.
        std::vector<Bore::Segment> tube { { 0.34723, 0.008 } };
        auto m = PlayingBore::configure (tube, 0, 60, type);
        Bore bore;
        bore.prepare (48000, tube, 0, m);
        for (int i = 0; i < 960; ++i)
        {
            assert (std::abs (bore.feedback (true) - bore.feedback (false)) < 1e-5);
            auto pressure = bore.process (i == 0 ? 1.f : 0.f, true);
            assert (bore.healthy());
            if (i == 96)
                assert (type == Source::stopped ? pressure > 0 : pressure < 0);
        }
    }

    for (int id : { 7, 8 })
    {
        auto sections = Instruments::geometry (id);
        auto m = PlayingBore::configure (sections, id, Technique::mapFor (id).lowest, Source::lip);
        const double closed = id == 7 ? 2.7355 : 2.0115;
        assert (std::abs (m.rest - closed) < 1e-9);
        assert (std::abs (m.extra - closed * (std::sqrt (2.0) - 1)) < 1e-9);
        assert (std::abs (m.loopEnd - (id == 7 ? 1.689 : 1.239)) < 1e-9);
    }
    // A mic mounted 25% down a 96-sample tube must see the impulse at
    // sample 24, even as holes shorten the resonating column.
    for (int key : { 60, 64, 68, 71 })
    {
        std::vector<Bore::Segment> tube { { 0.69446, 0.008 } };
        const auto m = PlayingBore::configure (tube, 9, key, Source::jet);
        Bore bore;
        const double rate = 48000;
        bore.prepare (rate, tube, 0, m);
        double total = 0, moment = 0;
        for (int i = 0; i < 42; ++i)
        {
            bore.process (i == 0 ? 1.f : 0.f, true);
            total += bore.pickupAt (0.25);
            moment += i * bore.pickupAt (0.25);
        }
        assert (total > 0.8 && total <= 1.0 && std::abs (moment / total - 24) < 0.5);
    }
}
