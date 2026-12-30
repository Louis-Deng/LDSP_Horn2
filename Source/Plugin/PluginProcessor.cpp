/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <Spatializer.h>
#include "../Audio/Bore/PlayingBore.h"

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
    for (auto* param : getParameters())
        if (auto* identified = dynamic_cast<juce::AudioProcessorParameterWithID*> (param))
            parameters.addParameterListener (identified->paramID, this);
}

LDSP_Horn2AudioProcessor::~LDSP_Horn2AudioProcessor()
{
    cancelPendingUpdate();
    builder = {};
    for (auto* param : getParameters())
        if (auto* identified = dynamic_cast<juce::AudioProcessorParameterWithID*> (param))
            parameters.removeParameterListener (identified->paramID, this);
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
    return roomMix->load() > 0 ? 9.0 : 1.0;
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
void LDSP_Horn2AudioProcessor::resetLipSettings (int map)
{
    const auto values = LipParameters::defaults (map);
    for (std::size_t i = 0; i < values.size(); ++i)
        setValue (LipParameters::controls[i].id, float (values[i]));
}

void LDSP_Horn2AudioProcessor::applyInstrument (int id)
{
    revision = 0;
    geometryBase = id;
    setValue ("fingering", float (id));
    resetLipSettings (id);
    setValue ("bodyType", float (Instruments::bank[id].source));
    if (!id) return;
    const auto& preset = Instruments::bank[id];
    setValue ("excitation", preset.source == Instruments::Source::jet ? 2.0f
                            : preset.source == Instruments::Source::reed ? 1.0f : 0.0f);
    setValue ("inputMm", float (preset.inputMm));
    setValue ("outputMm", float (preset.outputMm));
    setValue ("attenuationDb", 0);
    setValue ("boreMethod", 1);
    setValue ("pickup", 0);
    setValue ("micLeft", 0);
    setValue ("micRight", 100);
}

void LDSP_Horn2AudioProcessor::handleAsyncUpdate()
{
    // VST3 suppresses nested value notifications during incoming automation.
    // Republish the current dependent values after that callback returns.
    if (loading.exchange (true)) return;
    const auto notify = [this] (const char* id)
    {
        auto* parameter = parameters.getParameter (id);
        parameter->beginChangeGesture();
        parameter->sendValueChangedMessageToListeners (parameter->getValue());
        parameter->endChangeGesture();
    };
    for (auto* id : { "fingering", "bodyType", "excitation", "inputMm", "outputMm", "attenuationDb", "boreMethod", "pickup", "micLeft", "micRight" })
        notify (id);
    for (const auto& control : LipParameters::controls) notify (control.id);
    loading = false;
}

void LDSP_Horn2AudioProcessor::parameterChanged (const juce::String& key, float value)
{
    // Performance and mix adjustments leave the selected factory bore intact.
    if (loading || editing || key.startsWith ("lip") || key == "roomModel" || key == "roomMix" || key == "mouthpieceCents"
        || key == "pickup" || key == "micLeft" || key == "micRight" || key == "attenuationDb"
        || key == "masterDb" || key == "masterMute") return;
    if (key == "instrument")
    {
        loading = true;
        applyInstrument (int (value));
        loading = false;
        triggerAsyncUpdate();
        return;
    }
    if (key == "fingering")
    {
        resetLipSettings (int (value));
        triggerAsyncUpdate();
    }
    // Detach the menu selection but retain the measured cylinders until a
    // generator control explicitly replaces them.
    if (key == "segmentCount" || key == "extendedCount" || key == "totalLength"
        || key == "geometrySeed" || key == "lengthSeed" || key == "diameterSeed")
    {
        geometryBase = 0;
        revision = 0;
    }
    if (displayInstrument())
    {
        loading = true;
        setValue ("instrument", 0);
        loading = false;
    }
}

Profile LDSP_Horn2AudioProcessor::profile() const
{
    const int id = geometryBase.load();
    const int overrideCount = int (extended->load());
    Profile result { overrideCount ? overrideCount : int (segmentCount->load()), int (geometrySeed->load()),
                     int (lengthSeed->load()), int (diameterSeed->load()), int (totalLength->load()), attenuation->load() };
    if (id != 0)
        result = { Instruments::segmentCount (id), 0, 0, 0, Instruments::lengthMm (id), attenuation->load(), id };
    result.revision = revision.load();
    if (result.revision)
    {
        result.editedMm = editedLength.load();
        result.count = editedCount.load();
    }
    result.mouthpieceCents = mouthpiece->load();
    result.fingering = fingeringIndex();
    result.type = bodyType();
    result.midi = result.fingering ? held.load() : -1;
    result.setPlayingOffsets (input->load(), output->load());
    return result;
}

// Vector copies and allocation stay on the UI, state and builder threads.
std::vector<Bore::Segment> LDSP_Horn2AudioProcessor::fullGeometry (const Profile& state) const
{
    if (!state.revision) return state.geometry();
    std::lock_guard lock (segmentLock);
    return edited;
}

void LDSP_Horn2AudioProcessor::preparePlayingBore (const Profile& state, double rate)
{
    auto sections = state.trim (fullGeometry (state));
    const auto mount = PlayingBore::configure (sections, state.fingering, state.midi, state.type, state.mouthpieceCents);
    prepared.prepare (rate, sections, state.loss, mount);
}

double LDSP_Horn2AudioProcessor::editSegment (int index, bool diameter, double mm)
{
    auto state = profile();
    auto sections = fullGeometry (state);
    if (index < 0 || size_t (index) >= sections.size() || !std::isfinite (mm)) return mm;
    auto& section = sections[size_t (index)];
    mm = std::clamp (mm, 0.001, diameter ? 500.0 : 6000.0);
    if (diameter) section.radius = mm / 2000;
    else
    {
        double other = 0;
        for (const auto& part : sections)
            if (&part != &section) other += part.length * 1000;
        const double lower = std::max (0.001, std::ceil ((1 - other) * 1000 - 1e-7) / 1000);
        const double upper = std::max (lower, std::floor ((6000 - other) * 1000 + 1e-7) / 1000);
        mm = std::clamp (mm, lower, upper);
        section.length = mm / 1000;
    }
    double total = 0;
    for (auto part : sections) total += part.length * 1000;

    {
        std::lock_guard lock (segmentLock);
        edited = std::move (sections);
        editedLength = total;
        editedCount = int (edited.size());
        revision = ++nextRevision;
    }
    if (displayInstrument())
    {
        loading = true;
        selectInstrument (0);
        loading = false;
    }
    updateHostDisplay (ChangeDetails().withNonParameterStateChanged (true));
    return mm;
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
    revision = 0;
    if (!editing && geometryBase.exchange (0) != 0)
        selectInstrument (0);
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
            probe.prepare (rate, next.activeGeometry(), next.loss);
            const int samples = 64 + int (4.0 * rate * next.mm / 347230.0);
            for (int i = 0; i < samples && probe.healthy(); ++i)
                probe.process (i == 0 ? 1.0f : 0.0f, false);
            if (probe.healthy()) break;
            if (attempt == 7) return false;
        }
    }
    editing = true;
    revision = 0;
    geometryBase = 0;
    setValue ("inputMm", float (next.inputMm));
    setValue ("outputMm", float (next.outputMm));
    if (resetGeometry || old.instrument != 0) setValue ("geometrySeed", 0);
    if (next.count != old.count || old.instrument != 0) setCount (next.count);
    setValue ("lengthSeed", float (next.lengths));
    setValue ("diameterSeed", float (next.diameters));
    setValue ("totalLength", float (next.mm));
    if (resetGeometry || !(locks & Profile::damping)) setValue ("attenuationDb", next.loss);
    if (!resetGeometry && !(locks & Profile::method)) setValue ("boreMethod", float (rng.nextBool()));
    if (!resetGeometry && !(locks & Profile::exciter)) setValue ("excitation", float (rng.nextInt (3)));
    setValue ("instrument", 0);
    if (resetGeometry)
    {
        setValue ("fingering", 0);
        setValue ("bodyType", 0);
    }
    else
    {
        // Draw a different named scheme on every successful roll.
        const int map = 1 + (old.fingering + rng.nextInt (Instruments::count - 1)) % Instruments::count;
        setValue ("fingering", float (map));
        resetLipSettings (map);
    }
    editing = false;
    return true;
}

