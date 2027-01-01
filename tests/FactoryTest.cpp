#include "../Source/Audio/Bore/FactoryBores.h"
#include "../Source/Audio/Voice/HeldKeys.h"
#include "../Source/Audio/Voice/HornVoice.h"
#include <cassert>

// Check the acoustic output after propagation through each factory bore.
// Use the same fingering and expression for all three strikes.
static void checkAttack (FactoryBores& bank, Profile state)
{
    const int id = state.fingering;
    const auto map = Technique::mapFor (id);
    state.midi = (map.lowest + map.highest) / 2;
    while (state.midi < map.highest && !bank.find (state)) ++state.midi;
    auto* bore = bank.find (state);
    assert (bore);
    HornVoice voice;
    voice.prepare (48000);
    voice.setPickups (false, Instruments::pickupFraction (state.type, 0), 1);
    // Keep the original bank's 250 ms limit. At velocity 16 the F tuba
    // can take over 640 ms to cross the same acoustic threshold.
    // The bass Wagner tuba takes 304 ms at velocity 16.
    int previous = id == 58 ? 24000 : (id == 26 || id == 27 || id == 28 || id == 29) ? 48000 : 12000;
    for (int velocity : { 16, 72, 127 })
    {
        voice.reset();
        voice.selectFactory (*bore);
        voice.noteOn (state.midi, float (velocity) / 127, id, Technique::lookup (id, state.midi));
        voice.setSustainControls (80, 0, 64, 8192);
        int onset = 0;
        for (; onset < previous; ++onset)
        {
            const auto out = voice.processStereo (state.type == Instruments::Source::reed,
                                                  true, state.type == Instruments::Source::jet);
            if (std::abs ((out[0] + out[1]) * .5f) > .001f) break;
        }
        assert (onset < previous);
        previous = onset;
    }
}

int main()
{
    HeldKeys keys;
    // Keyboard display includes overlapping notes across both mask words.
    for (int n : { 0, 63, 64, 127 }) keys.press (n, 1);
    const auto edges = (std::uint64_t { 1 } << 63) | 1;
    assert (keys.down()[0] == edges && keys.down()[1] == edges);
    keys.clear();
    keys.press (56, 0.5f);
    keys.press (87, 0.75f);
    keys.press (88, 1);
    assert (keys.current (5).midi == 87);
    assert (keys.current (6).midi == 88);
    keys.release (87);
    assert (keys.current (5).midi == 56 && keys.current (5).velocity == 0.5f);
    keys.release (88);
    keys.press (56, 1);
    keys.release (56);
    assert (keys.current (5).midi == -1);

    keys.press (65, 0.5f, 1);
    keys.press (65, 1, 2);
    keys.release (65, 3);
    assert (keys.current (5).channel == 2);
    keys.releaseChannel (2);
    assert (keys.current (5).channel == 1);
    assert (keys.down()[1] == 2); // Still held on channel 1.
    keys.clear();
    assert (keys.current (5).midi == -1);

    assert (keys.down() == HeldKeys::Mask {});
    FactoryBores bank;
    HornVoice voice;
    for (int rate : { 44100, 48000, 96000 })
    {
        voice.prepare (rate);
        bank.prepare (rate);
        int count = 0;
        for (int id = 1; id <= Instruments::count; ++id)
        {
            Profile state;
            const auto& preset = Instruments::bank[id];
            state.instrument = state.fingering = id;
            state.type = preset.source;
            state.setPlayingOffsets (preset.inputMm, preset.outputMm);
            if (rate == 48000) checkAttack (bank, state);
            for (int midi = 0; midi < 128; ++midi)
            {
                state.midi = midi;
                const auto note = Technique::lookup (id, midi);
                auto* bore = bank.find (state);
                assert (bool (bore) == note.playable);
                if (!bore) continue;
                ++count;
                if (const auto cents = Instruments::concertCents[id]; cents != 0)
                {
                    auto tuned = state;
                    tuned.mouthpieceCents = cents;
                    auto* concert = bank.find (tuned);
                    assert (concert && concert != bore && concert->healthy());
                    tuned.mouthpieceCents += .1f;
                    assert (!bank.find (tuned));
                }
                assert (bore->healthy());
                auto edited = state;
                edited.mouthpieceCents = -50;
                assert (!bank.find (edited) && FactoryBores::matchesPreset (edited));
                edited = state;
                edited.revision = 1;
                assert (!bank.find (edited));
                edited = state;
                edited.inputMm += 1;
                assert (!bank.find (edited));
                edited = state;
                edited.loss = 1;
                assert (!bank.find (edited));

                // Alternate quick changes inside a fade and longer holds.
                voice.noteOn (midi, 0.8f, id, note);
                voice.selectFactory (*bore);
                for (int i = 0; i < (midi % 3 ? rate / 500 : rate / 50); ++i)
                {
                    auto sample = voice.processStereo (state.type == Instruments::Source::reed,
                                                       true, state.type == Instruments::Source::jet);
                    for (float v : sample) assert (std::isfinite (v));
                }
                assert (bore->healthy());
            }
        }
        assert (count == 1914);
    }
}
