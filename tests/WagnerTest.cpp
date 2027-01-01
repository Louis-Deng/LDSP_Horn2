#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>
#include <cstdio>

// Validate physical valve combinations separately from their sounding modes.
static void checkRoutes (int id)
{
    constexpr unsigned tenor[] { 0,2,1,3,6,8,10,9,11,14,13,15 };
    constexpr unsigned bass[] { 0,2,1,3,6,5,7,8,10,11,14,15 };
    constexpr double loops[][4] { {355,172,563,971}, {465,226,737,1890} };
    const auto map = Technique::mapFor (id);
    const int open = id == 57 ? 46 : 41;
    const double length = id == 57 ? 2900 : 3800;
    assert (ConcertValves::ports (id) == 4 && map.lowest == open-11 && map.highest == open+24);
    for (int key = map.lowest; key <= map.highest; ++key)
    {
        const auto note = Technique::lookup (id, key);
        assert (note.playable && note.harmonic >= 2 && note.harmonic <= 8);
        if (key <= open)
            assert (note.harmonic == 2 && note.valves == (id == 57 ? tenor : bass)[open-key]);
        double added = 0;
        for (int v = 0; v < 4; ++v)
            if (note.valves & (1u << v)) added += loops[id-57][v];
        auto sections = Instruments::geometry (id);
        auto mount = PlayingBore::configure (sections, id, key, Instruments::Source::lip);
        assert (mount.valveBody == id && mount.valveMask == int (note.valves));
        assert (std::abs (mount.rest * 1000 - length) < 1.e-6);
        assert (std::abs (mount.extra * 1000 - added) < 1.e-6);
        assert (std::abs (sections.back().radius * 2000 - (id == 57 ? 230 : 250)) < 1.e-6);
        for (int rate : {44100, 48000, 96000})
        {
            Bore bore;
            mount.reflection = 0;
            bore.prepare (rate, sections, 0, mount);
            double energy = 0;
            for (int i = 0; i < rate / 8; ++i)
            {
                const float input = i == 0 ? 1.f : 0.f;
                const auto reflected = bore.process (input, true) - input;
                energy += reflected * reflected;
            }
            assert (bore.healthy() && energy > 0 && energy <= 1.00001);
        }
    }
}

static void slur (int id, int frames, bool waveguide)
{
    const auto map = Technique::mapFor (id);
    HornVoice voice;
    voice.prepare (48000);
    Bore bores[2];
    double previous = 0, jump = 0;
    for (int key = map.lowest; key <= map.highest; ++key)
    {
        auto path = Instruments::geometry (id);
        const auto mount = PlayingBore::configure (path, id, key, Instruments::Source::lip);
        auto& bore = bores[key%2];
        bore.prepare (48000, path, 0, mount);
        voice.selectFactory (bore);
        voice.noteOn (key, .8f, id, Technique::lookup (id,key));
        voice.setSustainControls (80,0,64,8192);
        double energy = 0;
        for (int i = 0; i < frames; ++i)
        {
            const auto x = voice.process (false,waveguide);
            assert (std::isfinite (x));
            jump = std::max (jump, std::abs (x - previous));
            previous = x;
            if (i >= frames / 2) energy += x*x;
        }
        assert (bore.healthy() && energy > 1.e-10);
    }
    voice.noteOff (map.highest);
    for (int n = 0; n < 48000; ++n)
    {
        const auto x = voice.process (false,waveguide);
        if (n > 47000) assert (std::abs (x) < 1.e-5);
    }
    assert (jump < .25);
    std::printf ("%d %d %d max jump %.6f\n", id, frames, int (waveguide), jump);
}

int main()
{
    for (int id : {57,58})
    {
        checkRoutes (id);
        slur (id,4800,false);
        slur (id,30720,true);
    }
}
