// Offline matched-source reflectance. Same ordering as TimbreRender.cpp 80.
// Emit 12000 float32 return samples per fingering and a CSV index on stderr.
#include "Source/Audio/Bore/PlayingBore.h"
#include "Source/Audio/Bore/Profile.h"
#include <cstdio>

int main()
{
    std::fprintf (stderr, "id,key,jet\n");
    for (int id = 1; id <= Instruments::count; ++id)
    {
        const auto& preset = Instruments::bank[id];
        Profile profile;
        profile.instrument = profile.fingering = id;
        profile.setPlayingOffsets (preset.inputMm, preset.outputMm);
        for (int key = 0; key < 128; ++key)
        {
            if (!Technique::lookup (id, key).playable) continue;
            auto sections = profile.activeGeometry();
            auto mount = PlayingBore::configure (sections, id, key, preset.source);
            mount.reflection = 0; // Unit outgoing impulse. No return from the player.
            Bore bore;
            bore.prepare (48000, sections, 0, mount);
            std::fprintf (stderr, "%d,%d,%d\n", id, key, int (mount.embouchure));
            for (int n = 0; n < 12000; ++n)
            {
                const float impulse = n == 0 ? 1.f : 0.f;
                const float reflected = bore.process (impulse, true) - impulse;
                if (!bore.healthy() || std::fwrite (&reflected, sizeof (float), 1, stdout) != 1)
                    return 1;
            }
        }
    }
}
