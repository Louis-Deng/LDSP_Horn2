#include "../Source/Audio/Voice/HornVoice.h"
#include "../Source/Audio/Bore/Profile.h"
#include <cassert>
#include <iostream>

int main()
{
    constexpr double totals[] { 0, 519.4, 597, 662, 652, 711, 612, 2735.5, 2011.5, 655, 270, 898, 2440, 1400, 3700, 5500, 1075, 1441, 2780, 2790, 2750, 1250, 2750, 1390, 1380, 2780, 4900, 3700, 4120, 677.3, 2060, 3720, 698, 1118, 1055, 2780, 1048, 2080, 5510, 2260, 691, 487, 1627, 5500, 825, 1255, 1045, 1015, 3110, 1282, 1342.5, 582, 516, 850, 2020, 2921, 535, 2900, 3800 };
    static_assert (std::size (totals) == Instruments::count + 1);
    for (int id = 1; id <= Instruments::count; ++id)
    {
        using Instruments::Source;
        const auto source = Instruments::bank[id].source;
        assert (source == (id <= 3 || id == 9 || id == 10 || id == 44 || id == 45 ? Source::jet :
                           (id >= 4 && id <= 6) || id == 11 || id == 12 || id == 16 || id == 17 || id == 29 || (id >= 39 && id <= 56) ? Source::reed : Source::lip));
        const double start = source == Source::jet ? 0.0 : source == Source::reed ? 0.33 : 0.85;
        assert (Instruments::pickupFraction (source, 0) == start);
        assert (Instruments::pickupFraction (source, 100) == 1.0);
        assert (std::abs (Instruments::pickupFraction (source, 50) - (start + 1) * 0.5) < 1e-12);
        Profile p;
        p.instrument = id;
        p.count = Instruments::segmentCount (id);
        p.mm = Instruments::lengthMm (id);
        assert (p.roll (Profile::widths, 1) == p);
        assert (p.roll (Profile::number, 1).count == p.count);
        assert (p.roll (0, 1).instrument == 0);
        const auto& preset = Instruments::bank[id];
        p.setOffsets (preset.inputMm, preset.outputMm);
        constexpr double active[] { 0, 502.4, 580, 645, 652, 711, 612, 2735.5, 2011.5, 638, 262, 898, 2440, 1400, 3700, 5500, 1075, 1441, 2780, 2790, 2750, 1250, 2750, 1390, 1380, 2780, 4900, 3700, 4120, 677.3, 2060, 3720, 698, 1118, 1055, 2780, 1048, 2080, 5510, 2260, 691, 487, 1627, 5500, 802, 1226, 1045, 1015, 3110, 1282, 1342.5, 582, 516, 850, 2020, 2921, 535, 2900, 3800 };
        const auto sections = p.activeGeometry();
        double span = 0;
        for (auto s : sections) span += s.length * 1000;
        assert (std::abs (span - active[id]) < 1e-8);
        auto extreme = p;
        extreme.setOffsets (6000, 6000);
        double minimum = 0;
        for (auto s : extreme.activeGeometry()) minimum += s.length * 1000;
        assert (std::abs (minimum - 1) < 1e-8);
        const auto full = p.geometry();
        assert (int (full.size()) == p.count);
        double mm = 0;
        for (auto s : full)
        {
            assert (s.length > 0 && s.radius > 0);
            mm += s.length * 1000;
        }
        assert (std::abs (mm - totals[id]) < 1e-8);
        for (double rate : { 44100., 48000., 96000. })
        {
            for (bool useWaveguide : { false, true })
            {
                Bore bore;
                bore.prepare (rate, sections);
                HornVoice voice;
                voice.prepare (rate);
                const bool installed = voice.install (bore);
                assert (installed);
                voice.noteOn (60, 0.8f);
                double peak = 0;
                for (int i = 0; i < rate; ++i)
                {
                    const double sample = voice.process (source == Source::reed, useWaveguide, source == Source::jet);
                    assert (std::isfinite (sample));
                    if (i > rate / 2) peak = std::max (peak, std::abs (sample));
                }
                assert (peak > 1e-5);
            }
            Bore matrix, waveguide;
            matrix.prepare (rate, sections);
            waveguide.prepare (rate, sections);
            double energy = 0;
            for (int i = 0; i < 12000; ++i)
            {
                const float drive = i == 0 ? 1.f : 0.f;
                const auto a = matrix.process (drive, false);
                const auto b = waveguide.process (drive, true);
                assert (std::abs (a - b) < 1e-4);
                if (i > 0) energy += a * a;
            }
            assert (energy > 0);
            assert (matrix.healthy() && waveguide.healthy());
        }
        std::cout << Instruments::name (id) << " OK" << std::endl;
    }
}
