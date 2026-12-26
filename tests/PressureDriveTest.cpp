#include "../source/audio-components/PressureDrive.h"
#include <cassert>

int main()
{
    for (const double rate : { 32000., 44100., 48000., 96000., 192000. })
    {
        // The tuned mode needs a perturbation to start and breath to
        // sustain it. A pitch change must preserve its phase and amplitude.
        PlayerMode mode;
        assert (!mode.enabled());
        mode.setPitch (440, rate);
        for (int i = 0; i < 100; ++i) assert (mode.step (0.8, 0) == 0);
        mode.step (0.8, 0.1);
        double peak = 0;
        for (int i = 0; i < rate / 5; ++i)
            peak = std::max (peak, std::abs (mode.step (0.8, 0)));
        assert (peak > 0.99 && peak < 1.01);
        mode.setPitch (880, rate);
        peak = 0;
        for (int i = 0; i < rate / 880; ++i)
            peak = std::max (peak, std::abs (mode.step (0.8, 0)));
        assert (peak > 0.99);
        for (int i = 0; i < rate / 5; ++i) mode.step (0, 0);
        assert (std::abs (mode.step (0, 0)) < 1e-12);
        mode.setPitch (0, rate);
        assert (!mode.enabled());

        MouthPressure mouth;
        mouth.prepare (rate);
        assert (mouth.next (0).pressure == 0.0);
        mouth.reset();
        const auto first = mouth.next (1);
        mouth.reset();
        assert (mouth.next (1).pressure == first.pressure);
        // Pressure has stochastic modulation around the commanded level.
        // A 220, 440 or 880 Hz pulse train would repeat with lag 50 ms.
        double sum = 0, power = 0, delta = 0;
        std::array<double, 9600> ring {};
        const int lag = int (rate / 20);
        for (int i = 0; i < rate; ++i)
        {
            const double p = mouth.next (1).pressure;
            assert (p > 0.7 && p < 1.3);
            sum += p;
            power += (p - 1) * (p - 1);
            auto& old = ring[static_cast<std::size_t> (i % lag)];
            if (i >= lag) delta += (p - old) * (p - old);
            old = p;
        }
        assert (std::abs (sum / rate - 1) < 0.01);
        assert (power > 0.1 && delta > power * 0.5);

        for (int source : { 0, 1, 2 })
        {
            PressureDrive drive;
            const auto flow = [&] (double p, double returning)
            {
                return drive.flow ({ p, 0.0 }, returning, rate, 0.5,
                                   source == 1, source == 2, 382);
            };
            // An ideal steady supply with no bore or noise must settle to
            // DC. Only a perturbation from the bore should launch a transient.
            double resting = 0;
            for (int n = 0; n < rate / 5; ++n) resting = flow (0.8, 0);
            for (int n = 0; n < rate / 50; ++n) assert (std::abs (flow (0.8, 0) - resting) < 1e-9);
            double change = 0;
            for (int n = 0; n < rate / 100; ++n)
                change = std::max (change, std::abs (flow (0.8, n == 0 ? 0.05 : 0) - resting));
            assert (change > 1e-4);
        }
    }
}
