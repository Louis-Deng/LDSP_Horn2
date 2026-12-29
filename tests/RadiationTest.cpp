#include "../Source/Audio/Bore/Bore.h"
#include <cassert>
#include <complex>

int main()
{
    for (const double rate : { 44100., 48000., 96000. })
    {
        Bore::Mount mount;
        mount.rest = mount.sounding = 0.6;
        mount.reflection = 0; // matched source isolates a single round trip
        mount.acoustic = true;
        const std::vector<Bore::Segment> pipe { { 0.3, 0.008 }, { 0.3, 0.008 } };
        Bore damped, clear;
        damped.prepare (rate, pipe, 0, mount);
        mount.acoustic = false;
        clear.prepare (rate, pipe, 0, mount);
        // Compare reflected spectra, factoring out the common bell load.
        std::array<std::complex<double>, 2> lossy {}, reference {};
        int arrival = -1;
        for (int i = 0; i < int (rate / 20); ++i)
        {
            const float impulse = i == 0 ? 1.f : 0.f;
            const double a = damped.process (impulse, true) - impulse;
            const double b = clear.process (impulse, true) - impulse;
            if (arrival < 0 && damped.radiatedAt (1) != 0) arrival = i;
            for (unsigned j = 0; j < 2; ++j)
            {
                const double hz = j ? 6000 : 200;
                const auto phase = std::polar (1., 2 * std::numbers::pi * hz * i / rate);
                lossy[j] += phase * a;
                reference[j] += phase * b;
            }
        }
        assert (std::abs (arrival - (0.85 - 0.004) * rate / 347.23) < 2);
        const double low = std::abs (lossy[0] / reference[0]);
        const double high = std::abs (lossy[1] / reference[1]);
        assert (high > 0 && high < low && low < 1);
        damped.reset();
        assert (damped.radiatedAt (1) == 0);

        // A larger circular aperture projects a wider range of delays
        // at the same broadside microphone. Verify the early edge.
        mount.acoustic = true;
        damped.prepare (rate, { { 0.6, 0.05 } }, 0, mount);
        arrival = -1;
        for (int i = 0; i < 0.004 * rate; ++i)
        {
            damped.process (i == 0 ? 1 : 0, true);
            if (arrival < 0 && damped.radiatedAt (1) != 0) arrival = i;
        }
        assert (std::abs (arrival - (0.85 - 0.025) * rate / 347.23) < 2);

        // The open side branch radiates before the bell. A sealed branch
        // changes compliance but cannot contribute external flow.
        mount.ventCount = 1;
        for (double opening : { 0., 0.5, 1. })
        {
            mount.vents[0] = { 0.3, 0.004, 0.003, opening };
            Bore matrix, guide;
            matrix.prepare (rate, pipe, 0, mount);
            guide.prepare (rate, pipe, 0, mount);
            double early = 0;
            for (int i = 0; i < int (rate / 10); ++i)
            {
                const float impulse = i == 0 ? 1.f : 0.f;
                assert (std::abs (matrix.process (impulse, false) - guide.process (impulse, true)) < 1e-6);
                assert (matrix.healthy() && guide.healthy());
                const double output = matrix.radiatedAt (0.5);
                assert (std::abs (output - guide.radiatedAt (0.5)) < 1e-8);
                if (i < 0.75 * rate / 347.23) early += output * output;
            }
            assert ((early > 0) == (opening > 0));

            // A 1 mm edited bore collapses to two delays. Multiple vents
            // can then share a single junction without a zero-delay loop.
            auto tiny = mount;
            tiny.rest = tiny.sounding = 0.001;
            tiny.ventCount = 18;
            for (int k = 0; k < tiny.ventCount; ++k)
                tiny.vents[std::size_t (k)] = { 0.00005 * (k + 1), 0.0005, 0.002, opening };
            guide.prepare (rate, { { 0.0002, 0.001 }, { 0.0008, 0.06 } }, 0, tiny);
            for (int i = 0; i < 1000; ++i)
            {
                guide.process (i == 0 ? 0.01f : 0.f, i % 2 == 0);
                assert (guide.healthy() && std::isfinite (guide.radiatedAt (0)));
            }
        }
    }
}
