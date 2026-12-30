#include "../Source/Audio/Excitation/Articulation.h"
#include "../Source/Audio/Excitation/PressureDrive.h"
#include <cassert>

int main()
{
    for (double rate : { 44100., 48000., 96000. })
    {
        for (int family : { 0, 1, 2 })
        {
            double previous = 0;
            for (int velocity = 1; velocity <= 127; ++velocity)
            {
                Articulation attack;
                attack.start (rate, velocity / 127., family == 1, family == 2);
                double pressure = 0;
                for (int i = 0; i < .003 * rate; ++i)
                {
                    pressure = attack.step (pressure, 1);
                    assert (attack.opening() > 0);
                }
                const double drive = pressure * attack.opening();
                assert (drive > previous);
                if (velocity == 1) assert (drive < .1);
                if (velocity == 127) assert (drive > .94);
                previous = drive;
                for (int i = 0; i < .4 * rate; ++i) pressure = attack.step (pressure, 1);
                assert (pressure > .99999 && attack.opening() > .99999);
                for (int i = 0; i < .4 * rate; ++i) pressure = attack.step (pressure, 0);
                assert (pressure < 1e-12);
            }
        }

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
