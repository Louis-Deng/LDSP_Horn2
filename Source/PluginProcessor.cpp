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
    builder = {};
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
Profile LDSP_Horn2AudioProcessor::profile() const
{
    const int id = int (instrument->load());
    if (id != 0)
        return { Instruments::segmentCount (id), 0, 0, 0, Instruments::lengthMm (id), attenuation->load(), id };

    const int overrideCount = int (extended->load());
    return { overrideCount ? overrideCount : int (segmentCount->load()), int (geometrySeed->load()),
             int (lengthSeed->load()), int (diameterSeed->load()), int (totalLength->load()), attenuation->load() };
}

void LDSP_Horn2AudioProcessor::setValue (const char* id, float value)
{
    auto* parameter = parameters.getParameter (id);
    const float normalized = parameter->convertTo0to1 (value);
    if (juce::approximatelyEqual (parameter->getValue(), normalized)) return;
    parameter->beginChangeGesture();
    parameter->setValueNotifyingHost (normalized);
    parameter->endChangeGesture();
}

void LDSP_Horn2AudioProcessor::setCount (int n)
{
    const bool legacy = n >= 3 && n <= 128;
    if (legacy) setValue ("segmentCount", float (n));
    setValue ("extendedCount", legacy ? 0.0f : float (n));
}

bool LDSP_Horn2AudioProcessor::randomize (bool resetGeometry)
{
    auto& rng = juce::Random::getSystemRandom();
    const int locks = Profile::effective (int (parameters.getRawParameterValue ("locks")->load()));
    const auto old = profile();
    if (!resetGeometry && !old.canRoll (locks)) return false;
    auto next = Profile { old.count };
    if (!resetGeometry)
    {
        Bore probe;
        for (int attempt = 0; attempt < 8; ++attempt)
        {
            next = old.roll (locks, unsigned (rng.nextInt()));
            const double rate = getSampleRate() > 0 ? getSampleRate() : 48000.0;
            probe.prepare (rate, next.geometry(), next.loss);
            const int samples = 64 + int (4.0 * rate * next.mm / 347230.0);
            for (int i = 0; i < samples && probe.healthy(); ++i)
                probe.process (i == 0 ? 1.0f : 0.0f, false);
            if (probe.healthy()) break;
            if (attempt == 7) return false;
        }
    }
    editing = true;
    if (resetGeometry || old.instrument != 0) setValue ("geometrySeed", 0);
    if (next.count != old.count || old.instrument != 0) setCount (next.count);
    setValue ("lengthSeed", float (next.lengths));
    setValue ("diameterSeed", float (next.diameters));
    setValue ("totalLength", float (next.mm));
    if (resetGeometry || !(locks & Profile::damping)) setValue ("attenuationDb", next.loss);
    if (!resetGeometry && !(locks & Profile::method)) setValue ("boreMethod", float (rng.nextBool()));
    if (!resetGeometry && !(locks & Profile::exciter)) setValue ("excitation", float (rng.nextBool()));
    setValue ("instrument", 0);
    editing = false;
    return true;
}

void LDSP_Horn2AudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused (samplesPerBlock);
    builder = {};
    ready = false;
    voice.prepare (sampleRate);
    const auto initial = profile();
    prepared.prepare (sampleRate, initial.geometry(), initial.loss);
    voice.install (prepared);
    // A single producer owns the spare bore until the audio thread takes it.
    pending = initial;
    builder = std::jthread ([this, sampleRate] (std::stop_token stop)
    {
        while (!stop.stop_requested())
        {
            if (!ready && !editing)
            {
                const auto next = profile();
                if (next != pending)
                {
                    prepared.prepare (sampleRate, next.geometry(), next.loss);
                    if (!editing && next == profile())
                    {
                        pending = next;
                        ready = true;
                    }
                }
            }
            std::this_thread::sleep_for (std::chrono::milliseconds (2));
        }
    });
}

void LDSP_Horn2AudioProcessor::releaseResources()
{
    builder = {};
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
    if (ready && !editing)
    {
        if (pending != profile())
        {
            // Rebuild even if automation returns to this discarded value.
            pending.count = 0;
            ready = false;
        }
        else if (voice.install (prepared)) ready = false;
    }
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
        {
            auto state = juce::ValueTree::fromXml (*xml);
            // Earlier presets have no overrides. Clear any previous roll.
            for (const auto* id : { "lengthSeed", "diameterSeed", "totalLength", "attenuationDb", "extendedCount", "locks", "instrument" })
                if (!state.getChildWithProperty ("id", id).isValid())
                    state.appendChild (juce::ValueTree ("PARAM", { { "id", id }, { "value", juce::String (id) == "totalLength" ? 180 : 0 } }), nullptr);
            parameters.replaceState (state);
        }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LDSP_Horn2AudioProcessor();
}
