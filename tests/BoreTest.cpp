// c++ -std=c++20 -O2 tests/BoreTest.cpp -o /tmp/test-bore && /tmp/test-bore
#include "../source/audio-components/Bore.h"
#include <cassert>
#include <cmath>
#include <random>

// Reflections from junctions alone have even round-trip lengths. The first
// odd echo isolates the second sample of the outlet filter response, given
// by the derivative of R((q+w)/(1+wq)) at q = 0, times both transmissions.
static double expectedOddEcho (double rate)
{
    const double w = (44100 - rate) / (44100 + rate);
    const double a = 1 - 0.3801*w + 0.0119*w*w;
    const double b = -0.98*(0.221 + 0.4108*w);
    const double derivative = (-0.98*0.4108*a - b*(-0.3801 + 0.0238*w)) / (a*a);
    const double r1 = 5.0/13, r2 = 9.0/41;
    return 2*(1-r1*r1)*(1-r2*r2) * derivative * (1-w*w);
}

static void checkProfiles()
{
    Bore matrix, waveguide;
    matrix.prepare (44100.0, { { 0.35, 0.008 } });
    for (int i = 0; i <= 88; ++i)
    {
        const double y = matrix.process (i == 0 ? 1.0f : 0.0f, false);
        const double expected = i == 0 ? 1.0 : i == 88 ? -0.43316 : 0.0;
        assert (std::abs (y - expected) < 1.0e-6);
    }

    for (const int count : { 3, 4, 128, 257 })
    {
        const auto profile = Bore::makeSegments (count, 0);
        const auto repeat = Bore::makeSegments (count, 0);
        const auto other = Bore::makeSegments (count, 65535);
        assert (profile.size() == static_cast<std::size_t> (count));
        double length = 0;
        const double mean = 0.180 / count;
        for (std::size_t i = 0; i < profile.size(); ++i)
        {
            const auto [l, r] = profile[i];
            length += l;
            assert (l >= 0.7 * mean && l <= 1.3 * mean);
            assert (r >= 0.008 && r <= 0.015);
            if (i > 0) assert (std::abs (r - profile[i-1].radius) <= 0.001);
            assert (l == repeat[i].length && r == repeat[i].radius);
            assert (l != other[i].length && r != other[i].radius);
        }
        assert (std::abs (length - 0.180) < 1e-12);
    }

    for (double rate : { 44100., 48000., 88200., 96000., 192000. })
    {
        const auto firstOdd = 2 * std::lround (0.180 * rate / 347.23) + 1;
        matrix.prepareRandom (rate, 257, 0);
        for (const int count : { 3, 4, 128, 257 })
        for (const int seed : { 0, 42, 65535 })
        {
            matrix.prepareRandom (rate, count, seed);
            waveguide.prepare (rate, Bore::makeSegments (count, seed));
            for (int i = 0; i < 4096; ++i)
            {
                const float impulse = i == 0 ? 1.0f : 0.0f;
                const float a = matrix.process (impulse, false);
                const float b = waveguide.process (impulse, true);
                assert (std::isfinite (a) && std::abs (a - b) < 1e-6f);
                if (i < firstOdd && (i % 2) == 1) assert (std::abs (a) < 1e-6f);
                if (i == firstOdd) assert (std::abs (a) > 0.001f);
            }
        }
    }
}

int main()
{
    checkProfiles();
    Bore bore, reference;
    std::mt19937 random (123);
    std::uniform_real_distribution<float> noise (-0.01f, 0.01f);
    for (double rate : { 32000., 44100., 88200., 48000., 96000., 192000. })
    {
        // Deliberately leave both engines ringing before changing sample rate.
        bore.process (1.0f, true);
        reference.process (1.0f, false);
        bore.prepare (rate);
        reference.prepare (rate);
        const auto firstEcho = 2 * std::lround (0.02 * rate / 347.23);
        const auto oddEcho = firstEcho + 2 * std::lround (0.07 * rate / 347.23)
                                       + 2 * std::lround (0.09 * rate / 347.23) + 1;
        for (int i = 0; i < 2 * rate; ++i)
        {
            const float drive = i == 0 ? 1.0f : 0.0f;
            const auto previous = bore.feedback (false);
            assert (std::abs (previous - reference.feedback (true)) < 1e-6f);
            const float q1 = bore.process (drive, false);
            const float q2 = reference.process (drive, true);
            assert (std::abs (q1 - drive - previous) < 1e-6f);
            assert (std::abs (q1 - q2) < 1e-6f);
            if (i == 0) assert (q1 == 1.0f);
            if (i > 0 && i < firstEcho) assert (std::abs (q1) < 1e-6f);
            if (i == firstEcho) assert (std::abs (q1 - 2.0 * 5.0 / 13.0) < 1e-6);
            if (i < oddEcho && (i % 2) == 1) assert (std::abs (q1) < 1e-6f);
            if (i == oddEcho) assert (std::abs (q1 - expectedOddEcho (rate)) < 1e-6);
            if (i > rate) assert (std::abs (q1) < 1e-5f);
        }

        bore.reset();
        reference.reset();
        for (int i = 0; i < 20000; ++i)
        {
            const float drive = noise (random);
            const auto switched = bore.process (drive, i % 2 == 0);
            assert (std::abs (switched - reference.process (drive, true)) < 1e-6f);
        }
        bore.reset();
        for (int i = 0; i < 1024; ++i)
            assert (bore.process (0.0f, i % 2 == 0) == 0.0f);
    }
}
