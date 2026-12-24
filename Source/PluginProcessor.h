/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "audio-components/HornVoice.h"
#include "audio-components/Profile.h"
#include <thread>

//==============================================================================
/**
*/
class LDSP_Horn2AudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    LDSP_Horn2AudioProcessor();
    ~LDSP_Horn2AudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    using AudioProcessor::processBlock;
    void reset() override { voice.reset(); }
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static juce::StringArray instrumentNames()
    {
        juce::StringArray names;
        for (int id = 0; id <= Instruments::count; ++id)
            names.add (Instruments::name (id));
        return names;
    }

    juce::AudioProcessorValueTreeState parameters {
        *this, nullptr, "Horn2",
        { std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "excitation", 1 },
              "Excitation", juce::StringArray { "Lip", "Reed" }, 0),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "boreMethod", 1 },
              "Bore method", juce::StringArray { "Matrix", "Waveguide" }, 1),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "segmentCount", 1 },
              "Segments", HornVoice::minSegments, HornVoice::maxSegments, HornVoice::defaultSegments),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "geometrySeed", 1 },
              "Geometry seed", 0, HornVoice::maxSeed, 0),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "lengthSeed", 1 }, "Length seed", 0, 65535, 0),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "diameterSeed", 1 }, "Diameter seed", 0, 65535, 0),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "totalLength", 1 }, "Length (mm)", 30, 540, 180),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "attenuationDb", 1 }, "Attenuation",
              juce::NormalisableRange<float> (0, 48, 0.01f, 0.5f), 0.0f,
              juce::AudioParameterFloatAttributes().withLabel ("dB")),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "extendedCount", 1 }, "Extended segments", 0, 512, 0),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "locks", 1 }, "Randomization locks", 0, 127, 0),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "instrument", 1 },
              "Bore preset", instrumentNames(), 0) }
    };

    Profile profile() const;
    void setValue (const char* id, float value);
    void setCount (int count);
    bool randomize (bool resetGeometry);

private:
    HornVoice voice;
    Bore prepared;
    Profile pending;
    std::atomic<bool> ready { false }, editing { false };
    std::jthread builder;
    const std::atomic<float>* lengthSeed = parameters.getRawParameterValue ("lengthSeed");
    const std::atomic<float>* diameterSeed = parameters.getRawParameterValue ("diameterSeed");
    const std::atomic<float>* totalLength = parameters.getRawParameterValue ("totalLength");
    const std::atomic<float>* attenuation = parameters.getRawParameterValue ("attenuationDb");
    const std::atomic<float>* extended = parameters.getRawParameterValue ("extendedCount");
    const std::atomic<float>* excitation = parameters.getRawParameterValue ("excitation");
    const std::atomic<float>* geometrySeed = parameters.getRawParameterValue ("geometrySeed");
    const std::atomic<float>* segmentCount = parameters.getRawParameterValue ("segmentCount");
    const std::atomic<float>* method = parameters.getRawParameterValue ("boreMethod");
    const std::atomic<float>* instrument = parameters.getRawParameterValue ("instrument");

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LDSP_Horn2AudioProcessor)
};
