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
            const double rest = length (body);
            for (int key = 0; key < 128; ++key)
            {
                const auto note = Technique::lookup (id, key);
                if (!note.playable) continue;
                auto sections = body;
                const auto mount = PlayingBore::configure (sections, id, key, preset.source);
                const double path = length (sections);
                assert (std::abs (mount.rest - rest) < 1e-9);
                assert (std::abs (mount.sounding + mount.extra - path) < 1e-9);
                for (double cents : { -50.0, 0.0, 50.0 })
                {
                    auto adjusted = body;
                    const auto tuned = PlayingBore::configure (adjusted, id, key, preset.source, cents);
                    const double expected = path * std::exp2 (-cents / 1200);
                    assert (std::abs (length (adjusted) - expected) < 1e-9);
                    assert (std::abs (tuned.sounding + tuned.extra - expected) < 1e-9);
                    assert (tuned.extra == mount.extra);
                    assert (adjusted.size() == sections.size());
                    for (std::size_t i = 0; i < adjusted.size(); ++i)
                    {
                        assert (adjusted[i].length > 0 && adjusted[i].radius == sections[i].radius);
                        if (cents == 0 || (cents < 0 && i > 0))
                            assert (adjusted[i].length == sections[i].length);
                    }
                }
                const double interval = 12 * std::log2 (note.harmonic * rest / path);
                assert (Technique::fundamentalMidi (id, key) + std::lround (interval) == key);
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

    for (int id : { 8, 9 })
    {
        auto sections = Instruments::geometry (id);
        auto m = PlayingBore::configure (sections, id, Technique::mapFor (id).lowest, Source::lip);
        const double closed = id == 8 ? 2.6775 : 2.0015;
        assert (std::abs (m.rest - closed) < 1e-9);
        assert (std::abs (m.extra - closed * (std::sqrt (2.0) - 1)) < 1e-9);
        assert (std::abs (sections.front().length - m.extra - (id == 8 ? 1.6595 : 1.229)) < 1e-9);
    }
    // A mic mounted 25% down a 96-sample tube must see the impulse at
    // sample 24, even as holes shorten the resonating column.
    for (int key : { 60, 64, 68, 71 })
    {
        std::vector<Bore::Segment> tube { { 0.69446, 0.008 } };
        const auto m = PlayingBore::configure (tube, 10, key, Source::jet);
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
        assert (std::abs (total - 1.0) < 1e-6 && std::abs (moment - 24) < 0.25);
    }
}
