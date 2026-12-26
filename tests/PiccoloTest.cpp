// c++ -std=c++20 -O2 tests/PiccoloTest.cpp -o Builds/tests/PiccoloTest && Builds/tests/PiccoloTest
#include "../Source/Audio/Voice/HornVoice.h"
#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Bore/Profile.h"
#include <cassert>
#include <complex>

namespace
{
constexpr double tau = 2 * std::numbers::pi;
constexpr int key = 81; // A5, 880 Hz
using Phasor = std::complex<double>;

void start (HornVoice& voice, int map, int rate)
{
    const auto& preset = Instruments::bank[map];
    Profile profile;
    profile.instrument = map;
    profile.setOffsets (preset.inputMm, preset.outputMm);
    auto sections = profile.activeGeometry();
    const auto mount = PlayingBore::configure (sections, map, key, preset.source);
    Bore bore;
    bore.prepare (rate, sections, 0, mount);
    voice.prepare (rate);
    const bool installed = voice.install (bore);
    assert (installed);
    voice.setPickups (true, 0, 1);
    voice.noteOn (key, 0.8f, map, Technique::lookup (map, key));
}

struct Measurement
{
    double rms {}, cents {}, vibratoCents {};
};

void checkVents()
{
    // At a fixed wheel position, vent loading varies by fingering and
    // register changes reduce pitch travel. Check both ends of the hole map.
    PiccoloSustain sustain;
    auto lift = [&] (int note)
    {
        sustain.start (Technique::lookup (11, note), 48000);
        sustain.set (127, 0, 64, 16383, true);
        return sustain.next (1.0);
    };
    const auto closed = lift (74);
    const auto open = lift (85);
    const auto upper = lift (86);
    assert (open.admittance > closed.admittance && closed.admittance > 0);
    assert (closed.pitch > upper.pitch && upper.pitch > 1);
    sustain.set (127, 0, 64, 8192, true);
    const auto neutral = sustain.next (1.0);
    assert (neutral.pitch == 1 && neutral.admittance == 0);
}

void check (int rate, bool waveguide)
{
    HornVoice voice;
    start (voice, 11, rate);
    voice.setPiccoloControls (0, 0, 64, 8192);
    for (int i = 0; i < rate / 10; ++i)
        assert (voice.process (false, waveguide, true) == 0);
    // Track pitch every 10 ms by measuring phase drift at the fundamental.
    // Project a full second of drift onto the requested vibrato frequency.
    auto measure = [&] (int expression, int depth, int speed, int wheel, int modulationHz = 3)
    {
        voice.setPiccoloControls (expression, depth, speed, wheel);
        Phasor previous {}, modulation {};
        double energy = 0, mean = 0;
        const int size = rate / 100;
        for (int frame = -30; frame < 100; ++frame)
        {
            Phasor fundamental {};
            for (int i = 0; i < size; ++i)
            {
                const double sample = voice.process (false, waveguide, true);
                assert (std::isfinite (sample) && std::abs (sample) <= 1);
                if (frame >= 0) energy += sample * sample;
                const double window = 0.5 - 0.5 * std::cos (tau * i / size);
                fundamental += sample * std::polar (window, -tau * 880 * (frame * size + i) / rate);
            }
            if (frame >= 0)
            {
                const double drift = std::arg (fundamental * std::conj (previous));
                const double cents = 1200 * std::log2 (1 + drift * 100 / (tau * 880));
                mean += cents;
                modulation += cents * std::polar (1.0, tau * modulationHz * frame / 100);
            }
            previous = fundamental;
        }
        return Measurement { std::sqrt (energy / rate), mean / 100, std::abs (modulation) / 50 };
    };

    const auto normal = measure (127, 0, 64, 8192);
    const auto soft = measure (48, 0, 64, 8192);
    const auto silent = measure (0, 0, 64, 8192);
    assert (normal.rms > soft.rms && soft.rms > 1e-5 && silent.rms < 1e-5);
    const auto up = measure (127, 0, 64, 16383);
    const auto down = measure (127, 0, 64, 0);
    assert (up.cents > normal.cents + 10 && up.cents < normal.cents + 45);
    assert (down.cents < normal.cents - 10 && down.cents > normal.cents - 45);
    const auto light = measure (127, 64, 0, 8192, 3);
    const auto slow = measure (127, 127, 0, 8192, 3);
    const auto fast = measure (127, 127, 127, 8192, 8);
    assert (normal.vibratoCents < 1);
    assert (light.vibratoCents > 2 && light.vibratoCents < slow.vibratoCents - 2);
    assert (slow.vibratoCents > 10 && slow.vibratoCents < 18);
    assert (fast.vibratoCents > 10 && fast.vibratoCents < 18);
    assert (std::abs (fast.cents - normal.cents) < 1);

    // Identical breath seeds should give identical audio on the C flute.
    HornVoice reference;
    start (voice, 10, rate);
    start (reference, 10, rate);
    voice.setPiccoloControls (0, 127, 127, 0);
    for (int i = 0; i < rate / 4; ++i)
        assert (voice.process (false, waveguide, true) == reference.process (false, waveguide, true));
}
}

int main()
{
    checkVents();
    for (int rate : { 44100, 48000 })
        for (bool waveguide : { false, true })
            check (rate, waveguide);
}
