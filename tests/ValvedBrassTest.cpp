#include "../Source/Audio/Bore/FactoryBores.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>

// Change a control under sustained breath. Only the active response
// band should affect the note, while valve controls affect every band.
static void checkLiveSettings()
{
    auto render = [] (int control)
    {
        HornVoice voice;
        voice.prepare (48000);
        Bore bore;
        auto body = Instruments::geometry (13);
        auto mount = PlayingBore::configure (body, 13, 58, Instruments::Source::lip);
        bore.prepare (48000, body, 0, mount);
        const bool installed = voice.install (bore, true);
        assert (installed);
        voice.noteOn (58, .8f, 13, Technique::lookup (13, 58));
        auto values = Brass::defaults (13);
        std::vector<float> samples;
        for (int i = 0; i < 24000; ++i)
        {
            if (i == 12000)
            {
                if (control == 1) values.response[0] = .5;
                if (control == 2) values.response[1] = .5;
                if (control == 3) values.gap = .024;
                if (control == 4) values.travel = .001;
                if (control == 5) values.limit = .08;
                if (control == 6) values.load = .025;
                if (control) voice.setLipSettings (13, values);
            }
            const float x = voice.process (false, true);
            assert (std::isfinite (x));
            samples.push_back (x);
        }
        return samples;
    };
    const auto baseline = render (0);
    for (int i = 1; i <= 6; ++i)
    {
        const auto changed = render (i);
        assert (std::equal (baseline.begin(), baseline.begin() + 12000, changed.begin()));
        assert ((baseline == changed) == (i == 2));
    }
}

int main()
{
    checkLiveSettings();
    constexpr double loops[][3] { { 175, 85, 280 }, { 450, 220, 740 }, { 673, 327, 1065 } };
    constexpr unsigned masks[] { 7, 5, 6, 3, 1, 2, 0 };
    FactoryBores bank;
    bank.prepare (48000);
    for (int id : { 13, 14, 15 })
    {
        const auto low = Technique::mapFor (id).lowest;
        const auto lip = Instruments::Source::lip;
        auto open = Instruments::geometry (id);
        const auto start = AcousticGeometry::refine (open, id) + 1;
        for (int offset = 0; offset <= 6; ++offset)
        {
            auto path = Instruments::geometry (id);
            const auto mount = PlayingBore::configure (path, id, low + offset, lip);
            assert (unsigned (mount.valveMask) == masks[offset]);
            assert (path.size() == open.size());
            double extra = 0;
            for (std::size_t i = 0; i < path.size(); ++i)
            {
                const auto v = i - start;
                const double added = v < 3 && (masks[offset] & (1u << v)) ? loops[id - 13][v] * .001 : 0;
                assert (std::abs (path[i].length - open[i].length - added) < 1e-9);
                assert (path[i].radius == open[i].radius);
                extra += added;
            }
            assert (std::abs (mount.extra - extra) < 1e-9);
        }

        Profile p;
        p.instrument = p.fingering = id;
        p.type = lip;
        auto path = [&] (int offset)
        {
            p.midi = low + offset;
            auto* result = bank.find (p);
            assert (result);
            return result;
        };
        auto* first = path (6);
        assert (!path (5)->continueFingering (*first));
        assert (path (13)->continueFingering (*first));

        HornVoice voice;
        voice.prepare (48000);
        double previous = 0;
        for (int frames : { 33600, 2400 })
            for (int offset : { 6, 6, 13, 18, 22, 25, 28, 30, 6, 5, 4, 3, 2, 1, 0 })
            {
                auto* bore = path (offset);
                voice.noteOn (p.midi, .8f, id, Technique::lookup (id, p.midi));
                voice.selectFactory (*bore);
                voice.setSustainControls (80, 0, 64, 8192);
                double energy = 0;
                for (int n = 0; n < frames; ++n)
                {
                    const double x = voice.process (false, true);
                    assert (std::isfinite (x) && std::abs (x - previous) < .25);
                    previous = x;
                    if (n >= frames / 2) energy += x * x;
                }
                assert (bore->healthy() && energy > 1e-10);
            }
        voice.noteOff (p.midi);
        for (int i = 0; i < 48000; ++i) previous = voice.process (false, true);
        assert (std::abs (previous) < 1e-5);
    }
}
