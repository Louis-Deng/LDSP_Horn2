// Offline dry comparison. Compile with -I pointing to the checkout under test.
// stdout is interleaved stereo float32, stderr is the corresponding CSV index.
#include "Source/Audio/Bore/FactoryBores.h"
#include "Source/Audio/Voice/HornVoice.h"
#include <cstdio>
#include <cstdlib>
#include <string_view>

int main (int argc, char** argv)
{
    const bool sweep = argc > 1;
    // Optional full-length intonation sweep: TimbreRender 80 concert (or zero).
    const bool audit = argc == 3;
    const bool concert = audit && std::string_view (argv[2]) == "concert";
    if (audit && !concert && std::string_view (argv[2]) != "zero") return 2;
    constexpr int rate = 48000;
    FactoryBores bank;
    bank.prepare (rate);
    HornVoice voice;
    voice.prepare (rate);
    std::fprintf (stderr, "id,key,cc\n");
    for (int id = 1; id <= Instruments::count; ++id)
    {
        const auto& preset = Instruments::bank[id];
        Profile profile;
        profile.instrument = profile.fingering = id;
        profile.type = preset.source;
        if (concert) profile.mouthpieceCents = Instruments::concertCents[id];
        profile.setPlayingOffsets (preset.inputMm, preset.outputMm);
        const auto render = [&] (int key, int cc)
        {
            profile.midi = key;
            auto* bore = bank.find (profile);
            if (!bore) std::abort();
            voice.setMouthpieceCents (profile.mouthpieceCents);
            voice.setPickups (false, Instruments::pickupFraction (preset.source, audit ? 36 : 0),
                              Instruments::pickupFraction (preset.source, audit ? 64 : 100));
            voice.reset();
            voice.selectFactory (*bore);
            voice.noteOn (key, 0.8f, id, Technique::lookup (id, key));
            voice.setSustainControls (cc, 0, 64, 8192);
            std::fprintf (stderr, "%d,%d,%d\n", id, key, cc);
            const int frames = sweep && !audit ? 14400 : 38400;
            for (int i = 0; i < frames; ++i)
            {
                if ((audit && i == 30720) || (!sweep && i == 28800)) voice.noteOff (key);
                const auto out = voice.processStereo (preset.source == Instruments::Source::reed,
                                                       true, preset.source == Instruments::Source::jet);
                if (!std::isfinite (out[0]) || !std::isfinite (out[1])) std::abort();
                if (std::fwrite (out.data(), sizeof (float), 2, stdout) != 2) std::abort();
            }
            if (!bore->healthy()) std::abort();
        };
        const auto map = Technique::mapFor (id);
        if (sweep)
        {
            for (int key = map.lowest; key <= map.highest; ++key)
                if (Technique::lookup (id, key).playable) render (key, std::atoi (argv[1]));
        }
        else
        {
            render (map.lowest, 48);
            render (map.lowest + 4, 80);
            render (std::clamp (60, map.lowest, map.highest), 80);
            render (map.lowest + 12, 104);
        }
    }
}
