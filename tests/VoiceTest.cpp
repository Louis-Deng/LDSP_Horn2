// c++ -std=c++20 -O2 tests/VoiceTest.cpp -o /tmp/test-voice && /tmp/test-voice
#include "../source/audio-components/HornVoice.h"
#include <cassert>
#include <complex>

int main()
{
    HornVoice voice;
    for (int rate : { 44100, 88200, 48000, 96000 })
    {
        // Reprepare while a previous note is active. Only a new note may sound.
        voice.prepare (rate);
        for (int i = 0; i < 256; ++i) assert (voice.process (false, false) == 0.0f);

        // Before any bore return, check the first lip sample analytically.
        // This isolates 5 ms breath smoothing, phase step and the 20 Hz DC pole.
        voice.noteOn (69, 1.0f);
        const double p = 1.0 - std::exp (-200.0 / rate);
        const double gap = 0.35 * (0.24 + 0.32 * std::sin (880 * std::numbers::pi / rate) + 0.16 * p);
        const double flow = 0.5 * gap * (std::sqrt (gap * gap + 4 * p) - gap);
        const double expected = 0.35 * std::tanh (flow * std::exp (-40 * std::numbers::pi / rate));
        assert (std::abs (voice.process (false, false) - expected) < 1e-8);

        for (bool reed : { false, true })
        for (bool waveguide : { false, true })
        for (int note : { 57, 69, 81 })
        {
            voice.reset();
            const auto sample = [&]
            {
                const float out = voice.process (reed, waveguide);
                assert (std::isfinite (out) && std::abs (out) <= 1.0f);
                return static_cast<double> (out);
            };
            assert (sample() == 0.0);
            voice.noteOn (note, 0.8f);
            voice.noteOff (note - 1); // A stale note-off must leave the new note playing.
            for (int i = 0; i < rate / 4; ++i) sample();

            // Each A spans an integer number of periods in 200 ms.
            // Compare its spectral line against the two adjacent 5 Hz bins.
            const double hz = note == 57 ? 220.0 : note == 69 ? 440.0 : 880.0;
            std::array<std::complex<double>, 3> bins {};
            // A high reed note can lock onto the bore resonance near half
            // its pitch. Check the whole half-frequency band, not just 880 Hz.
            std::array<std::complex<double>, 11> lowerBand {};
            const int length = rate / 5;
            for (int i = 0; i < length; ++i)
            {
                const double out = sample();
                if (reed && note == 81)
                    for (std::size_t j = 0; j < lowerBand.size(); ++j)
                    {
                        const double frequency = 425.0 + 5.0 * static_cast<double> (j);
                        lowerBand[j] += out * std::polar (1.0, 2.0 * std::numbers::pi * frequency * i / rate);
                    }
                for (int j = 0; j < 3; ++j)
                {
                    const double phase = 2.0 * std::numbers::pi * (hz + 5 * (j - 1)) * i / rate;
                    bins[j] += out * std::polar (1.0, -phase);
                }
            }
            assert (std::abs (bins[1]) / length > 1.0e-5);
            assert (std::abs (bins[1]) > 5 * std::max (std::abs (bins[0]), std::abs (bins[2])));

            for (const auto& bin : lowerBand)
                assert (std::abs (bins[1]) > std::abs (bin));
            voice.noteOff (note);
            for (int i = 0; i < rate; ++i)
            {
                const double out = sample();
                if (i > rate * 9 / 10) assert (std::abs (out) < 1.0e-5);
            }
        }
        voice.noteOn (69, 1.0f);
        for (int i = 0; i < 500; ++i) voice.process (true, true);
    }

    // Fast automation changes must coalesce without interrupting the note.
    HornVoice matrix, waveguide;
    matrix.prepare (48000);
    waveguide.prepare (48000);
    matrix.noteOn (60, 0.8f);
    waveguide.noteOn (60, 0.8f);
    for (int count = HornVoice::minSegments; count <= HornVoice::maxSegments; ++count)
    {
        matrix.selectGeometry (count, count * 17);
        waveguide.selectGeometry (count, count * 17);
        double energy = 0.0;
        for (int i = 0; i < (count < 64 ? 96 : 512); ++i)
        {
            const float a = matrix.process (count > 64, false);
            const float b = waveguide.process (count > 64, true);
            assert (std::isfinite (a) && std::abs (a - b) < 1.0e-5f);
            energy += a * a;
        }
        assert (energy > 1.0e-8);
    }
}
