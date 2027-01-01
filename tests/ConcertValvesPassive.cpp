// Offline diagnostic only. Print the first four impedance maxima in Hz.
#include "../Source/Audio/Bore/AcousticGeometry.h"
#include <complex>
#include <cstdio>
#include <cassert>

using Complex = std::complex<double>;
using Tube = AcousticGeometry::Tube;

static void transform (std::vector<Complex>& samples)
{
    const auto n = samples.size();
    for (std::size_t i = 1, j = 0; i < n; ++i)
    {
        std::size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap (samples[i], samples[j]);
    }
    for (std::size_t m = 2; m <= n; m *= 2)
    {
        const auto advance = std::polar (1., -2 * std::numbers::pi / double (m));
        for (std::size_t i = 0; i < n; i += m)
        {
            Complex rotation = 1;
            for (std::size_t j = 0; j < m / 2; ++j)
            {
                const auto a = samples[i+j], b = samples[i+j+m/2] * rotation;
                samples[i+j] = a + b;
                samples[i+j+m/2] = a - b;
                rotation *= advance;
            }
        }
    }
}

// Independent frequency-domain cylinder cascade on the same solved profile.
static double transfer (const Tube& tube, double frequency)
{
    const double k = 2 * std::numbers::pi * frequency / 347.23;
    const double r = tube.back().radius;
    Complex z = Complex (.25*k*k*r*r, .61*k*r) / (r*r);
    for (auto it = tube.rbegin(); it != tube.rend(); ++it)
    {
        const double q = 1 / (it->radius * it->radius);
        const auto a = std::tanh (Complex (.00003 * std::sqrt (frequency) / it->radius, k) * it->length);
        z = q * (z + q*a) / (q + z*a);
    }
    return std::abs (z) * tube.front().radius * tube.front().radius;
}

int main()
{
    for (int id = 1; id <= Instruments::count; ++id)
    {
        if (!ConcertValves::uses (id)) continue;
        auto tube = Instruments::geometry (id);
        AcousticGeometry::refine (tube, id);
        std::printf ("| %s |", Instruments::name (id));
        for (int rate : { 44100,48000,96000,0 })
        {
            std::vector<Complex> response (rate > 50000 ? 262144 : 131072);
            if (rate)
            {
                Bore bore;
                Bore::Mount mount;
                mount.acoustic = true;
                mount.reflection = 0;
                bore.prepare (rate, tube, 0, mount);
                for (auto& sample : response)
                    sample = bore.process (&sample == &response[0] ? 1.f : 0.f, true);
                assert (bore.healthy());
                response[0] -= 1.;
                transform (response);
            }
            const double step = rate ? rate / double (response.size()) : .25;
            int peaks = 0;
            double a = 0, b = 0;
            for (std::size_t i = 1; i * step < 2400 && peaks < 4; ++i)
            {
                const auto y = rate ? std::abs ((1. + response[i]) / (1. - response[i]))
                                    : transfer (tube, i * step);
                if (b > a && b > y && b > 1.1)
                {
                    std::printf (" %.1f", (i-1)*step);
                    ++peaks;
                }
                a = b;
                b = y;
            }
            assert (peaks == 4);
            std::printf (" |");
        }
        std::puts ("");
    }
}
