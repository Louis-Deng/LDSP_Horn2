#include "../Source/Audio/Voice/HornVoice.h"
#include "../Source/Audio/Bore/Profile.h"
#include "../Source/Audio/Bore/PlayingBore.h"
#include <cassert>

static auto render (int id, int fingering, int label, bool waveguide, int expression = 80)
{
    const auto& preset = Instruments::bank[id];
    Profile profile;
    profile.instrument = profile.fingering = id;
    profile.setPlayingOffsets (preset.inputMm, preset.outputMm);
    auto sections = profile.activeGeometry();
    const auto mount = PlayingBore::configure (sections, id, fingering, preset.source);
    Bore bore;
    bore.prepare (48000, sections, 0, mount);
    HornVoice voice;
    voice.prepare (48000);
    const bool installed = voice.install (bore, true);
    assert (installed);
    voice.setPickups (false, Instruments::pickupFraction (preset.source, 0), 1);
    auto note = Technique::lookup (id, fingering);
    note.concertMidi = label;
    voice.noteOn (label, 0.8f, id, note);
    voice.setSustainControls (expression, 0, 64, 8192);
    std::vector<float> audio (24000);
    for (auto& x : audio)
    {
        x = voice.process (preset.source == Instruments::Source::reed, waveguide,
                           preset.source == Instruments::Source::jet);
        assert (std::isfinite (x));
    }
    return audio;
}

static int cycles (const std::vector<float>& audio)
{
    int count = 0;
    for (auto i = audio.size() / 2; i < audio.size(); ++i)
        if (audio[i-1] < 0 && audio[i] >= 0) ++count;
    return count;
}

int main()
{
    for (bool waveguide : { false, true })
    {
        for (int id = 1; id <= Instruments::count; ++id)
        {
            const int low = Technique::mapFor (id).lowest;
            const auto a = Technique::lookup (id, low);
            const auto b = Technique::lookup (id, low + 4);
            assert (a.harmonic == b.harmonic && a.air == b.air && a.tension == b.tension);
            const auto audio = render (id, low, low, waveguide);
            assert (audio == render (id, low, low + 4, waveguide));
            assert (cycles (audio) > 0);

            // Exercise every register without feeding the display label
            // into the geometry builder, source, or microphone model.
            int last = 0;
            auto band = a.reedRegister;
            for (int key = low; key <= Technique::mapFor (id).highest; ++key)
            {
                const auto note = Technique::lookup (id, key);
                if (!note.playable || (note.harmonic == last && note.reedRegister == band)) continue;
                last = note.harmonic;
                band = note.reedRegister;
                const int cc = waveguide ? 104 : 48;
                const auto original = render (id, key, key, waveguide, cc);
                assert (original == render (id, key, key + 7, waveguide, cc));
            }
        }
        // Same label and register, shorter column from opening a vent.
        const int closed = cycles (render (4, 50, 50, waveguide));
        const int open = cycles (render (4, 54, 50, waveguide));
        assert (open > closed * 1.1 && open < closed * 1.4);
    }
}
