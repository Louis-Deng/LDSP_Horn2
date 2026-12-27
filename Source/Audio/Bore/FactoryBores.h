#pragma once
#include "PlayingBore.h"
#include "Profile.h"

// Each prepared fingering has its own mutable delay lines. Only the
// monophonic voice uses them, and only after prepareToPlay has returned.
class FactoryBores
{
public:
    void prepare (double rate)
    {
        for (int id = 1; id <= Instruments::count; ++id)
        {
            const auto& preset = Instruments::bank[id];
            Profile state;
            state.instrument = state.fingering = id;
            state.setPlayingOffsets (preset.inputMm, preset.outputMm);
            const auto map = Technique::mapFor (id);
            auto& row = bank[std::size_t (id)];
            row.resize (std::size_t (map.highest - map.lowest + 1));
            for (int key = map.lowest; key <= map.highest; ++key)
            {
                if (!Technique::lookup (id, key).playable) continue;
                auto sections = state.activeGeometry();
                const auto mount = PlayingBore::configure (sections, id, key, preset.source);
                row[std::size_t (key - map.lowest)].prepare (rate, sections, 0, mount);
            }
        }
    }

    static bool matchesPreset (const Profile& state) noexcept
    {
        const int id = state.instrument;
        if (!id || state.revision || state.loss > 0 || id != state.fingering
            || !Technique::lookup (id, state.midi).playable) return false;
        const auto& preset = Instruments::bank[id];
        return state.type == preset.source && std::abs (state.inputMm - preset.inputMm) <= 0.001
            && std::abs (state.outputMm - preset.outputMm) <= 0.001;
    }

    Bore* find (const Profile& state) noexcept
    {
        if (std::abs (state.mouthpieceCents) > 1e-9 || !matchesPreset (state)) return nullptr;
        const int id = state.instrument;
        return &bank[std::size_t (id)][std::size_t (state.midi - Technique::mapFor (id).lowest)];
    }

private:
    std::array<std::vector<Bore>, Instruments::count + 1> bank;
};
