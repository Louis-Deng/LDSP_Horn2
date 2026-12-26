#include <Spatializer.h>
#include "../Source/Plugin/PluginProcessor.h"
#include <iostream>
#include <stdexcept>

static void check (bool ok, const char* reason)
{
    if (! ok) throw std::runtime_error (reason);
}

static double impulse (int channels, int room, int rate)
{
    Spatializer effect;
    effect.prepare (rate, 128, channels);
    juce::AudioBuffer<float> buffer (channels, 257); // host exceeds the nominal block
    buffer.clear();
    buffer.setSample (0, 0, 1);
    effect.process (buffer, room, 0);
    check (buffer.getSample (0, 0) == 1 && buffer.getMagnitude (1, 256) == 0, "dry signal changed");
    effect.reset();
    double energy = 0, late = 0;
    for (int offset = 0; offset < rate; offset += 257)
    {
        effect.process (buffer, room, 50);
        for (int ch = 0; ch < channels; ++ch)
            for (int i = 0; i < 257; ++i)
            {
                const float v = buffer.getSample (ch, i);
                check (std::isfinite (v), "non-finite return");
                if (offset + i > 0) energy += v * v;
                if (offset + i > rate / 2) late += v * v;
            }
        buffer.clear();
    }
    std::cout << rate << " Hz room " << room << " energy " << energy << " late " << late << std::endl;
    check (energy > 0.005 && energy < 1.0 && late > 0, "missing room or late tail");
    for (int b = 0; b < 20; ++b)
    {
        buffer.clear();
        effect.process (buffer, (room + 1) % 3, b < 12 ? 50 : 0);
    }
    buffer.clear();
    effect.process (buffer, room, 0);
    check (buffer.getMagnitude (0, 257) == 0, "bypass leaked");
    return energy;
}

int main()
{
    juce::ScopedJuceInitialiser_GUI init;
    const auto a = impulse (2, 0, 48000);
    const auto b = impulse (2, 1, 48000);
    const auto c = impulse (2, 2, 48000);
    check (a != b && b != c && a != c, "duplicate room responses");
    impulse (1, 1, 44100);
    auto synth = std::make_unique<LDSP_Horn2AudioProcessor>();
    auto& state = synth->parameters;
    auto* mix = state.getParameter ("roomMix");
    auto* room = state.getParameter ("roomModel");
    check (mix->getValue() == 0 && mix->convertFrom0to1 (1) == 50, "mix range");
    synth->selectInstrument (1);
    mix->setValueNotifyingHost (0.5f);
    room->setValueNotifyingHost (1);
    check (synth->displayInstrument() == 1, "room edit detached instrument");
    juce::MemoryBlock saved;
    synth->getStateInformation (saved);
    mix->setValueNotifyingHost (0);
    room->setValueNotifyingHost (0);
    synth->setStateInformation (saved.getData(), int (saved.getSize()));
    check (mix->getValue() == 0.5f && room->getValue() == 1, "state recall");
    check (synth->getTailLengthSeconds() >= 7.08, "tail too short");
    auto legacy = state.copyState();
    for (auto* id : { "roomMix", "roomModel" })
        legacy.removeChild (legacy.getChildWithProperty ("id", id), nullptr);
    juce::MemoryBlock old;
    juce::AudioProcessor::copyXmlToBinary (*legacy.createXml(), old);
    synth->setStateInformation (old.getData(), int (old.getSize()));
    check (mix->getValue() == 0 && room->getValue() == 0, "legacy session inherited room");
}
