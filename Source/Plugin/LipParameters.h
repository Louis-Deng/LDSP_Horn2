#pragma once

#include "../Audio/Instruments/Brass.h"
#include <JuceHeader.h>

namespace LipParameters
{
struct Control
{
    const char* id;
    const char* label;
    float min, max, step;
};

inline constexpr Control controls[] {
    { "lipCoupling2", "Lip coupling 2", .1f, 1.7f, .001f },
    { "lipCoupling3", "Lip coupling 3", .1f, 1.7f, .001f },
    { "lipCoupling4", "Lip coupling 4", .1f, 1.7f, .001f },
    { "lipCoupling5", "Lip coupling 5", .1f, 1.7f, .001f },
    { "lipCoupling6", "Lip coupling 6", .1f, 1.7f, .001f },
    { "lipCoupling7", "Lip coupling 7", .1f, 1.7f, .001f },
    { "lipCoupling8", "Lip coupling 8", .1f, 1.7f, .001f },
    { "lipGap", "Rest gap", .001f, .080f, .001f },
    { "lipTravel", "Lip travel", 0.f, .004f, .0001f },
    { "lipLimit", "Opening limit", .08f, .54f, .001f },
    { "lipLoad", "Inlet load", .001f, .08f, .001f }
};

inline constexpr auto count = std::size (controls);
using Values = std::array<double, count>;

inline Values defaults (int map)
{
    const auto s = Brass::defaults (map);
    Values result {};
    std::copy (s.response.begin(), s.response.end(), result.begin());
    result[7] = s.gap;
    result[8] = s.travel;
    result[9] = s.limit;
    result[10] = s.load;
    return result;
}

inline auto appendTo (juce::AudioProcessorValueTreeState::ParameterLayout layout)
{
    const auto initial = defaults (0);
    for (std::size_t i = 0; i < count; ++i)
    {
        const auto& c = controls[i];
        layout.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { c.id, 5 }, c.label,
            juce::NormalisableRange<float> (c.min, c.max, c.step), float (initial[i])));
    }
    return layout;
}

class Reader
{
public:
    explicit Reader (juce::AudioProcessorValueTreeState& state)
    {
        for (std::size_t i = 0; i < count; ++i)
            values[i] = state.getRawParameterValue (controls[i].id);
    }

    Brass::Settings read() const noexcept
    {
        // Remove float rounding from decimal knob settings so that the
        // original double-precision factory coefficients are reproduced.
        const auto get = [this] (std::size_t i) { return std::round (values[i]->load() * 10000.) / 10000.; };
        Brass::Settings result;
        for (std::size_t i = 0; i < Brass::bands; ++i) result.response[i] = get (i);
        result.gap = get (7);
        result.travel = get (8);
        result.limit = get (9);
        result.load = get (10);
        return result;
    }

private:
    std::array<const std::atomic<float>*, count> values {};
};
}
