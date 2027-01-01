// c++ -std=c++20 -O2 tests/SustainTest.cpp -o Builds/tests/SustainTest && Builds/tests/SustainTest
#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Bore/Profile.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>
#include <cstdlib>
#include <iostream>

namespace
{
constexpr int rate = 48000;

void checkFingering (int map, Technique::Note note)
{
    Sustain sustain;
    sustain.start (note, rate, map);
    double previous = -1;
    for (int cc = 0; cc <= 127; ++cc)
    {
        sustain.set (cc, 0, 64, 8192, true);
        const auto state = sustain.next (1);
        assert (state.pitch == 1 && state.pressure > previous);
        if (cc == 0) assert (state.pressure == 0);
        const bool flute = Instruments::bank[map].source == Instruments::Source::jet;
        assert ((state.octave > 0.5) == (flute && cc > 110));
        previous = state.pressure;
    }

    sustain.set (80, 0, 64, 0, true);
    const auto down = sustain.next (1);
    sustain.set (80, 0, 64, 16383, true);
    const auto up = sustain.next (1);
    assert (down.pitch < 1 && down.pitch > 0.8 && up.pitch > 1 && up.pitch < 1.25);
    assert (down.admittance >= 0 && up.admittance >= 0);
}

void checkVibrato (int map, int depth, int speed, int expectedHz)
{
    Sustain sustain;
    sustain.start (Technique::lookup (map, Technique::example (map)), rate, map);
    sustain.set (80, depth, speed, 8192, true);
    double previous = 1, peak = 0;
    int cycles = 0;
    for (int i = 0; i < rate; ++i)
    {
        const auto pitch = sustain.next (1).pitch;
        if (previous >= 1 && pitch < 1) ++cycles;
        peak = std::max (peak, std::abs (pitch - 1));
        previous = pitch;
    }
    assert (cycles == expectedHz);
    assert (depth == 0 ? peak == 0 : (peak > 0.001 && peak < 0.02));
}

void checkVoice (int map, bool waveguide)
{
    const auto& preset = Instruments::bank[map];
    const auto key = Technique::example (map);
    Profile profile;
    profile.instrument = map;
    profile.setOffsets (preset.inputMm, preset.outputMm);
    auto sections = profile.activeGeometry();
    const auto mount = PlayingBore::configure (sections, map, key, preset.source);
    Bore bore;
    bore.prepare (rate, sections, 0, mount);
    HornVoice voice;
    voice.prepare (rate);
    const bool installed = voice.install (bore);
    assert (installed);
    voice.setPickups (false, Instruments::pickupFraction (preset.source, 0), 1);
    voice.noteOn (key, 0.8f, map, Technique::lookup (map, key));

    auto energy = [&] (int expression, int depth = 0, int speed = 64, int wheel = 8192, int settle = rate / 4)
    {
        voice.setSustainControls (expression, depth, speed, wheel);
        double sum = 0;
        for (int i = -settle; i < rate / 4; ++i)
        {
            const auto sample = voice.processStereo (preset.source == Instruments::Source::reed,
                                                      waveguide, preset.source == Instruments::Source::jet);
            for (double value : sample)
            {
                assert (std::isfinite (value) && std::abs (value) < 1);
                if (i >= 0) sum += value * value;
            }
        }
        return sum;
    };

    const auto silent = energy (0);
    const auto normal = energy (80);
    const auto loud = energy (105);
    const auto raised = energy (127, 127, 127, 16383);
    // The contrabass clarinet's low mode still rings at 500 ms.
    // Check that it is decaying before applying the same silence limit.
    auto tail = energy (0, 0, 64, 8192, rate / 2);
    if (map == 48)
    {
        assert (tail < raised * .01);
        tail = energy (0, 0, 64, 8192, 0);
    }
    const auto lowered = energy (80, 127, 0, 0);
    if (!(silent == 0 && normal > 1e-8 && loud > normal && raised > 1e-8 && tail < raised * 1e-4 && lowered > 1e-8))
    {
        std::cerr << preset.label << " waveguide=" << waveguide << " energy "
                  << silent << ' ' << normal << ' ' << loud << ' ' << raised << ' ' << lowered << " tail " << tail << '\n';
        std::abort();
    }
}
}

int main()
{
    for (int map = 1; map <= Instruments::count; ++map)
    {
        for (int key = 0; key < 128; ++key)
        {
            const auto note = Technique::lookup (map, key);
            if (note.playable) checkFingering (map, note);
        }
        checkVibrato (map, 0, 127, 0);
        checkVibrato (map, 127, 0, 3);
        checkVibrato (map, 127, 127, 8);
        for (bool waveguide : { false, true }) checkVoice (map, waveguide);
    }
}