void LDSP_Horn2AudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    masterGain.reset (sampleRate, 0.020);
    masterGain.setCurrentAndTargetValue (targetGain());
    spatializer = std::make_unique<Spatializer>();
    spatializer->prepare (sampleRate, juce::jmax (1, samplesPerBlock), getTotalNumOutputChannels());
    builder = {};
    ready = needsBuild = false;
    keys.clear();
    publishKeys();
    held = -1;
    sustainChannels = {};
    voice.prepare (sampleRate);
    factory.prepare (sampleRate);
    const auto initial = profile();
    preparePlayingBore (initial, sampleRate);
    voice.install (prepared);
    // A single producer owns the spare bore until the audio thread takes it.
    installed = initial;
    builder = std::jthread ([this, sampleRate] (std::stop_token stop)
    {
        while (!stop.stop_requested())
        {
            if (!ready && !editing && needsBuild.exchange (false))
            {
                const auto next = profile();
                preparePlayingBore (next, sampleRate);
                pending = next;
                ready = true;
            }
            std::this_thread::sleep_for (std::chrono::milliseconds (2));
        }
    });
}

void LDSP_Horn2AudioProcessor::reset()
{
    sustainChannels = {};
    stopSound();
}

void LDSP_Horn2AudioProcessor::publishKeys() noexcept
{
    // The editor never reads the audio thread's mutable note stack.
    const auto mask = keys.down();
    for (std::size_t i = 0; i < mask.size(); ++i)
        down[i].store (mask[i]);
}

