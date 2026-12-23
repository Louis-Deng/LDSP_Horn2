/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../source/audio-components/HornVoice.h"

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

    juce::AudioProcessorValueTreeState parameters {
        *this, nullptr, "Horn2",
        { std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "excitation", 1 },
              "Excitation", juce::StringArray { "Lip", "Reed" }, 0),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "boreMethod", 1 },
              "Bore method", juce::StringArray { "Matrix", "Waveguide" }, 1),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "segmentCount", 1 },
              "Segments", HornVoice::minSegments, HornVoice::maxSegments, HornVoice::defaultSegments),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "geometrySeed", 1 },
              "Geometry seed", 0, HornVoice::maxSeed, 0) }
    };

private:
    HornVoice voice;
    const std::atomic<float>* excitation = parameters.getRawParameterValue ("excitation");
    const std::atomic<float>* geometrySeed = parameters.getRawParameterValue ("geometrySeed");
    const std::atomic<float>* segmentCount = parameters.getRawParameterValue ("segmentCount");
    const std::atomic<float>* method = parameters.getRawParameterValue ("boreMethod");

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LDSP_Horn2AudioProcessor)
};
