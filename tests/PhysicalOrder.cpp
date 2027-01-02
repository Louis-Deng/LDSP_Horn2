// Offline only. See todo/physical-order.md for the experiment and build command.
#include "Source/Audio/Bore/PlayingBore.h"
#include "Source/Audio/Voice/HornVoice.h"
#include <cassert>
#include <cstdio>

using Tube = AcousticGeometry::Tube;

static void validate (const Tube& tube, const Bore::Mount& mount, int id, int key, double cents)
{
    const auto note = Technique::lookup (id, key);
    assert (note.playable && mount.acoustic);
    double mm = 0;
    for (auto s : tube)
    {
        assert (s.radius > 0 && s.length > 0);
        mm += 1000 * s.length;
    }
    double expected = id == 32 ? 698 : 535;
    if (id == 32)
    {
        assert (mount.valveBody == id && mount.valveMask == int (note.valves));
        assert (bool (note.valves & 16) == (key < 70));
        constexpr double loops[] {86, 42, 136, 234, 42};
        for (int i = 0; i < 5; ++i)
            if (note.valves & (1u << i)) expected += loops[i];
        assert (std::abs (tube[3].length - .005) < 1e-9);
        assert (std::abs (tube[3].radius - .001775) < 1e-9);
    }
    else
    {
        assert (mount.ventCount == 25 && mount.registerMask == 3);
        if (key >= 77 && key <= 88)
            assert ((note.openMask & ~3u) == Technique::lookup (id, key - 12).openMask);
        const double shift = PlayingBore::mouthpieceDelta (.535, cents);
        for (int i = 0; i < mount.ventCount; ++i)
        {
            const auto& v = mount.vents[i];
            const auto d = Saxophones::sopraninoHoles[i];
            assert (std::abs (v.position - shift - d.x * .001) < 1e-9);
            assert (std::abs (v.radius - d.diameter * .0005) < 1e-9);
            assert (std::abs (v.chimney - d.height * .001) < 1e-9);
            assert (v.opening == ((note.openMask >> i) & 1u));
        }
    }
    assert (std::abs (mm - expected * std::exp2 (-cents / 1200)) < 1e-6);
}

// Trial 1 reserves a sample for the restriction. Trial 2 also matches cup
// volume and throat length/area. Leave all downstream boundaries fixed.
static void trial (Tube& tube, int model, int rate)
{
    const double step = 347.23 / rate;
    double cup = 0, volumeOverPi = 0;
    for (int i = 0; i < 3; ++i)
    {
        cup += tube[i].length;
        volumeOverPi += tube[i].length * tube[i].radius * tube[i].radius;
    }
    const auto throat = tube[3];
    const double end = std::round ((cup + throat.length) / step) * step;
    const double split = std::min (std::round (cup / step) * step, end - step);
    tube[4].length += cup + throat.length - end;
    if (model == 1)
    {
        for (int i = 0; i < 3; ++i) tube[i].length = split / 3;
        tube[3].length = end - split;
        return;
    }
    tube.erase (tube.begin(), tube.begin() + 4);
    tube.insert (tube.begin(), {{split, std::sqrt (volumeOverPi / split)},
                               {end - split, throat.radius * std::sqrt ((end - split) / throat.length)}});
}

int main()
{
    int id, key, rate, model, cc;
    double cents;
    while (std::scanf ("%d%d%d%d%d%lf", &id, &key, &rate, &model, &cc, &cents) == 6)
    {
        if ((id != 32 && id != 56) || key < 0 || key > 127 || (model && id != 32)) return 1;
        assert ((id == 32 || id == 56) && (rate == 44100 || rate == 48000 || rate == 96000));
        const auto source = Instruments::bank[id].source;
        auto tube = Instruments::geometry (id);
        auto mount = PlayingBore::configure (tube, id, key, source, cents);
        validate (tube, mount, id, key, cents);
        if (cc == -2)
        {
            for (auto s : tube) std::printf ("%.12g %.12g\n", s.length, s.radius);
            continue;
        }
        if (model) trial (tube, model, rate);
        if (cc <= 0) mount.reflection = 0;
        if (cc == -1) mount.ventCount = mount.registerMask = 0;
        Bore bore;
        bore.prepare (rate, tube, 0, mount);
        if (cc <= 0)
        {
            for (int n = 0; n < rate / 4; ++n)
            {
                const float impulse = n == 0 ? 1.f : 0.f;
                const float x = bore.process (impulse, true) - impulse;
                if (std::fwrite (&x, sizeof (float), 1, stdout) != 1) return 1;
            }
        }
        else
        {
            HornVoice voice;
            voice.prepare (rate);
            voice.setMouthpieceCents (cents);
            voice.setPickups (false, Instruments::pickupFraction (source, 36),
                              Instruments::pickupFraction (source, 64));
            voice.reset();
            voice.selectFactory (bore);
            voice.noteOn (key, .8f, id, Technique::lookup (id, key));
            voice.setSustainControls (cc, 0, 64, 8192);
            for (int n = 0; n < rate * 3 / 5; ++n)
            {
                const auto x = voice.processStereo (id == 56, true, false);
                if (n >= rate * 44 / 100 && std::fwrite (x.data(), sizeof (float), 2, stdout) != 2) return 1;
            }
        }
        if (!bore.healthy()) return 1;
    }
}