void LDSP_Horn2AudioProcessor::stopSound()
{
    voice.reset();
    keys.clear();
    publishKeys();
    installed.count = 0;
    held = -1;
    if (spatializer) spatializer->reset();
}

void LDSP_Horn2AudioProcessor::releaseResources()
{
    builder = {};
    spatializer.reset();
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
    const int source = excitationIndex();
    const bool reed = source == 1;
    const bool waveguide = method->load() >= 0.5f;
    const auto body = bodyType();
    voice.setMouthpieceCents (mouthpiece->load());
    voice.setPickups (pickup->load() >= 0.5f || buffer.getNumChannels() == 1,
                      Instruments::pickupFraction (body, micLeft->load()),
                      Instruments::pickupFraction (body, micRight->load()));
    const int preset = fingeringIndex();
    if (Technique::slideMap (preset) || Technique::valveMap (preset))
        voice.setLipSettings (preset, lips.read());
    const bool mapped = preset != 0;
    const int expressionNumber = int (expressionCC->load());
    const int depthNumber = int (depthCC->load());
    const int rateNumber = int (rateCC->load());
    if (!mapped && lastMap != 0) sustainChannels = {};
    const auto applyControls = [&]
    {
        const auto& controls = sustainChannels[std::size_t (heldChannel - 1)];
        voice.setSustainControls (controls.expression, controls.depth, controls.rate, controls.wheel);
    };
    const auto updateBore = [&]
    {
        if (editing) return;
        const auto state = profile();
        if (ready && (pending != state || installed == state)) ready = false;
        if (installed == state) return;
        if (auto* cached = factory.find (state))
        {
            voice.selectFactory (*cached);
            installed = state;
            return;
        }
        voice.cancelQueued();
        if (!ready)
            needsBuild = true;
        else if (pending == state && voice.install (prepared, FactoryBores::matchesPreset (state)))
        {
            installed = state;
            ready = false;
        }
    };
    const auto updateNote = [&] (int pressed)
    {
        const auto key = keys.current (preset);
        const int previous = held.load();
        if (previous == key.midi && heldChannel == key.channel && lastMap == preset && pressed != key.midi) return;
        held = key.midi;
        if (key.midi >= 0)
        {
            heldChannel = key.channel;
            voice.noteOn (key.midi, key.velocity, preset, Technique::lookup (preset, key.midi));
            if (mapped) applyControls();
        }
        else if (previous >= 0)
            voice.noteOff (previous);
        updateBore();
    };
    if (lastMap != preset) updateNote (-1);
    else updateBore();
    lastMap = preset;
    int cursor = 0;
    const auto renderTo = [&] (int end)
    {
        while (cursor < end)
        {
            const auto sample = voice.processStereo (reed, waveguide, source == 2);
            for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
                buffer.setSample (ch, cursor, sample[std::size_t (ch)]);
            ++cursor;
        }
    };

    bool keysChanged = false;
    for (const auto event : midiMessages)
    {
        if (event.numBytes != 3) continue;
        renderTo (juce::jlimit (0, buffer.getNumSamples(), event.samplePosition));
        const auto message = event.getMessage();
        const int channel = message.getChannel();
        if (message.isNoteOn())
        {
            keysChanged = true;
            keys.press (message.getNoteNumber(), message.getFloatVelocity(), channel);
            updateNote (message.getNoteNumber());
        }
        else if (message.isNoteOff())
        {
            keysChanged = true;
            keys.release (message.getNoteNumber(), channel);
            updateNote (-1);
        }
        else if (message.isAllNotesOff() || message.isAllSoundOff())
        {
            if (mapped)
            {
                keysChanged = true;
                keys.releaseChannel (channel);
                if (channel != heldChannel) continue;
                if (keys.current (preset).midi >= 0)
                {
                    updateNote (-1);
                    continue;
                }
            }
            // MIDI panic stops the sound but preserves controller positions.
            stopSound();
        }
        else if (mapped && (message.isController() || message.isPitchWheel()))
        {
            auto& controls = sustainChannels[std::size_t (channel - 1)];
            if (message.isPitchWheel())
                controls.wheel = message.getPitchWheelValue();
            else if (message.getControllerNumber() == 121)
                controls = {};
            else
            {
                const int number = message.getControllerNumber();
                if (number != expressionNumber && number != depthNumber && number != rateNumber) continue;
                const int value = message.getControllerValue();
                // A single physical controller may drive multiple gestures.
                if (number == expressionNumber) controls.expression = value;
                if (number == depthNumber) controls.depth = value;
                if (number == rateNumber) controls.rate = value;
            }
            if (channel == heldChannel && held.load() >= 0) applyControls();
        }
    }
    if (keysChanged) publishKeys();
    renderTo (buffer.getNumSamples());
    if (spatializer)
        spatializer->process (buffer, int (roomModel->load()), roomMix->load());
    masterGain.setTargetValue (targetGain());
    masterGain.applyGain (buffer, buffer.getNumSamples());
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
    auto state = parameters.copyState();
    state.setProperty ("bankRevision", 3, nullptr);
    state.setProperty ("geometryBase", geometryBase.load(), nullptr);
    state.removeChild (state.getChildWithName ("Cylinders"), nullptr);
    const auto current = profile();
    if (current.revision)
    {
        juce::ValueTree rows ("Cylinders");
        for (auto section : fullGeometry (current))
            rows.appendChild (juce::ValueTree ("Section", { { "length", section.length },
                                                            { "radius", section.radius } }), nullptr);
        state.appendChild (rows, nullptr);
    }
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void LDSP_Horn2AudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (parameters.state.getType()))
        {
            auto state = juce::ValueTree::fromXml (*xml);
            if (int (state.getProperty ("bankRevision", 1)) < 2)
            {
                // The removed slot falls back to Bb trumpet. Geometry and
                // fingering can be selected independently in older sessions.
                const auto migrate = [] (int id)
                {
                    if (id == 7) return 13;
                    return juce::jlimit (0, Instruments::count, id > 7 ? id - 1 : id);
                };
                for (const auto* id : { "instrument", "fingering" })
                    if (auto param = state.getChildWithProperty ("id", id); param.isValid())
                        param.setProperty ("value", migrate (param["value"]), nullptr);
                if (state.hasProperty ("geometryBase"))
                    state.setProperty ("geometryBase", migrate (state["geometryBase"]), nullptr);
                state.setProperty ("bankRevision", 2, nullptr);
            }
            for (const auto* id : { "expressionCC", "depthCC", "rateCC", "mouthpieceCents", "masterDb", "masterMute" })
                if (!state.getChildWithProperty ("id", id).isValid())
                {
                    const auto* parameter = parameters.getParameter (id);
                    const auto value = parameter->convertFrom0to1 (parameter->getDefaultValue());
                    state.appendChild (juce::ValueTree ("PARAM", { { "id", id }, { "value", value } }), nullptr);
                }
            // Earlier presets have no overrides. Clear any previous roll.
            for (const auto* id : { "lengthSeed", "diameterSeed", "totalLength", "attenuationDb", "extendedCount", "locks", "instrument", "inputMm", "outputMm" })
                if (!state.getChildWithProperty ("id", id).isValid())
                    state.appendChild (juce::ValueTree ("PARAM", { { "id", id }, { "value", juce::String (id) == "totalLength" ? 180 : 0 } }), nullptr);
            for (auto* id : { "pickup", "micLeft", "micRight", "roomModel", "roomMix" })
                if (!state.getChildWithProperty ("id", id).isValid())
                    state.appendChild (juce::ValueTree ("PARAM", { { "id", id },
                        { "value", juce::String (id) == "micRight" ? 100 : 0 } }), nullptr);
            if (!state.getChildWithProperty ("id", "bodyType").isValid())
            {
                const int base = state.getProperty ("geometryBase", state.getChildWithProperty ("id", "instrument")["value"]);
                const auto type = Instruments::bank[juce::jlimit (0, Instruments::count, base)].source;
                state.appendChild (juce::ValueTree ("PARAM", { { "id", "bodyType" }, { "value", int (type) } }), nullptr);
            }
            // Before 0.4.4 the map always followed the retained geometry.
            if (!state.getChildWithProperty ("id", "fingering").isValid())
            {
                const auto oldPreset = state.getChildWithProperty ("id", "instrument")["value"];
                const int oldMap = state.getProperty ("geometryBase", oldPreset);
                state.appendChild (juce::ValueTree ("PARAM", { { "id", "fingering" },
                    { "value", juce::jlimit (0, Instruments::count, oldMap) } }), nullptr);
            }
            // Older sessions have no lip controls. Derive missing parameters
            // from the saved playing map, even when the body was edited.
            const auto lipDefaults = LipParameters::defaults (int (state.getChildWithProperty ("id", "fingering")["value"]));
            for (std::size_t i = 0; i < lipDefaults.size(); ++i)
            {
                const auto id = LipParameters::controls[i].id;
                if (!state.getChildWithProperty ("id", id).isValid())
                    state.appendChild (juce::ValueTree ("PARAM", { { "id", id }, { "value", lipDefaults[i] } }), nullptr);
            }
            loading = true;
            revision = 0;
            auto rows = state.getChildWithName ("Cylinders");
            // Only migrate the old factory piccolo stopper. A new
            // session may deliberately use 9 mm or a custom head.
            if (int (state.getProperty ("bankRevision", 1)) < 3 && rows.getNumChildren() == 0
                && int (state.getChildWithProperty ("id", "instrument")["value"]) == 10
                && int (state.getProperty ("geometryBase", 10)) == 10)
            {
                auto inlet = state.getChildWithProperty ("id", "inputMm");
                if (std::abs (double (inlet["value"]) - 9.0) < 1e-6)
                    inlet.setProperty ("value", Instruments::bank[10].inputMm, nullptr);
            }
            // The old oboe's 19 mm trim represented its empty reed well.
            // The assembled factory profile now starts at the reed tip.
            // Leave user edits and custom offsets untouched.
            if (rows.getNumChildren() == 0
                && int (state.getChildWithProperty ("id", "instrument")["value"]) == 6
                && int (state.getProperty ("geometryBase", 6)) == 6)
            {
                auto inlet = state.getChildWithProperty ("id", "inputMm");
                if (double (inlet["value"]) == 19.0)
                    inlet.setProperty ("value", Instruments::bank[6].inputMm, nullptr);
            }
            if (rows.getNumChildren() > 0 && rows.getNumChildren() <= 512)
            {
                std::vector<Bore::Segment> restored;
                double total = 0;
                for (auto row : rows)
                {
                    const double l = row["length"], r = row["radius"];
                    if (!(l > 0 && l <= 6 && r > 0 && r <= 0.25)) break;
                    restored.push_back ({ l, r });
                    total += l * 1000;
                }
                if (int (restored.size()) == rows.getNumChildren() && total >= 0.999999 && total <= 6000.000001)
                {
                    std::lock_guard lock (segmentLock);
                    edited = std::move (restored);
                    editedLength = total;
                    editedCount = int (edited.size());
                    revision = ++nextRevision;
                }
                state.removeChild (rows, nullptr);
            }
            parameters.replaceState (state);
            if (state.hasProperty ("geometryBase"))
                geometryBase = juce::jlimit (0, Instruments::count, int (state["geometryBase"]));
            else if (displayInstrument())
            {
                const auto& preset = Instruments::bank[displayInstrument()];
                geometryBase = displayInstrument();
                setValue ("excitation", preset.source == Instruments::Source::jet ? 2.0f
                                        : preset.source == Instruments::Source::reed ? 1.0f : 0.0f);
                setValue ("inputMm", float (preset.inputMm));
                setValue ("outputMm", float (preset.outputMm));
            }
            else geometryBase = 0;
            loading = false;
        }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LDSP_Horn2AudioProcessor();
}
