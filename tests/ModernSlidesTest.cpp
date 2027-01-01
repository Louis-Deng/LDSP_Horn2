// Build as standalone C++20. All frequency analysis remains offline.
#include "../Source/Audio/Bore/FactoryBores.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>
#include <complex>
#include <cstdio>

using Complex = std::complex<double>;

// Independent rigid-pipe transmission calculation. A lossy propagation
// constant and an unflanged load approximate the wall and outlet losses.
static double transfer (const std::vector<Bore::Segment>& body, double hz)
{
    const double k = 2 * std::numbers::pi * hz / 347.23;
    const double kr = k * body.back().radius;
    Complex z = Complex (.25 * kr * kr, .61 * kr) / std::pow (body.back().radius, 2);
    for (auto i = body.rbegin(); i != body.rend(); ++i)
    {
        const double zc = 1 / (i->radius * i->radius);
        const double loss = 1.48e-5 * std::sqrt (hz) / i->radius;
        const auto t = std::tanh (Complex (loss, k + loss) * i->length);
        z = zc * (z + zc * t) / (zc + z * t);
    }
    return std::abs (z) * std::pow (body.front().radius, 2);
}

static void peaks (int id, int rate, const std::vector<Bore::Segment>& body,
                   Bore::Mount mount)
{
    Bore bore;
    mount.reflection = 0;
    bore.prepare (rate, body, 0, mount);
    std::vector<float> impulse (std::size_t (rate / 5));
    for (std::size_t n = 0; n < impulse.size(); ++n)
    {
        const float x = n == 0 ? 1.f : 0.f;
        impulse[n] = bore.process (x, true) - x;
    }
    assert (bore.healthy());
    for (bool reference : { false, true })
    {
        if (reference && rate != 48000) continue;
        int count = 0;
        std::vector<double> values;
        for (int f = 0; f <= 360; ++f)
        {
            Complex reflect {};
            if (!reference)
            {
                const auto step = std::polar (1., -2 * std::numbers::pi * f / rate);
                for (auto i = impulse.rbegin(); i != impulse.rend(); ++i)
                    reflect = reflect * step + double (*i);
            }
            values.push_back (reference ? transfer (body, f) : std::abs ((1. + reflect) / (1. - reflect)));
        }
        std::printf ("%d,%d,%s", id, rate, reference ? "transfer" : "waveguide");
        for (int f = 1; f < 360 && count < 4; ++f)
        {
            if (values[f] <= values[f-1] || values[f] < values[f+1] || values[f] < 2) continue;
            int a = f, b = f;
            while (a && values[a] > .707 * values[f]) --a;
            while (b < 360 && values[b] > .707 * values[f]) ++b;
            std::printf (",%d/%.1f/%d", f, values[f], b-a);
            ++count;
        }
        std::puts ("");
        assert (count == 4);
    }
}

int main()
{
    constexpr auto lip = Instruments::Source::lip;
    for (const int id : { 18, 19, 30, 31 })
    {
        const auto range = Technique::mapFor (id);
        const int first = ModernSlides::fundamental (id) + 12;
        const auto tube = Instruments::geometry (id);
        auto fixed = tube;
        const auto rest = PlayingBore::configure (fixed, id, first, lip);
        assert (rest.slide > 0 && rest.extra == 0);
        assert (std::abs (rest.rest * 1000 - ModernSlides::rest (id)) < 1e-6);
        assert (!Technique::lookup (id, range.lowest-1).playable);
        assert (!Technique::lookup (id, range.highest+1).playable);
        unsigned routes = 0;
        for (int rate : { 44100, 48000, 96000 })
        {
            peaks (id, rate, fixed, rest);
            for (int key = range.lowest; key <= range.highest; ++key)
            {
                const auto note = Technique::lookup (id, key);
                assert (note.playable && note.position >= 1 && note.position <= 7);
                routes |= 1u << note.valves;
                auto body = tube;
                auto mount = PlayingBore::configure (body, id, key, lip);
                assert (std::abs (mount.rest + mount.extra - rest.rest * note.lengthRatio) < 1e-8);
                const auto leg = std::size_t (rest.slide);
                for (std::size_t i = 0; i < body.size(); ++i)
                {
                    const double delta = (i == leg || i == leg+2) ? ModernSlides::travel (id, note)
                                       : i == leg+3 ? ModernSlides::loop (id, note.valves) : 0;
                    assert (std::abs (1000 * (body[i].length - fixed[i].length) - delta) < 1e-6);
                    assert (body[i].radius == fixed[i].radius);
                }
                Bore bore;
                mount.reflection = 0;
                bore.prepare (rate, body, 0, mount);
                double energy = 0;
                for (int n = 0; n < rate / 12; ++n)
                {
                    const auto y = bore.process (n == 0 ? 1.f : 0.f, true);
                    if (n) energy += y*y;
                }
                assert (bore.healthy() && energy > 0 && energy <= 1.001);
            }
        }
        assert (routes == (id == 30 ? 1u : id == 18 ? 3u : 15u));
        std::vector<Bore> bank (128);
        HornVoice voice;
        voice.prepare (48000);
        voice.setPickups (false, .85, 1.);
        double last = 0;
        for (int n : { range.lowest, first-3, first, first+7, first+12, range.highest })
        {
            auto body = tube;
            auto mount = PlayingBore::configure (body, id, n, lip);
            bank[n].prepare (48000, body, 0, mount);
        }
        for (int duration : { 24000, 2400 })
            for (int n : { first, first-3, range.lowest, first, first+7, first+12, range.highest, first })
            {
                voice.noteOn (n, .8f, id, Technique::lookup (id, n));
                voice.setSustainControls (80, 0, 64, 8192);
                voice.selectFactory (bank[n]);
                double energy = 0;
                for (int i = 0; i < duration; ++i)
                {
                    const double sample = voice.process (false, true);
                    assert (std::isfinite (sample) && std::abs (sample - last) < .25);
                    last = sample;
                    energy += sample * sample;
                }
                assert (energy > 1.e-9 && bank[n].healthy());
            }
        voice.noteOff (first);
        for (int n = 0; n < 24000; ++n) last = voice.process (false, true);
        assert (std::abs (last) < 1e-5);
    }
}
