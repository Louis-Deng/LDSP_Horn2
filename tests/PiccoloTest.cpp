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
    double rms {}, cents {}, vibratoCents {}, first {}, second {};
};

void checkVents()
{
    // At a fixed wheel position, vent loading varies by fingering and
    // register changes reduce pitch travel. Check both ends of the hole map.
    Sustain sustain;
    auto lift = [&] (int note)
    {
        sustain.start (Technique::lookup (10, note), 48000, 10);
        sustain.set (80, 0, 64, 16383, true);
        return sustain.next (1.0);
    };
    const auto closed = lift (74);
    const auto open = lift (85);
    // E5 and E6 use the same vent pattern across the octave.
    const auto lower = lift (76);
    const auto upper = lift (88);
    assert (open.admittance > closed.admittance && closed.admittance > 0);
    assert (lower.pitch > upper.pitch && upper.pitch > 1);
    sustain.set (80, 0, 64, 8192, true);
    const auto neutral = sustain.next (1.0);
    assert (neutral.pitch == 1 && neutral.admittance == 0);
}

void check (int rate, bool waveguide)
{
    HornVoice voice;
    start (voice, 10, rate);
    voice.setSustainControls (0, 0, 64, 8192);
    for (int i = 0; i < rate / 10; ++i)
        assert (voice.process (false, waveguide, true) == 0);
    // Track pitch every 10 ms by measuring phase drift at the fundamental.
    // Project a full second of drift onto the requested vibrato frequency.
    auto measure = [&] (int expression, int depth, int speed, int wheel, int modulationHz = 3)
    {
        voice.setSustainControls (expression, depth, speed, wheel);
        Phasor previous {}, modulation {};
        double energy = 0, mean = 0, first = 0, second = 0;
        const int size = rate / 100;
        for (int frame = -30; frame < 100; ++frame)
        {
            Phasor fundamental {}, octave {};
            for (int i = 0; i < size; ++i)
            {
                const double sample = voice.process (false, waveguide, true);
                assert (std::isfinite (sample) && std::abs (sample) <= 1);
                if (frame >= 0) energy += sample * sample;
                const double window = 0.5 - 0.5 * std::cos (tau * i / size);
                const auto reference = std::polar (1.0, -tau * 880 * (frame * size + i) / rate);
                fundamental += sample * window * reference;
                octave += sample * window * reference * reference;
            }
            if (frame >= 0)
            {
                // Sum power across frames so slight detuning cannot cancel a partial.
                first += std::norm (fundamental);
                second += std::norm (octave);
                const double drift = std::arg (fundamental * std::conj (previous));
                const double cents = 1200 * std::log2 (1 + drift * 100 / (tau * 880));
                mean += cents;
                modulation += cents * std::polar (1.0, tau * modulationHz * frame / 100);
            }
            previous = fundamental;
        }
        return Measurement { std::sqrt (energy / rate), mean / 100, std::abs (modulation) / 50, first, second };
    };

    const auto normal = measure (80, 0, 64, 8192);
    // Sweep through the overblow threshold and back without retriggering.
    const auto strong = measure (110, 0, 64, 8192);
    const auto shortened = measure (111, 0, 64, 8192);
    const auto maximum = measure (127, 0, 64, 8192);
    const auto recovered = measure (110, 0, 64, 8192);
    assert (normal.first > normal.second && strong.first > strong.second);
    // The shorter jet changes the feedback phase. A5 stays on its
    // first mode even at maximum breath with this physical fingering.
    assert (shortened.first > shortened.second && maximum.first > maximum.second);
    assert (shortened.cents > strong.cents + 2 && maximum.cents > shortened.cents);
    assert (shortened.second / shortened.first > strong.second / strong.first);
    assert (shortened.rms > 1e-5 && maximum.rms > 1e-5);
    assert (recovered.first > recovered.second && std::abs (recovered.cents - strong.cents) < 1);

    const auto soft = measure (48, 0, 64, 8192);
    const auto silent = measure (0, 0, 64, 8192);
    assert (normal.rms > soft.rms && soft.rms > 1e-5 && silent.rms < 1e-5);
    const auto up = measure (80, 0, 64, 16383);
    const auto down = measure (80, 0, 64, 0);
    assert (up.cents > normal.cents + 2 && up.cents < normal.cents + 10);
    assert (down.cents < normal.cents - 2 && down.cents > normal.cents - 10);
    const auto light = measure (80, 64, 0, 8192, 3);
    const auto slow = measure (80, 127, 0, 8192, 3);
    const auto fast = measure (80, 127, 127, 8192, 8);
    assert (normal.vibratoCents < 1);
    assert (light.vibratoCents > 1 && light.vibratoCents < slow.vibratoCents - 1);
    assert (slow.vibratoCents > 3 && slow.vibratoCents < 6);
    assert (fast.vibratoCents > 3 && fast.vibratoCents < 6);
    assert (std::abs (fast.cents - normal.cents) < 1);

    // Identical breath seeds should give identical audio in Unrestricted mode.
    HornVoice reference;
    start (voice, 0, rate);
    start (reference, 0, rate);
    voice.setSustainControls (0, 127, 127, 0);
    for (int i = 0; i < rate / 4; ++i)
        assert (voice.process (false, waveguide, true) == reference.process (false, waveguide, true));
}
}

int main()
{
    checkVents();
    Sustain pressure;
    pressure.start (Technique::lookup (10, key), 48000, 10);
    double previous = -1;
    for (int cc = 0; cc <= 127; ++cc)
    {
        pressure.set (cc, 0, 64, 8192, true);
        const double kPa = pressure.next (1).pressure;
        assert (kPa > previous);
        if (cc == 0) assert (kPa == 0);
        if (cc == 64) assert (std::abs (kPa - 0.72 * 0.89) < 1e-9);
        if (cc == 80) assert (std::abs (kPa - 0.72) < 1e-9);
        previous = kPa;
    }
    for (int rate : { 44100, 48000 })
        for (bool waveguide : { false, true })
            check (rate, waveguide);
}
