/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "LipParameters.h"
#include "../Audio/Voice/HornVoice.h"
#include "../Audio/Bore/Profile.h"
#include <array>
#include "../Audio/Bore/FactoryBores.h"
#include "../Audio/Voice/HeldKeys.h"
#include <thread>
#include <mutex>

//==============================================================================
/**
*/
class Spatializer;
class LDSP_Horn2AudioProcessor  : public juce::AudioProcessor, private juce::AudioProcessorValueTreeState::Listener, private juce::AsyncUpdater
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
    void reset() override;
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

    static juce::StringArray typeNames()
    {
        return { "Open / open", "Cork + jet / open", "Reed valve / open", "Lip valve / open", "Open / stopped" };
    }

    static juce::StringArray fingeringNames()
    {
        auto names = instrumentNames();
        names.set (0, "Unrestricted");
        return names;
    }

    juce::AudioProcessorValueTreeState parameters {
        *this, nullptr, "Horn2", LipParameters::appendTo (
        { std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "excitation", 1 },
              "Excitation", juce::StringArray { "Lip", "Reed", "Air Jet" }, 0),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "boreMethod", 1 },
              "Bore method", juce::StringArray { "Matrix", "Waveguide" }, 1),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "segmentCount", 1 },
              "Segments", HornVoice::minSegments, HornVoice::maxSegments, HornVoice::defaultSegments),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "geometrySeed", 1 },
              "Geometry seed", 0, HornVoice::maxSeed, 0),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "lengthSeed", 1 }, "Length seed", 0, 65535, 0),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "diameterSeed", 1 }, "Diameter seed", 0, 65535, 0),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "totalLength", 1 }, "Length (mm)", 30, 540, 180),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "attenuationDb", 1 }, "Specific damping",
              juce::NormalisableRange<float> (0, 48, 0.01f, 0.5f), 0.0f,
              juce::AudioParameterFloatAttributes().withLabel ("dB")),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "extendedCount", 1 }, "Extended segments", 0, 512, 0),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "locks", 1 }, "Randomization locks", 0, 127, 0),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "instrument", 1 },
              "Bore preset", instrumentNames(), 0),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "inputMm", 1 }, "Pressure in from left (mm)",
              juce::NormalisableRange<float> (0, 6000, 0.01f), 0),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "outputMm", 1 }, "Pressure out from right (mm)",
              juce::NormalisableRange<float> (0, 6000, 0.01f), 0),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "fingering", 1 },
              "Fingering", fingeringNames(), 0),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "pickup", 1 },
              "Pickup", juce::StringArray { "Stereo mic", "Mono mic" }, 0),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "micLeft", 1 }, "Left mic (%)",
              juce::NormalisableRange<float> (0, 100, 0.1f), 0),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "micRight", 1 }, "Right mic (%)",
              juce::NormalisableRange<float> (0, 100, 0.1f), 100),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "bodyType", 1 },
              "Instrument type", typeNames(), 0),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "roomModel", 1 },
              "Spatializer room", juce::StringArray { "Office", "Lecture", "Aula Carolina" }, 0),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "roomMix", 1 }, "Room wet (%)",
              juce::NormalisableRange<float> (0, 50, 0.1f), 0),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "expressionCC", 2 },
              "Expression CC", 0, 119, 11),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "depthCC", 2 },
              "Vibrato depth CC", 0, 119, 1),
          std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "rateCC", 2 },
              "Vibrato rate CC", 0, 119, 14),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "mouthpieceCents", 3 },
              "Mouthpiece detune", juce::NormalisableRange<float> (-50, 50, 0.1f), 0.0f,
              juce::AudioParameterFloatAttributes().withLabel ("cents")),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "masterDb", 4 },
              "Master volume", juce::NormalisableRange<float> (-60, 6, 0.1f), 0.0f,
              juce::AudioParameterFloatAttributes().withLabel ("dB")),
          std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "masterMute", 4 },
              "Master mute", false) })
    };

    Instruments::Source bodyType() const { return static_cast<Instruments::Source> (int (typeParameter->load())); }
    int fingeringIndex() const { return int (mapParameter->load()); }
    int displayInstrument() const { return int (instrument->load()); }
    int excitationIndex() const { return int (excitation->load()); }
    void selectInstrument (int id) { setValue ("instrument", float (id)); }
    double editSegment (int index, bool diameter, double mm);
    std::vector<Bore::Segment> fullGeometry (const Profile&) const;
    int currentNote() const { return held.load(); }
    HeldKeys::Mask heldNotes() const { return { down[0].load(), down[1].load() }; }
    unsigned editRevision() const { return revision.load(); }
    Profile profile() const;
    void setValue (const char* id, float value);
    void resetLipSettings (int map);
    void setCount (int count);
    bool randomize (bool resetGeometry);

private:
    void parameterChanged (const juce::String&, float) override;
    LipParameters::Reader lips { parameters };
    void applyInstrument (int);
    void handleAsyncUpdate() override;
    std::atomic<int> geometryBase { 0 };
    std::atomic<bool> loading { false };
    const std::atomic<float>* input = parameters.getRawParameterValue ("inputMm");
    const std::atomic<float>* output = parameters.getRawParameterValue ("outputMm");
    const std::atomic<float>* typeParameter = parameters.getRawParameterValue ("bodyType");
    void preparePlayingBore (const Profile&, double);
    mutable std::mutex segmentLock;
    std::vector<Bore::Segment> edited;
    unsigned nextRevision = 0;
    std::atomic<unsigned> revision { 0 };
    std::atomic<int> editedCount { 0 }, held { -1 };
    std::atomic<double> editedLength { 0 };
    int lastMap = 0;
    struct SustainControls
    {
        int expression = Sustain::defaultExpression, depth = 0, rate = 64, wheel = 8192;
    };
    std::array<SustainControls, 16> sustainChannels {};
    const std::atomic<float>* mouthpiece = parameters.getRawParameterValue ("mouthpieceCents");
    const std::atomic<float>* masterDb = parameters.getRawParameterValue ("masterDb");
    const std::atomic<float>* masterMute = parameters.getRawParameterValue ("masterMute");
    juce::SmoothedValue<float> masterGain;
    float targetGain() const noexcept
    {
        return masterMute->load() >= 0.5f ? 0.0f : juce::Decibels::decibelsToGain (masterDb->load());
    }
    const std::atomic<float>* expressionCC = parameters.getRawParameterValue ("expressionCC");
    const std::atomic<float>* depthCC = parameters.getRawParameterValue ("depthCC");
    const std::atomic<float>* rateCC = parameters.getRawParameterValue ("rateCC");
    int heldChannel = 1;
    void stopSound();
    HeldKeys keys;
    std::array<std::atomic<std::uint64_t>, 2> down {};
    void publishKeys() noexcept;
    FactoryBores factory;
    Profile installed;
    std::atomic<bool> needsBuild { false };
    const std::atomic<float>* pickup = parameters.getRawParameterValue ("pickup");
    const std::atomic<float>* micLeft = parameters.getRawParameterValue ("micLeft");
    const std::atomic<float>* micRight = parameters.getRawParameterValue ("micRight");
    const std::atomic<float>* roomModel = parameters.getRawParameterValue ("roomModel");
    const std::atomic<float>* roomMix = parameters.getRawParameterValue ("roomMix");
    std::unique_ptr<Spatializer> spatializer;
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
    const std::atomic<float>* mapParameter = parameters.getRawParameterValue ("fingering");
    const std::atomic<float>* instrument = parameters.getRawParameterValue ("instrument");

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LDSP_Horn2AudioProcessor)
};
