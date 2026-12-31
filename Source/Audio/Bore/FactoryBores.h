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
            const auto cents = Instruments::concertCents[id];
            auto& tuned = concert[std::size_t (id)];
            if (cents != 0) tuned.resize (row.size());
            for (int key = map.lowest; key <= map.highest; ++key)
            {
                if (!Technique::lookup (id, key).playable) continue;
                auto sections = state.activeGeometry();
                const auto mount = PlayingBore::configure (sections, id, key, preset.source);
                const auto index = std::size_t (key - map.lowest);
                row[index].prepare (rate, sections, 0, mount);
                if (cents != 0)
                {
                    // Build from the resting body again. configure() already split the first tube.
                    auto body = state.activeGeometry();
                    const auto adjusted = PlayingBore::configure (body, id, key, preset.source, cents);
                    tuned[index].prepare (rate, body, 0, adjusted);
                }
            }
        }
    }

    static bool matchesPreset (const Profile& state) noexcept
    {
        const int id = state.instrument;
        if (id <= 0 || id > Instruments::count || state.revision || id != state.fingering
            || !Technique::lookup (id, state.midi).playable) return false;
        const auto& preset = Instruments::bank[id];
        if (state.loss > 0) return false;
        return state.type == preset.source && std::abs (state.inputMm - preset.inputMm) <= 0.001
            && std::abs (state.outputMm - preset.outputMm) <= 0.001;
    }

    Bore* find (const Profile& state) noexcept
    {
        if (!matchesPreset (state)) return nullptr;
        const int id = state.instrument;
        const auto key = std::size_t (state.midi - Technique::mapFor (id).lowest);
        const auto cents = Instruments::concertCents[id];
        if (cents != 0 && std::abs (state.mouthpieceCents - cents) < .001f)
            return &concert[std::size_t (id)][key];
        if (std::abs (state.mouthpieceCents) > 1e-9) return nullptr;
        return &bank[std::size_t (id)][key];
    }

private:
    std::array<std::vector<Bore>, Instruments::count + 1> bank, concert;
};
