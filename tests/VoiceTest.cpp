// c++ -std=c++20 -O2 tests/VoiceTest.cpp -o /tmp/test-voice && /tmp/test-voice
#include "../Source/audio-components/HornVoice.h"
#include <cassert>


int main()
{
    HornVoice voice;
    for (int rate : { 44100, 88200, 48000, 96000 })
    {
        // Reprepare while a previous note is active. Only a new note may sound.
        voice.prepare (rate);
        for (int i = 0; i < 256; ++i) assert (voice.process (false, false) == 0.0f);

        // With a fixed geometry and pressure, MIDI key number cannot
        // impose a pitch, even in the Unrestricted map.
        HornVoice other;
        other.prepare (rate);
        voice.reset(); // Align both deterministic breath-noise histories.
        voice.noteOn (45, 0.8f);
        other.noteOn (93, 0.8f);
        for (int i = 0; i < rate / 5; ++i)
            assert (voice.process (false, true) == other.process (false, true));

        for (int source : { 0, 1, 2 })
        for (bool waveguide : { false, true })
        for (float strength : { 0.2f, 0.8f, 1.0f })
        {
            voice.reset();
            const auto sample = [&]
            {
                const float out = voice.process (source == 1, waveguide, source == 2);
                assert (std::isfinite (out) && std::abs (out) <= 1.0f);
                return static_cast<double> (out);
            };
            assert (sample() == 0.0);
            constexpr int note = 69;
            voice.noteOn (note, strength);
            voice.noteOff (note - 1); // A stale note-off must leave the new note playing.
            for (int i = 0; i < rate / 4; ++i) sample();

            double energy = 0;
            for (int i = 0; i < rate / 5; ++i)
            {
                const double out = sample();
                energy += out * out;
            }
            assert (energy > 1.0e-8);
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
