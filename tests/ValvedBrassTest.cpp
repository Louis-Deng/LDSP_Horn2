#include "../Source/Audio/Bore/FactoryBores.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>

int main()
{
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
