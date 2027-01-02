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

static void checkMasterOutput()
{
    // Compare two identical dry performances so changing note amplitude cannot
    // hide an incorrect master level, interrupted voice or stereo ramp.
    constexpr int rate = 48000, block = 120; // Eight blocks per 20 ms ramp.
    auto reference = std::make_unique<LDSP_Horn2AudioProcessor>();
    auto adjusted = std::make_unique<LDSP_Horn2AudioProcessor>();
    for (auto* player : { reference.get(), adjusted.get() })
    {
        player->selectInstrument (1);
        // Compare gain with both voices already in customized playback.
        player->setValue ("micLeft", 1);
        player->prepareToPlay (rate, block);
    }
    juce::AudioBuffer<float> dry (2, block), output (2, block);
    juce::MidiBuffer events;
    const auto process = [&] (bool attack = false)
    {
        const auto play = [&] (LDSP_Horn2AudioProcessor& player, juce::AudioBuffer<float>& buffer)
        {
            buffer.clear();
            events.clear();
            if (attack) events.addEvent (juce::MidiMessage::noteOn (1, 69, 0.8f), 0);
            player.processBlock (buffer, events);
        };
        play (*reference, dry);
        play (*adjusted, output);
    };
    const auto checkLevel = [&] (float expected)
    {
        for (int ch = 0; ch < 2; ++ch)
        {
            const float input = dry.getRMSLevel (ch, 0, block);
            check (input > 1.0e-6f, "silent reference voice");
            check (std::abs (output.getRMSLevel (ch, 0, block) / input - expected) < 0.001f,
                   "incorrect master gain");
        }
    };
    for (int i = 0; i < 80; ++i) process (i == 0);
    checkLevel (1);
    adjusted->setValue ("masterDb", -6);
    for (int i = 0; i < 8; ++i) process();
    process();
    const float gain = juce::Decibels::decibelsToGain (-6.0f);
    checkLevel (gain);
    for (bool mute : { true, false })
    {
        adjusted->setValue ("masterMute", mute ? 1.0f : 0.0f);
        for (int i = 0; i < 8; ++i)
        {
            process();
            if (i == 3)
                for (int ch = 0; ch < 2; ++ch)
                {
                    const float ratio = output.getRMSLevel (ch, 0, block) / dry.getRMSLevel (ch, 0, block);
                    check (ratio > 0.3f * gain && ratio < 0.7f * gain, "mute ramp duration");
                }
        }
        process();
        checkLevel (mute ? 0.0f : gain);
    }
    adjusted->setValue ("roomMix", 25);
    for (int i = 0; i < 40; ++i) process();
    adjusted->setValue ("masterMute", 1);
    for (int i = 0; i < 9; ++i) process();
    check (output.getMagnitude (0, block) == 0, "mute leaked wet signal");
    adjusted->releaseResources();
    reference->releaseResources();
}

// Run separately with --editor on a desktop. Keep normal CTest runs headless.
static void checkMasterEditor()
{
    auto synth = std::make_unique<LDSP_Horn2AudioProcessor>();
    synth->selectInstrument (4);
    std::unique_ptr<juce::AudioProcessorEditor> editor (synth->createEditor());
    check (editor != nullptr, "missing editor");
    juce::Slider* dial = nullptr;
    juce::Button* button = nullptr;
    juce::ComboBox* placement = nullptr;
    for (auto* child : editor->getChildren())
    {
        if (child->getTitle() == "Master volume in dB") dial = dynamic_cast<juce::Slider*> (child);
        if (child->getTitle() == "Mute master output") button = dynamic_cast<juce::Button*> (child);
        if (child->getTitle() == "Mic placement") placement = dynamic_cast<juce::ComboBox*> (child);
    }
    check (dial && button && placement, "missing mix controls");
    juce::TextButton* tuning = nullptr;
    for (auto* child : editor->getChildren())
        if (child->getName() == "Tuning mode") tuning = dynamic_cast<juce::TextButton*> (child);
    check (tuning && tuning->isVisible() && tuning->getButtonText() == "Concert tuning", "concert switch");
    tuning->onClick();
    check (synth->fingeringIndex() == 4 && std::abs (synth->profile().mouthpieceCents) < .001f
           && tuning->getButtonText() == "Original tuning", "original tuning switch");
    tuning->onClick();
    check (std::abs (synth->profile().mouthpieceCents + 16) < .001f, "concert tuning switch");
    check (dial->isDoubleClickReturnEnabled() && dial->getDoubleClickReturnValue() == 0, "master reset");
    placement->setSelectedId (2, juce::sendNotificationSync);
    dial->setValue (-8.5, juce::sendNotificationSync);
    button->setToggleState (true, juce::sendNotificationSync);
    auto read = [&] (const char* id) { return synth->parameters.getRawParameterValue (id)->load(); };
    check (std::abs (read ("micLeft") - 36) < 0.01f && std::abs (read ("micRight") - 64) < 0.01f,
           "chamber selection");
    check (synth->displayInstrument() == 4 && std::abs (read ("masterDb") + 8.5f) < 0.01f
           && read ("masterMute") > 0.5f, "editor to parameter");
    synth->setValue ("masterDb", -3);
    synth->setValue ("masterMute", 0);
    check (!button->getToggleState() && std::abs (dial->getValue() + 3) < 0.01, "parameter to editor");
}

