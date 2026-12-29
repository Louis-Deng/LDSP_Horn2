#include "../Source/Audio/Bore/PlayingBore.h"
#include <cassert>
#include <complex>
#include <cstdio>

// Compare the first pressure resonance of the passive clarinet reductions.
// Use a unit volume flow impulse at a rigid drive plane. No note driver,
// register filter or microphone gain is present in this experiment.
static int peak (const AcousticGeometry::Tube& tube, Bore::Mount mount, int rate)
{
    mount.reflection = 1;
    mount.acoustic = true;
    Bore bore;
    bore.prepare (rate, tube, 0, mount);
    std::vector<double> response (std::size_t (rate / 2));
    for (std::size_t i = 0; i < response.size(); ++i)
        response[i] = bore.process (i == 0 ? 1.f : 0.f, true);
    assert (bore.healthy());
    int best = 0;
    double magnitude = 0;
    for (int f = 80; f <= 240; ++f)
    {
        const auto step = std::polar (1., 2 * std::numbers::pi * f / rate);
        std::complex<double> q { 1, 0 }, sum {};
        for (auto x : response) { sum += x * q; q *= step; }
        if (std::norm (sum) > magnitude)
        {
            best = f;
            magnitude = std::norm (sum);
        }
    }
    return best;
}

int main()
{
    for (int rate : { 44100, 48000, 96000 })
    {
        auto body = Instruments::geometry (4);
        auto full = body;
        auto open = body;
        body.erase (body.begin()); // remove the reference mouthpiece
        body.pop_back(); // compare the former barrel-to-bell-entry reduction
        auto trimmed = body;
        trimmed.resize (5);
        trimmed.back().length -= 0.0213; // 54.3 mm less the two omitted sections
        auto a = PlayingBore::configure (full, 4, 50, Instruments::Source::reed);
        auto b = PlayingBore::configure (open, 4, 51, Instruments::Source::reed);
        const auto legacy = peak (trimmed, {}, rate);
        const auto bare = peak (body, {}, rate);
        const auto closed = peak (full, a, rate);
        const auto vented = peak (open, b, rate);
        std::printf ("%d Hz sample rate, trimmed %d, body %d, assembled %d, vented %d Hz\n",
                     rate, legacy, bare, closed, vented);
        assert (legacy > bare && bare > closed && vented > closed);
    }
}
