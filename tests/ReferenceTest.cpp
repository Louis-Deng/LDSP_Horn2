// Feed the output of matlab/compareBores.m as ASCII on stdin.
#include "../Source/audio-components/Bore.h"
#include <cstdlib>
#include <iostream>

int main (int argc, char** argv)
{
    const int rate = argc == 2 ? std::atoi (argv[1]) : 0;
    if (rate < 32000 || rate > 192000) return 2;
    Bore bore;
    double peak = 0.0;
    bore.prepare (rate);
    const auto count = 2 * static_cast<int> (std::ceil (32768.0 * rate / 44100));
    for (int i = 0; i < count; ++i)
    {
        double expected;
        if (! (std::cin >> expected)) return 2;
        const float drive = i == 0 ? 1.0f : 0.0f;
        // Both methods advance together. Check their precomputed return
        // against the same external impulse before advancing either state.
        for (bool waveguide : { false, true })
        {
            const double error = std::abs (expected - (drive + bore.feedback (waveguide)));
            if (! std::isfinite (error)) return 1;
            peak = std::max (peak, error);
        }
        bore.process (drive, true);
    }
    if (! (std::cin >> std::ws).eof()) return 2;
    std::cout << rate << " Hz, peak normalized error " << peak << '\n';
    return peak < 1.0e-6 ? 0 : 1;
}
