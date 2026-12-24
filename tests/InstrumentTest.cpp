#include "../Source/audio-components/Profile.h"
#include <cassert>
#include <iostream>

int main()
{
    constexpr double totals[] { 0, 502.4, 580, 645, 509, 396, 487, 600, 2677.5, 2001.5 };
    static_assert (std::size (totals) == Instruments::count + 1);
    for (int id = 1; id <= Instruments::count; ++id)
    {
        Profile p;
        p.instrument = id;
        p.count = Instruments::segmentCount (id);
        p.mm = Instruments::lengthMm (id);
        assert (p.roll (Profile::widths, 1) == p);
        assert (p.roll (Profile::number, 1).count == p.count);
        assert (p.roll (0, 1).instrument == 0);
        const auto sections = p.geometry();
        assert (int (sections.size()) == p.count);
        double mm = 0;
        for (auto s : sections)
        {
            assert (s.length > 0 && s.radius > 0);
            mm += s.length * 1000;
        }
        assert (std::abs (mm - totals[id]) < 1e-8);
        for (double rate : { 44100., 48000., 96000. })
        {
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
