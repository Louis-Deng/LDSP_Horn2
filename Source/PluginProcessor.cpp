/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
LDSP_Horn2AudioProcessor::LDSP_Horn2AudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
}

LDSP_Horn2AudioProcessor::~LDSP_Horn2AudioProcessor()
{
}

//==============================================================================
const juce::String LDSP_Horn2AudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool LDSP_Horn2AudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool LDSP_Horn2AudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool LDSP_Horn2AudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double LDSP_Horn2AudioProcessor::getTailLengthSeconds() const
{
    return 1.0;
}

int LDSP_Horn2AudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int LDSP_Horn2AudioProcessor::getCurrentProgram()
{
    return 0;
}

void LDSP_Horn2AudioProcessor::setCurrentProgram (int)
{
}

const juce::String LDSP_Horn2AudioProcessor::getProgramName (int)
{
    return {};
}

void LDSP_Horn2AudioProcessor::changeProgramName (int, const juce::String&)
{
}

//==============================================================================
void LDSP_Horn2AudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused (samplesPerBlock);
    voice.prepare (sampleRate);
}

void LDSP_Horn2AudioProcessor::releaseResources()
{
    reset();
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool LDSP_Horn2AudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void LDSP_Horn2AudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    const bool reed = excitation->load() >= 0.5f;
    const bool waveguide = method->load() >= 0.5f;
    voice.selectGeometry (juce::roundToInt (segmentCount->load()), juce::roundToInt (geometrySeed->load()));
    int cursor = 0;
    const auto renderTo = [&] (int end)
    {
        while (cursor < end)
        {
            const auto sample = voice.process (reed, waveguide);
            for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
                buffer.setSample (ch, cursor, sample);
            ++cursor;
        }
    };

    for (const auto event : midiMessages)
    {
        if (event.numBytes != 3) continue;
        renderTo (juce::jlimit (0, buffer.getNumSamples(), event.samplePosition));
        const auto message = event.getMessage();
        if (message.isNoteOn())
            voice.noteOn (message.getNoteNumber(), message.getFloatVelocity());
        else if (message.isNoteOff())
            voice.noteOff (message.getNoteNumber());
        else if (message.isAllNotesOff() || message.isAllSoundOff())
            voice.reset();
    }
    renderTo (buffer.getNumSamples());
    midiMessages.clear();
}

//==============================================================================
bool LDSP_Horn2AudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* LDSP_Horn2AudioProcessor::createEditor()
{
    return new LDSP_Horn2AudioProcessorEditor (*this);
}

//==============================================================================
void LDSP_Horn2AudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = parameters.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void LDSP_Horn2AudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (parameters.state.getType()))
            parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LDSP_Horn2AudioProcessor();
}
