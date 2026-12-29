#include "../Source/Audio/Excitation/Articulation.h"
#include "../Source/Audio/Excitation/PressureDrive.h"
#include <cassert>

int main()
{
    for (double rate : { 44100., 48000., 96000. })
    {
        Articulation hard, soft;
        hard.start (rate, 1, false, false);
        soft.start (rate, 0, false, false);
        double ph = 0, ps = 0;
        for (int i = 0; i < 0.003 * rate; ++i)
        {
            ph = hard.step (ph, true);
            ps = soft.step (ps, true);
        }
        // Pressure develops while the tongue still seals the aperture.
        assert (ph > ps && ps > 0);
        assert (hard.opening() == 0 && soft.opening() > 0);
        for (int i = 0; i < 0.3 * rate; ++i)
        {
            ph = hard.step (ph, true);
            ps = soft.step (ps, true);
        }
        assert (std::abs (ph - ps) < 1e-5 && hard.opening() > 0.999);
        for (int i = 0; i < 0.3 * rate; ++i) ph = hard.step (ph, false);
        assert (ph < 1e-12);

        double clarinet = 0;
        for (int map : { 4, 5, 6, 11, 12, 13, 9, 10 })
        {
            PressureDrive source;
            source.setRegister (370, rate, map);
            const bool jet = map == 9 || map == 10;
            auto step = [&] (double opening)
            {
                return source.flow ({ 0.7, 0 }, 0, rate, 0.3, !jet && map != 13, jet,
                                    300, 1, jet, 0, opening);
            };
            assert (step (0) == 0);
            for (int n = 0; n < rate / 4; ++n) step (1);
            const double settled = step (1);
            // A steady supply with no returning wave cannot sing.
            for (int n = 0; n < rate / 20; ++n)
                assert (std::abs (step (1) - settled) < 1e-8);
            if (map == 4) clarinet = settled;
            if (map == 5 || map == 6 || map == 11 || map == 12)
                assert (std::abs (clarinet - settled) > 0.001);
        }
    }
}