static void checkPresetMenu()
{
    auto synth = std::make_unique<LDSP_Horn2AudioProcessor>();
    synth->selectInstrument (13);
    synth->setValue ("masterDb", -2);
    std::unique_ptr<juce::AudioProcessorEditor> editor (synth->createEditor());
    juce::ComboBox* box = nullptr;
    for (auto* child : editor->getChildren())
    {
        check (child->getName() != "Key mapping", "obsolete mapping selector");
        if (child->getName() == "Instrument") box = dynamic_cast<juce::ComboBox*> (child);
    }
    check (box && box->getText() == "Bb trumpet (customized)", "customized selector");
    const juce::StringArray headings { "Concert Woodwind", "Concert Brass", "Historical Instruments" };
    int heading = 0, row = 0;
    const int ids[] { 0, 10, 9, 44, 45, 6, 29, 11, 49, 50, 41, 52, 51, 4, 40, 53, 46, 47, 42, 54, 48, 12, 43, 56, 5, 16, 17, 39, 55, 32, 34, 33, 21, 13, 35, 36, 23, 24, 14, 20, 30, 18, 19, 31, 37, 25, 22, 57, 58, 27, 28, 26, 15, 38, 1, 2, 3, 7, 8 };
    for (juce::PopupMenu::MenuItemIterator it (*box->getRootMenu()); it.next();)
    {
        const auto& item = it.getItem();
        if (item.isSectionHeader)
            check (item.text == headings[heading++], "section order");
        else
            check (row <= Instruments::count && item.itemID == ids[row++] + 1, "preset order");
    }
    check (row == Instruments::count + 1 && heading == 3, "missing preset or header");
    box->setSelectedId (14, juce::sendNotificationSync);
    check (synth->fingeringIndex() == 13, "same row did not reload");
    box->setSelectedItemIndex (1, juce::sendNotificationSync);
    check (synth->fingeringIndex() == 10, "menu order changed preset ID");
}

static void checkLipControls()
{
    auto synth = std::make_unique<LDSP_Horn2AudioProcessor>();
    const auto expect = [&] (int id)
    {
        auto expected = LipParameters::defaults (id);
        for (std::size_t i = 0; i < expected.size(); ++i)
        {
            const auto* value = synth->parameters.getRawParameterValue (LipParameters::controls[i].id);
            check (value && std::abs (value->load() - expected[i]) < 1e-6, "lip defaults");
        }
    };
    for (int id : { 13, 14, 15, 7, 8 })
    {
        synth->selectInstrument (id);
        expect (id);
        synth->setValue ("lipCoupling3", .578f);
        synth->setValue ("lipTravel", .0012f);
        check (synth->displayInstrument() == id, "lip edit detached preset");
        juce::MemoryBlock saved;
        synth->getStateInformation (saved);
        synth->selectInstrument (4);
        synth->setStateInformation (saved.getData(), int (saved.getSize()));
        auto& state = synth->parameters;
        check (std::abs (state.getRawParameterValue ("lipCoupling3")->load() - .578f) < 1e-6f
               && std::abs (state.getRawParameterValue ("lipTravel")->load() - .0012f) < 1e-6f,
               "lip edit recall");
        auto old = state.copyState();
        for (const auto& c : LipParameters::controls)
            old.removeChild (old.getChildWithProperty ("id", c.id), nullptr);
        juce::AudioProcessor::copyXmlToBinary (*old.createXml(), saved);
        synth->setStateInformation (saved.getData(), int (saved.getSize()));
        expect (id);
    }
    synth->selectInstrument (13);
    expect (13);
}

