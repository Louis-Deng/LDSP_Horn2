// Direct voice regression. Changing only a pitch label must leave every
// sample unchanged, including during onset, repeated strikes and release.
#include "../Source/Audio/Bore/PlayingBore.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include "../Source/Audio/Bore/Profile.h"
#include <cassert>
#include <cstdio>

int main()
{
    for (int id = 16; id <= Instruments::count; ++id)
    for (const auto cents : { 0.0f, Instruments::concertCents[id] })
    {
        const auto source = Instruments::bank[id].source;
        const bool reed = source == Instruments::Source::reed;
        const auto key = Technique::example (id);
        auto note = Technique::lookup (id, key);
        assert (note.playable);
        auto relabelled = note;
        relabelled.concertMidi = 127;
        Profile state;
        state.instrument = state.fingering = id;
        state.setPlayingOffsets (Instruments::bank[id].inputMm, Instruments::bank[id].outputMm);
        auto tube = state.activeGeometry();
        const auto mount = PlayingBore::configure (tube, id, key, source, cents);
        Bore bores[2];
        HornVoice voices[2];
        for (int ch = 0; ch < 2; ++ch)
        {
            bores[ch].prepare (48000, tube, 0, mount);
            voices[ch].prepare (48000);
            voices[ch].setMouthpieceCents (cents);
            voices[ch].reset();
            voices[ch].selectFactory (bores[ch]);
            voices[ch].setPickups (false, Instruments::pickupFraction (source, 36),
                                   Instruments::pickupFraction (source, 64));
        }
        for (int cc : { 48, 80, 104 })
        {
            for (int ch = 0; ch < 2; ++ch)
            {
                voices[ch].noteOn (key, .8f, id, ch ? relabelled : note);
                voices[ch].setSustainControls (cc, 0, 64, 8192);
            }
            double energy = 0;
            for (int n = 0; n < 38400; ++n)
            {
                if (n == 30720)
                    for (auto& voice : voices) voice.noteOff (key);
                const auto a = voices[0].processStereo (reed, true, source == Instruments::Source::jet);
                const auto b = voices[1].processStereo (reed, true, source == Instruments::Source::jet);
                assert (a == b);
                for (auto sample : a) energy += sample * sample;
            }
            assert (std::isfinite (energy) && energy > 1e-10);
            assert (bores[0].healthy() && bores[1].healthy());
        }
        std::printf ("%d at %.1f cents passed\n", id, cents);
    }
}
