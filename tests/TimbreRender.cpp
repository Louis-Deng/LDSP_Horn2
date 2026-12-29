// Offline dry comparison. Compile with -I pointing to the checkout under test.
// stdout is interleaved stereo float32, stderr is the corresponding CSV index.
#include "Source/Audio/Bore/FactoryBores.h"
#include "Source/Audio/Voice/HornVoice.h"
#include <cstdio>
#include <cstdlib>

int main (int argc, char** argv)
{
    const bool sweep = argc > 1;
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
        profile.setPlayingOffsets (preset.inputMm, preset.outputMm);
        const auto render = [&] (int key, int cc)
        {
            profile.midi = key;
            auto* bore = bank.find (profile);
            if (!bore) std::abort();
            voice.reset();
            voice.selectFactory (*bore);
            voice.setPickups (false, Instruments::pickupFraction (preset.source, 0), 1);
            voice.noteOn (key, 0.8f, id, Technique::lookup (id, key));
            voice.setSustainControls (cc, 0, 64, 8192);
            std::fprintf (stderr, "%d,%d,%d\n", id, key, cc);
            const int frames = sweep ? 14400 : 38400;
            for (int i = 0; i < frames; ++i)
            {
                if (!sweep && i == 28800) voice.noteOff (key);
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