static void checkPhysicsEditor()
{
    auto synth = std::make_unique<LDSP_Horn2AudioProcessor>();
    synth->selectInstrument (13);
    std::unique_ptr<juce::AudioProcessorEditor> editor (synth->createEditor());
    for (auto* child : editor->getChildren())
        if (auto* button = dynamic_cast<juce::TextButton*> (child))
            if (button->getButtonText() == "Advanced") { button->onClick(); break; }
    juce::Component* panel = nullptr;
    for (auto* child : editor->getChildren())
        if (child->getName() == "Advanced Physics") panel = child;
    check (panel && panel->isVisible(), "physics panel visibility");
    juce::TextButton* reset = nullptr;
    std::size_t count = 0;
    for (auto* child : panel->getChildren())
    {
        if (auto* slider = dynamic_cast<juce::Slider*> (child))
        {
            check (slider->isVisible() && slider->isDoubleClickReturnEnabled(), "missing lip slider");
            check (slider->getSliderStyle() == juce::Slider::LinearHorizontal
                   && slider->getTextBoxPosition() == juce::Slider::TextBoxRight
                   && slider->isTextBoxEditable(), "lip slider layout");
            if (slider->getName() == "lipCoupling2")
            {
                check (std::abs (slider->getDoubleClickReturnValue() - .88) < 1e-6, "preset slider reset");
                const auto now = juce::Time::getCurrentTime();
                const juce::Point<float> start { slider->getPositionOfValue (.5), 5.f };
                const juce::MouseEvent down (juce::Desktop::getInstance().getMainMouseSource(), start,
                    juce::ModifierKeys::leftButtonModifier, 0, 0, 0, 0, 0, slider, slider, now, start, now, 1, false);
                slider->mouseDown (down);
                check (std::abs (slider->getValue() - .5) < .005, "lip bar click");
                const auto drag = down.withNewPosition (juce::Point<float> { slider->getPositionOfValue (1.3), 20.f });
                slider->mouseDrag (drag);
                slider->mouseUp (drag);
                check (std::abs (slider->getValue() - 1.3) < .005, "lip bar drag");
                slider->mouseDoubleClick (down);
                check (std::abs (slider->getValue() - .88) < 1e-6, "lip bar double click");
                slider->setValue (.731, juce::sendNotificationSync);
            }
            ++count;
        }
        if (auto* button = dynamic_cast<juce::TextButton*> (child))
            if (button->getButtonText() == "Reset lips") reset = button;
    }
    const auto* value = synth->parameters.getRawParameterValue ("lipCoupling2");
    check (count == LipParameters::count && reset && std::abs (value->load() - .731f) < 1e-6f,
           "lip slider attachment");
    reset->onClick();
    check (std::abs (value->load() - .88f) < 1e-6f, "lip reset");
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    if (argc == 2 && juce::String (argv[1]) == "--editor")
    {
        checkPresetMenu();
        checkMasterEditor();
        checkPhysicsEditor();
        return 0;
    }
    const auto a = impulse (2, 0, 48000);
    const auto b = impulse (2, 1, 48000);
    const auto c = impulse (2, 2, 48000);
    check (a != b && b != c && a != c, "duplicate room responses");
    impulse (1, 1, 44100);
    checkMasterOutput();
    checkLipControls();
    auto synth = std::make_unique<LDSP_Horn2AudioProcessor>();
    auto& state = synth->parameters;
    check (!state.getParameter ("fingering"), "mapping still exposed");
    for (int id = 1; id <= Instruments::count; ++id)
    {
        synth->selectInstrument (id);
        check (synth->fingeringIndex() == id, "preset map");
        constexpr float original[] { 0, 0, 0, 0, -16, 19, -8, 0, 0, -10, -36.5f, -8, -29, 25, -37, 18 };
        const auto cents = Instruments::concertCents[id];
        if (id < 16) check (cents == original[id], "changed reference bank");
        else check (cents != 0 && std::abs (cents) <= 50, "invalid concert offset");
        check (std::abs (synth->profile().mouthpieceCents - cents) < .001f, "concert tuning");
        if (cents != 0)
            check (state.getRawParameterValue ("micLeft")->load() == 36
                   && state.getRawParameterValue ("micRight")->load() == 64, "concert microphones");
        check (std::abs (synth->profile().loss) < .001f, "preset damping");
        synth->setValue ("mouthpieceCents", 0);
        check (synth->fingeringIndex() == id, "original tuning detached map");
        synth->setValue ("mouthpieceCents", 4.3f);
        check (synth->fingeringIndex() == id, "manual tuning detached map");
        juce::MemoryBlock tuned;
        synth->getStateInformation (tuned);
        synth->selectInstrument (0);
        synth->setStateInformation (tuned.getData(), int (tuned.getSize()));
        check (synth->fingeringIndex() == id && std::abs (synth->profile().mouthpieceCents - 4.3f) < .001f,
               "manual tuning recall");
        synth->selectInstrument (id);
        check (std::abs (synth->profile().mouthpieceCents - cents) < .001f, "tuning reselect");
        synth->setValue ("locks", 1);
        check (synth->fingeringIndex() == id, "lock changed map");
        synth->setValue ("locks", 0);
        synth->editSegment (0, true, 12);
        check (!synth->fingeringIndex() && synth->displayInstrument() == id, "segment edit");
        synth->selectInstrument (id);
        check (synth->fingeringIndex() == id && !synth->editRevision(), "reselect");
    }
    check (synth->randomize (false) && !synth->fingeringIndex() && synth->displayInstrument() == Instruments::count,
           "roll lost source or assigned map");
    auto* mix = state.getParameter ("roomMix");
    auto* room = state.getParameter ("roomModel");
    auto* level = state.getParameter ("masterDb");
    auto* mute = state.getParameter ("masterMute");
    check (level && mute && level->convertFrom0to1 (0) == -60 && level->convertFrom0to1 (1) == 6,
           "master range");
    const auto masterAtUnity = [&]
    {
        return std::abs (level->convertFrom0to1 (level->getValue())) < 0.001f && mute->getValue() == 0;
    };
    check (masterAtUnity(), "master defaults");
    check (mix->getValue() == 0 && mix->convertFrom0to1 (1) == 50, "mix range");
    synth->selectInstrument (1);
    mix->setValueNotifyingHost (0.5f);
    room->setValueNotifyingHost (1);
    check (synth->displayInstrument() == 1, "room edit detached instrument");
    synth->setValue ("pickup", 1);
    synth->setValue ("pickup", 0);
    synth->setValue ("micLeft", 36);
    synth->setValue ("micRight", 64);
    synth->setValue ("attenuationDb", 0.5f);
    synth->setValue ("mouthpieceCents", -1.2f);
    synth->setValue ("masterDb", -4.5f);
    synth->setValue ("masterMute", 1);
    check (synth->displayInstrument() == 1 && synth->profile().instrument == 1 && synth->fingeringIndex() == 0,
           "mix or tuning edit detached instrument");
    juce::MemoryBlock saved;
    synth->getStateInformation (saved);
    mix->setValueNotifyingHost (0);
    room->setValueNotifyingHost (0);
    synth->setValue ("masterDb", 0);
    synth->setValue ("masterMute", 0);
    synth->setValue ("totalLength", 250);
    check (synth->displayInstrument() == 1 && synth->profile().instrument == 0, "geometry lost source");
    synth->setStateInformation (saved.getData(), int (saved.getSize()));
    check (synth->displayInstrument() == 1 && synth->fingeringIndex() == 0 && std::abs (level->convertFrom0to1 (level->getValue()) + 4.5f) < 0.001f
           && mute->getValue() == 1, "preset or master recall");
    check (mix->getValue() == 0.5f && room->getValue() == 1, "state recall");
    check (synth->getTailLengthSeconds() >= 7.08, "tail too short");
    auto legacy = state.copyState();
    for (auto* id : { "roomMix", "roomModel", "masterDb", "masterMute" })
        legacy.removeChild (legacy.getChildWithProperty ("id", id), nullptr);
    juce::MemoryBlock old;
    juce::AudioProcessor::copyXmlToBinary (*legacy.createXml(), old);
    synth->setStateInformation (old.getData(), int (old.getSize()));
    check (mix->getValue() == 0 && room->getValue() == 0, "legacy session inherited room");
    check (masterAtUnity(), "legacy session inherited master settings");

    // A saved mapping must never override the instrument, including on a second recall.
    const auto checkBank = [&] (int preset, int map, int base, int newPreset, int newMap, int newBase)
    {
        auto session = state.copyState();
        session.removeProperty ("bankRevision", nullptr);
        session.removeProperty ("customized", nullptr);
        session.setProperty ("geometryBase", base, nullptr);
        session.getChildWithProperty ("id", "instrument").setProperty ("value", preset, nullptr);
        session.appendChild (juce::ValueTree ("PARAM", { { "id", "fingering" }, { "value", map } }), nullptr);
        juce::MemoryBlock data;
        juce::AudioProcessor::copyXmlToBinary (*session.createXml(), data);
        for (int pass = 0; pass < 2; ++pass)
        {
            synth->setStateInformation (data.getData(), int (data.getSize()));
            check (synth->displayInstrument() == newPreset, "incorrect preset after bank migration");
            check (synth->fingeringIndex() == newMap, "incorrect fingering after bank migration");
            check (synth->profile().instrument == newBase, "incorrect geometry after bank migration");
            synth->getStateInformation (data);
        }
    };
    checkBank (6, 6, 6, 6, 6, 6);
    checkBank (7, 7, 7, 13, 13, 13);
    checkBank (8, 8, 8, 7, 7, 7);
    checkBank (16, 16, 16, 15, 15, 15);
    checkBank (0, 11, 14, 0, 0, 13);
    checkBank (4, 13, 4, 4, 4, 4);
    checkBank (4, 13, 6, 4, 0, 6);
}
