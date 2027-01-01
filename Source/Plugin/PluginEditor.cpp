#include "PluginEditor.h"

#include "../Audio/Bore/PlayingBore.h"

namespace
{
const juce::Colour background { 0xff171b1c }, surface { 0xff222829 }, recess { 0xff111718 };
const juce::Colour primary { 0xffeaf0ee }, secondary { 0xffa6b6b2 };
// Percent along the available pickup region. Chamber and Concert use
// normalized spacings for a nominal 600 mm instrument.
std::array<float, 2> micPair (int choice, Instruments::Source body)
{
    switch (choice)
    {
        case 2: return { 36, 64 };
        case 3: return { 8, 92 };
        case 4:
            if (body == Instruments::Source::jet) return { 0, 50 };
            return { 50, 100 };
        default: return { 0, 100 };
    }
}

const juce::Colour teal { 0xff63d4bc }, blue { 0xff77bfeb };

void drawPickup (juce::Graphics& g, int x, int y, const juce::String& label, juce::Colour colour)
{
    juce::Graphics::ScopedSaveState state (g);
    const juce::Rectangle<int> square (x - 7, y - 7, 14, 14);
    g.setColour (colour);
    g.fillRect (square);
    g.setColour (recess);
    g.setFont (juce::FontOptions (12.f, juce::Font::bold));
    g.drawText (label, square, juce::Justification::centred);
}

void drawPanel (juce::Graphics& g, juce::Rectangle<int> area, const juce::String& title)
{
    const auto bounds = area.toFloat().reduced (0.5f);
    g.setColour (surface);
    g.fillRoundedRectangle (bounds, 9.0f);
    g.setColour (juce::Colours::white.withAlpha (0.8f));
    g.drawRoundedRectangle (bounds, 9.0f, 1.0f);

    const juce::Font font { juce::FontOptions (18.0f, juce::Font::bold) };
    const int width = juce::GlyphArrangement::getStringWidthInt (font, title) + 16;
    const juce::Rectangle<int> heading (area.getX() + 14, area.getY() - 10, width, 20);
    g.setColour (background);
    g.fillRect (heading);
    g.setFont (font);
    g.setColour (blue);
    g.drawText (title, heading, juce::Justification::centred);
}
}

class LDSP_Horn2AudioProcessorEditor::ModeSwitch final : public juce::Component
{
    struct Segment final : juce::Button
    {
        Segment (const juce::String& label, juce::Colour colour)
            : juce::Button (label), accent (colour) {}

        void paintButton (juce::Graphics& g, bool hovered, bool down) override
        {
            const auto selected = getToggleState();
            const auto bounds = getLocalBounds().toFloat();
            g.setColour (selected ? accent : (hovered ? surface : recess));
            g.fillRoundedRectangle (bounds, 5.0f);
            if (selected || down)
            {
                g.setColour (primary.withAlpha (down ? 1.0f : 0.55f));
                g.drawRoundedRectangle (bounds.reduced (0.5f), 5.0f, 1.0f);
            }
            g.setColour (selected ? recess : (hovered ? primary : secondary));
            g.setFont (juce::FontOptions (19.0f, juce::Font::bold));
            g.drawText (getButtonText(), getLocalBounds(), juce::Justification::centred);
        }

        const juce::Colour accent;
    };

public:
    explicit ModeSwitch (LDSP_Horn2AudioProcessor& processor)
        : Component ("Excitation"), owner (processor)
    {
        setWantsKeyboardFocus (true);
        for (int index = 0; index < 3; ++index)
        {
            auto& segment = *choices[index];
            addAndMakeVisible (segment);
            segment.setTitle ("Excitation " + segment.getButtonText());
            segment.setRadioGroupId (1);
            segment.setWantsKeyboardFocus (false);
            segment.onClick = [this, index]
            {
                grabKeyboardFocus();
                select (index);
            };
        }
    }

    void refresh()
    {
        choices[owner.excitationIndex()]->setToggleState (true, juce::dontSendNotification);
    }

    bool keyPressed (const juce::KeyPress& key) override
    {
        if (key != juce::KeyPress::leftKey && key != juce::KeyPress::rightKey)
            return false;

        const int step = key == juce::KeyPress::leftKey ? -1 : 1;
        select (juce::jlimit (0, 2, owner.excitationIndex() + step));
        return true;
    }

    void focusGained (FocusChangeType) override { repaint(); }
    void focusLost (FocusChangeType) override   { repaint(); }

    void paint (juce::Graphics& g) override
    {
        const auto panel = getLocalBounds().toFloat().withTrimmedTop (12.0f).reduced (0.5f);
        g.setColour (surface);
        g.fillRoundedRectangle (panel, 9.0f);
        g.setColour (juce::Colours::white.withAlpha (0.8f));
        g.drawRoundedRectangle (panel, 9.0f, 1.0f);

        const auto font = juce::Font (juce::FontOptions (18.0f, juce::Font::bold));
        const auto width = juce::GlyphArrangement::getStringWidthInt (font, getName()) + 16;
        g.setColour (background);
        g.fillRect (14, 2, width, 20);
        g.setColour (teal);
        g.setFont (font);
        g.drawText (getName(), 14, 2, width, 20, juce::Justification::centred);

        const auto track = lip.getBounds().getUnion (jet.getBounds()).expanded (4).toFloat();
        g.setColour (recess);
        g.fillRoundedRectangle (track, 7.0f);
        if (hasKeyboardFocus (true))
        {
            g.setColour (primary);
            g.drawRoundedRectangle (track.expanded (1.0f), 8.0f, 2.0f);
        }
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (20, 0).withTrimmedTop (28).withHeight (30);
        const int width = area.getWidth() / 3;
        lip.setBounds (area.removeFromLeft (width));
        jet.setBounds (area.removeFromRight (width));
        reed.setBounds (area);
    }

private:
    void select (int index)
    {
        if (index != owner.excitationIndex())
            owner.setValue ("excitation", static_cast<float> (index));
    }

    LDSP_Horn2AudioProcessor& owner;
    Segment lip { "Lip", teal }, reed { "Reed", teal }, jet { "Air Jet", teal };
    Segment* choices[3] { &lip, &reed, &jet };
};

void LDSP_Horn2AudioProcessorEditor::FlatSlider::paint (juce::Graphics& g)
{
    // Match JUCE's drag geometry, including skew and the editable value box.
    const float left = getPositionOfValue (getMinimum());
    const float right = getPositionOfValue (getMaximum());
    const float x = getPositionOfValue (getValue());
    const float y = float (getHeight() / 2);
    const bool focus = isMouseOverOrDragging() || hasKeyboardFocus (true);
    g.setColour (juce::Colour (focus ? 0xff516163 : 0xff394547));
    g.fillRoundedRectangle (left, y - 2, right - left, 4, 2);
    g.setColour (findColour (trackColourId));
    if (x > left)
        g.fillRoundedRectangle (left, y - 2, x - left, 4, std::min (2.f, (x - left) * .5f));
    if (showMarker)
    {
        g.setColour (primary);
        g.fillRect (juce::roundToInt (x) - 3, getHeight() / 2 - 3, 6, 6);
    }
}

void LDSP_Horn2AudioProcessorEditor::RotaryDial::paint (juce::Graphics& g)
{
    const auto centre = getLocalBounds().toFloat().getCentre();
    const float radius = .5f * float (std::min (getWidth(), getHeight())) - 3.f;
    const auto start = juce::MathConstants<float>::pi * 1.25f;
    const auto sweep = juce::MathConstants<float>::pi * 1.5f;
    const auto angle = start + sweep * float (valueToProportionOfLength (getValue()));
    const auto arc = [&] (float from, float end, int colour)
    {
        juce::Path path;
        path.addCentredArc (centre.x, centre.y, radius, radius, 0, from, end, true);
        g.setColour (findColour (colour));
        g.strokePath (path, juce::PathStrokeType (2, juce::PathStrokeType::curved,
                                                    juce::PathStrokeType::rounded));
    };
    arc (start, start + sweep, rotarySliderOutlineColourId);
    const float zero = start + sweep * float (valueToProportionOfLength (0));
    if (std::abs (angle - zero) > 1e-6f) arc (std::min (zero, angle), std::max (zero, angle), rotarySliderFillColourId);
    const auto marker = centre.getPointOnCircumference (radius, angle).roundToInt();
    g.setColour (findColour (thumbColourId));
    g.fillRect (marker.x - 3, marker.y - 3, 6, 6);
    if (hasKeyboardFocus (true))
        g.drawEllipse (getLocalBounds().toFloat().reduced (8), 1.f);
}

// Paint the background in the overlay itself so the underlying selectors
// cannot cover it or receive clicks through the gaps between rows.
void LDSP_Horn2AudioProcessorEditor::Checklist::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat().reduced (0.5f);
    g.setColour (recess);
    g.fillRoundedRectangle (bounds, 9);
    g.setColour (blue);
    g.drawRoundedRectangle (bounds, 9, 1);
    g.setColour (primary);
    g.setFont (juce::FontOptions (15.0f, juce::Font::bold));
    g.drawText (getTitle(), 16, 8, 220, 22, juce::Justification::centredLeft);
    g.setColour (secondary);
    g.setFont (juce::FontOptions (13.0f));
    g.drawText ("Checked settings stay fixed", 16, 29, 220, 22, juce::Justification::centredLeft);
    g.setColour (juce::Colour (0xff343e3f));
    g.drawHorizontalLine (54, 16, 234);
}

void LDSP_Horn2AudioProcessorEditor::IconButton::paintButton (juce::Graphics& g, bool hover, bool down)
{
    const auto bounds = getLocalBounds().toFloat();
    g.setColour ((die ? blue : juce::Colour (0xff343e3f)).brighter (down ? 0.3f : hover ? 0.15f : 0.0f)
                 .withAlpha (isEnabled() ? 1.0f : 0.35f));
    g.fillRoundedRectangle (bounds, 5);
    if (hasKeyboardFocus (true))
    {
        g.setColour (primary);
        g.drawRoundedRectangle (bounds.reduced (1), 5, 2);
    }
    g.addTransform (juce::AffineTransform::rotation (die ? -0.21f : 0.0f)
                    .translated (bounds.getCentreX(), bounds.getCentreY()));
    if (die)
    {
        g.setColour (recess);
        g.fillRoundedRectangle (-10, -10, 20, 20, 4);
        g.setColour (blue);
        for (int i : { -5, 5 })
            for (int j : { -5, 5 }) g.fillEllipse (float (i)-2, float (j)-2, 4, 4);
        g.fillEllipse (-2.0f, -2.0f, 4, 4);
    }
    else
    {
        g.setColour (primary);
        for (float y : { -4.5f, 4.5f })
        {
            g.drawLine (-10, y, -8, y+2, 2);
            g.drawLine (-8, y+2, -4, y-3, 2);
            g.drawLine (0, y, 10, y, 2);
        }
    }
}

class LDSP_Horn2AudioProcessorEditor::CCBox final : public juce::Component
{
    struct StepButton final : juce::Button
    {
        StepButton (const juce::String& name, bool up) : Button (name), increase (up) {}

        void paintButton (juce::Graphics& g, bool hovered, bool down) override
        {
            if (hovered || down || hasKeyboardFocus (false))
            {
                g.setColour (teal.withAlpha (down ? 0.4f : 0.18f));
                g.fillRoundedRectangle (getLocalBounds().toFloat().reduced (1), 3);
            }
            const float y = increase ? 11.0f : 7.0f;
            g.setColour (teal);
            g.drawLine (10, y, 14, 18 - y, 1.8f);
            g.drawLine (14, 18 - y, 18, y, 1.8f);
        }

        const bool increase;
    };

    juce::Label number;
    StepButton up, down;
    int current = 0;
    juce::ParameterAttachment attachment;

    void display (int value)
    {
        current = value;
        number.setText (juce::String (current), juce::dontSendNotification);
    }

    void setNumber (int value)
    {
        const int next = juce::jlimit (0, 119, value);
        attachment.setValueAsCompleteGesture (float (next));
        display (next);
    }

public:
    CCBox (juce::RangedAudioParameter& parameter, const juce::String& title)
        : up ("Increase " + title, true), down ("Decrease " + title, false),
          attachment (parameter, [this] (float value) { display (juce::roundToInt (value)); })
    {
        number.setTitle (title);
        number.setEditable (false, true);
        number.setJustificationType (juce::Justification::centred);
        number.setFont (juce::FontOptions (17.0f, juce::Font::bold));
        number.setColour (juce::Label::textColourId, primary);
        number.setColour (juce::Label::backgroundWhenEditingColourId, recess);
        number.setColour (juce::Label::textWhenEditingColourId, primary);
        number.onEditorShow = [this]
        {
            auto* editor = number.getCurrentTextEditor();
            editor->setInputRestrictions (3, "0123456789");
            editor->setJustification (juce::Justification::centred);
            editor->selectAll();
        };
        number.onTextChange = [this]
        {
            const auto text = number.getText();
            setNumber (text.isEmpty() ? current : text.getIntValue());
        };
        up.onClick = [this] { setNumber (current + 1); };
        down.onClick = [this] { setNumber (current - 1); };
        addAndMakeVisible (number);
        addAndMakeVisible (up);
        addAndMakeVisible (down);
        number.setBounds (1, 1, 56, 34);
        up.setBounds (58, 0, 28, 18);
        down.setBounds (58, 18, 28, 18);
        attachment.sendInitialUpdate();
    }

    void paint (juce::Graphics& g) override
    {
        const auto bounds = getLocalBounds().toFloat().reduced (0.5f);
        g.setColour (recess);
        g.fillRoundedRectangle (bounds, 5);
        g.setColour (juce::Colour (0xff343e3f));
        g.drawVerticalLine (58, 1, 35);
        g.drawHorizontalLine (18, 58, 85);
        if (hasKeyboardFocus (true)) g.setColour (teal);
        g.drawRoundedRectangle (bounds, 5, 1);
    }

    void focusOfChildComponentChanged (FocusChangeType) override { repaint(); }

    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails& wheel) override
    {
        if (number.isBeingEdited()) return;
        if (wheel.deltaY > 0) setNumber (current + 1);
        if (wheel.deltaY < 0) setNumber (current - 1);
    }

    bool keyPressed (const juce::KeyPress& key) override
    {
        if (number.isBeingEdited()) return false;
        if (key == juce::KeyPress::upKey) setNumber (current + 1);
        else if (key == juce::KeyPress::downKey) setNumber (current - 1);
        else if (key == juce::KeyPress::returnKey && number.hasKeyboardFocus (false)) number.showEditor();
        else return false;
        return true;
    }
};

class LDSP_Horn2AudioProcessorEditor::PhysicsPanel final : public juce::Component
{
    using State = juce::AudioProcessorValueTreeState;
    LDSP_Horn2AudioProcessor& processor;
    juce::ComboBox method { "Bore method" };
    juce::TextButton reset { "Reset lips" }, close { "Done" };
    std::array<FlatSlider, LipParameters::count> sliders;
    std::unique_ptr<State::ComboBoxAttachment> methodAttachment;
    std::array<std::unique_ptr<State::SliderAttachment>, LipParameters::count> attachments;
    int map = -1, active = -1;

public:
    explicit PhysicsPanel (LDSP_Horn2AudioProcessor& p) : processor (p)
    {
        setName ("Advanced Physics");
        setOpaque (true);
        method.addItemList (p.parameters.getParameter ("boreMethod")->getAllValueStrings(), 1);
        method.setColour (juce::ComboBox::backgroundColourId, recess);
        method.setColour (juce::ComboBox::arrowColourId, blue);
        method.setBounds (362, 13, 132, 28);
        addAndMakeVisible (method);
        methodAttachment = std::make_unique<State::ComboBoxAttachment> (p.parameters, "boreMethod", method);
        reset.setBounds (506, 13, 90, 28);
        close.setBounds (606, 13, 64, 28);
        for (auto* button : { &reset, &close })
        {
            button->setColour (juce::TextButton::buttonColourId, juce::Colour (0xff343e3f));
            button->setColour (juce::TextButton::textColourOffId, primary);
            addAndMakeVisible (button);
        }
        reset.onClick = [this] { processor.resetLipSettings (processor.displayInstrument()); };
        close.onClick = [this] { setVisible (false); };
        for (std::size_t i = 0; i < sliders.size(); ++i)
        {
            auto& slider = sliders[i];
            const auto& control = LipParameters::controls[i];
            const bool coupling = i < Brass::bands;
            slider.showMarker = false;
            slider.setName (control.id);
            slider.setTitle (control.label);
            slider.setSliderStyle (juce::Slider::LinearHorizontal);
            slider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 68, 22);
            slider.setMouseCursor (juce::MouseCursor::LeftRightResizeCursor);
            slider.setWantsKeyboardFocus (true);
            slider.setColour (juce::Slider::trackColourId, coupling ? teal : blue);
            slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
            slider.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
            slider.setColour (juce::Slider::textBoxTextColourId, primary);
            slider.setBounds (150, 82 + 27 * int (i) + (coupling ? 0 : 32), 510, 27);
            addAndMakeVisible (slider);
            attachments[i] = std::make_unique<State::SliderAttachment> (p.parameters, control.id, slider);
        }
        refresh();
    }

    void refresh()
    {
        const int current = processor.displayInstrument();
        if (current != map)
        {
            map = current;
            const bool brass = Technique::slideMap (map) || Technique::valveMap (map);
            const auto values = LipParameters::defaults (map);
            setBounds (16, 198, 688, brass ? 427 : 88);
            reset.setVisible (brass);
            for (std::size_t i = 0; i < sliders.size(); ++i)
            {
                sliders[i].setVisible (brass);
                sliders[i].setDoubleClickReturnValue (true, values[i]);
            }
            repaint();
        }
        const auto note = Technique::lookup (map, processor.currentNote());
        const int band = note.playable ? note.harmonic : -1;
        if (band != active)
        {
            active = band;
            for (std::size_t i = 0; i < Brass::bands; ++i)
                sliders[i].setColour (juce::Slider::trackColourId,
                    int (i) + 2 == active ? juce::Colour (0xffefb36e) : teal);
            repaint();
        }
    }

    void paint (juce::Graphics& g) override
    {
        const auto bounds = getLocalBounds().toFloat().reduced (1);
        g.fillAll (background);

        g.setColour (blue);
        g.drawRoundedRectangle (bounds, 10, 1.5f);
        g.setFont (juce::FontOptions (18.f, juce::Font::bold));
        g.drawText ("Advanced Physics", 18, 12, 179, 30, juce::Justification::centredLeft);
        g.setColour (secondary);
        g.setFont (juce::FontOptions (14.f));
        g.drawText ("Bore method", 256, 12, 98, 30, juce::Justification::centredRight);
        if (!reset.isVisible())
        {
            g.drawText ("Select a brass key mapping to edit lip response.", 18, 47, 580, 26, juce::Justification::centredLeft);
            return;
        }
        g.setColour (surface);
        g.fillRoundedRectangle (16, 53, 656, 221, 8);
        g.fillRoundedRectangle (16, 282, 656, 132, 8);
        g.setColour (teal);
        g.setFont (juce::FontOptions (15.f, juce::Font::bold));
        g.drawText ("Lip coupling", 30, 57, 300, 24, juce::Justification::centredLeft);
        g.drawText (Instruments::name (map), 398, 57, 258, 24, juce::Justification::centredRight);
        g.setColour (blue);
        g.drawText ("Lip valve", 30, 285, 160, 24, juce::Justification::centredLeft);
        g.setFont (juce::FontOptions (14.f));
        for (std::size_t i = 0; i < sliders.size(); ++i)
        {
            const bool band = i < Brass::bands;
            const bool playing = band && int (i) + 2 == active;
            const auto label = band ? "Register " + juce::String (int (i) + 2)
                                    : juce::String (LipParameters::controls[i].label);
            g.setColour (playing ? juce::Colour (0xffefb36e) : primary);
            g.drawText (label, 30, sliders[i].getY(), 118, sliders[i].getHeight(),
                        juce::Justification::centredLeft);
        }
    }
};

class LDSP_Horn2AudioProcessorEditor::SpatializerWindow final : public juce::DocumentWindow
{
    struct Controls final : juce::Component
    {
        juce::ComboBox room { "Room" };
        FlatSlider mix;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> roomAttachment;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;

        explicit Controls (juce::AudioProcessorValueTreeState& state)
        {
            room.setTitle ("Room");
            room.addItemList (state.getParameter ("roomModel")->getAllValueStrings(), 1);
            room.setColour (juce::ComboBox::backgroundColourId, recess);
            room.setColour (juce::ComboBox::arrowColourId, blue);
            addAndMakeVisible (room);
            room.setBounds (30, 40, 300, 32);

            mix.setName ("Dry/wet");
            mix.setTitle ("Dry/wet");
            mix.setSliderStyle (juce::Slider::LinearHorizontal);
            mix.setTextBoxStyle (juce::Slider::TextBoxRight, false, 72, 28);
            mix.setTextValueSuffix (" %");
            mix.setColour (juce::Slider::trackColourId, juce::Colour (0xffb9a2f5));
            addAndMakeVisible (mix);
            mix.setBounds (100, 84, 230, 34);
            roomAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
                (state, "roomModel", room);
            mixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
                (state, "roomMix", mix);
        }

        void paint (juce::Graphics& g) override
        {
            g.fillAll (background);
            drawPanel (g, { 14, 22, 332, 112 }, "Room");
            g.setColour (primary);
            g.setFont (juce::FontOptions (16.0f, juce::Font::bold));
            g.drawText ("Dry/wet", 30, 84, 70, 34, juce::Justification::centredLeft);
            g.setColour (secondary);
            g.setFont (juce::FontOptions (15.0f));
            g.drawText ("powered by LDSP HybridReverb2", 0, 138, 360, 30, juce::Justification::centred);
        }
    };

    void closeButtonPressed() override { setVisible (false); }

public:
    explicit SpatializerWindow (LDSP_Horn2AudioProcessorEditor& owner)
        : DocumentWindow ("Spatializer", background, closeButton)
    {
        setTitleBarHeight (28);
        setContentOwned (new Controls (owner.horn.parameters), false);
        centreAroundComponent (&owner, 368, 212);
    }
};

class LDSP_Horn2AudioProcessorEditor::SegmentWindow final : public juce::DocumentWindow,
                                                          private juce::ListBoxModel
{
    struct Header final : juce::Component
    {
        Header() { setSize (620, 36); }
        void paint (juce::Graphics& g) override
        {
            g.fillAll (surface);
            g.setColour (blue);
            g.setFont (juce::FontOptions (16.0f, juce::Font::bold));
            g.drawText ("Segment", 4, 0, 80, getHeight(), juce::Justification::centred);
            g.drawText ("Length (mm)", 88, 0, 244, getHeight(), juce::Justification::centred);
            g.drawText ("Diameter (mm)", 344, 0, 244, getHeight(), juce::Justification::centred);
        }
    };

    struct Row final : juce::Component
    {
        Row (LDSP_Horn2AudioProcessor& processor, int index) : row (index)
        {
            setInterceptsMouseClicks (false, true);
            for (auto* slider : { &length, &diameter })
            {
                const bool isDiameter = slider == &diameter;
                slider->setTitle ("Segment " + juce::String (row + 1)
                                  + (isDiameter ? " diameter in mm" : " length in mm"));
                slider->setSliderStyle (juce::Slider::LinearHorizontal);
                slider->setTextBoxStyle (juce::Slider::TextBoxRight, false, 86, 28);
                slider->setRange (0.001, isDiameter ? 500.0 : Instruments::maxLengthMm, 0.001);
                slider->setSkewFactorFromMidPoint (isDiameter ? 18.0 : 50.0);
                slider->setNumDecimalPlacesToDisplay (3);
                slider->setScrollWheelEnabled (false);
                slider->setColour (juce::Slider::trackColourId, blue);
                slider->setColour (juce::Slider::textBoxTextColourId, primary);
                slider->setColour (juce::Slider::textBoxBackgroundColourId, surface);
                slider->setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff343e3f));
                slider->onValueChange = [&processor, index, isDiameter, slider]
                {
                    const auto accepted = processor.editSegment (index, isDiameter, slider->getValue());
                    slider->setValue (accepted, juce::dontSendNotification);
                };
                addAndMakeVisible (*slider);
            }
        }

        void resized() override
        {
            length.setBounds (88, 0, 244, getHeight());
            diameter.setBounds (344, 0, 244, getHeight());
        }

        void refresh (const Bore::Segment& segment)
        {
            // Preserve a pending text entry or drag across live model updates.
            const auto sync = [] (juce::Slider& slider, double value)
            {
                if (slider.getThumbBeingDragged() < 0
                    && !(slider.hasKeyboardFocus (true) && ! slider.hasKeyboardFocus (false)))
                    slider.setValue (value, juce::dontSendNotification);
            };
            sync (length, segment.length * 1000.0);
            sync (diameter, segment.radius * 2000.0);
        }

        const int row;
        FlatSlider length, diameter;
    };

    LDSP_Horn2AudioProcessor& processor;
    const std::vector<Bore::Segment>& rows;
    juce::ListBox list { "Bore segments" };

    int getNumRows() override { return static_cast<int> (rows.size()); }

    juce::Component* refreshComponentForRow (int index, bool, juce::Component* previous) override
    {
        std::unique_ptr<Row> controls (static_cast<Row*> (previous));
        if (! juce::isPositiveAndBelow (index, getNumRows())) return nullptr;
        if (! controls || controls->row != index)
            controls = std::make_unique<Row> (processor, index);
        controls->refresh (rows[static_cast<size_t> (index)]);
        return controls.release();
    }

    void paintListBoxItem (int row, juce::Graphics& g, int, int height, bool selected) override
    {
        if (! juce::isPositiveAndBelow (row, getNumRows())) return;
        g.fillAll (selected ? surface : (row % 2 ? background : recess));
        g.setColour (selected ? blue : primary);
        g.setFont (16.0f);
        g.drawText (juce::String (row + 1), 4, 0, 80, height, juce::Justification::centred);
    }

    juce::String getNameForRow (int row) override
    {
        if (! juce::isPositiveAndBelow (row, getNumRows())) return {};
        const auto& section = rows[static_cast<size_t> (row)];
        return "Segment " + juce::String (row + 1) + ", length " + juce::String (section.length * 1000, 3)
             + " mm, diameter " + juce::String (section.radius * 2000, 3) + " mm";
    }

    void closeButtonPressed() override { setVisible (false); }

public:
    explicit SegmentWindow (LDSP_Horn2AudioProcessorEditor& owner)
        : DocumentWindow ("Bore segments", background, closeButton), processor (owner.horn), rows (owner.segments)
    {
        list.setModel (this);
        list.setColour (juce::ListBox::backgroundColourId, recess);
        list.setHeaderComponent (std::make_unique<Header>());
        list.setRowHeight (42);
        setTitleBarHeight (28);
        setContentNonOwned (&list, false);
        centreAroundComponent (&owner, 620, 450);
    }

    ~SegmentWindow() override { clearContentComponent(); }

    void refresh()
    {
        list.updateContent();
        list.repaint();
    }
};

LDSP_Horn2AudioProcessorEditor::LDSP_Horn2AudioProcessorEditor (LDSP_Horn2AudioProcessor& p)
    : AudioProcessorEditor (&p),
      horn (p),
      excitation (std::make_unique<ModeSwitch> (p))
{
    addAndMakeVisible (*excitation);

    advanced.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff343e3f));
    advanced.setColour (juce::TextButton::textColourOffId, primary);
    advanced.onClick = [this]
    {
        if (!physics)
        {
            physics = std::make_unique<PhysicsPanel> (horn);
            addChildComponent (*physics);
        }
        checklist.setVisible (false);
        physics->refresh();
        physics->setVisible (!physics->isVisible());
        if (physics->isVisible()) physics->toFront (false);
    };
    addAndMakeVisible (advanced);
    details.setColour (juce::TextButton::buttonColourId, blue);
    details.setColour (juce::TextButton::textColourOffId, recess);
    details.onClick = [this]
    {
        if (! segmentWindow) segmentWindow = std::make_unique<SegmentWindow> (*this);
        segmentWindow->setVisible (true);
        segmentWindow->toFront (true);
    };
    addAndMakeVisible (details);

    spatializer.setColour (juce::TextButton::buttonColourId, juce::Colour (0xffb9a2f5));
    spatializer.setColour (juce::TextButton::textColourOffId, recess);
    spatializer.onClick = [this]
    {
        if (! spatializerWindow) spatializerWindow = std::make_unique<SpatializerWindow> (*this);
        spatializerWindow->setVisible (true);
        spatializerWindow->toFront (true);
    };
    addAndMakeVisible (spatializer);

    instrument.setTitle ("Instrument bore preset");
    instrument.setColour (juce::ComboBox::backgroundColourId, recess);
    instrument.setColour (juce::ComboBox::textColourId, primary);
    instrument.setColour (juce::ComboBox::arrowColourId, blue);
    instrument.setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff343e3f));
    instrument.setColour (juce::ComboBox::focusedOutlineColourId, blue);
    for (auto* box : { &pickup, &placement })
    {
        instrument.copyAllExplicitColoursTo (*box);
        addAndMakeVisible (*box);
    }
    pickup.setTitle ("Pickup method");
    placement.setTitle ("Mic placement");
    pickup.addItemList ({ "Stereo mic", "Mono mic" }, 1);
    placement.addItemList ({ "Instrument default", "Chamber", "Concert", "Soloist" }, 1);
    placement.onChange = [this]
    {
        if (const auto id = placement.getSelectedId())
        {
            const auto pair = micPair (id, horn.bodyType());
            horn.setValue ("micLeft", pair[0]);
            horn.setValue ("micRight", pair[1]);
        }
    };
    pickupAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
        (p.parameters, "pickup", pickup);
    for (std::size_t i = 0; i < mic.size(); ++i)
    {
        auto& slider = mic[i];
        slider.setName (i == 0 ? "Left mic position" : "Right mic position");
        slider.setSliderStyle (juce::Slider::LinearHorizontal);
        slider.right = i == 1;
        slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        slider.setWantsKeyboardFocus (true);
        slider.setMouseCursor (juce::MouseCursor::LeftRightResizeCursor);
        auto& value = micValues[i];
        value.setTitle (slider.getName() + " (%)");
        value.setEditable (false, true);
        value.setColour (juce::Label::textColourId, i == 0 ? teal : blue);
        value.setColour (juce::Label::backgroundWhenEditingColourId, recess);
        value.onTextChange = [this, i]
        {
            const auto text = micValues[i].getText().trimCharactersAtEnd ("% ").trim();
            if (text.isNotEmpty() && text.containsOnly ("0123456789."))
                horn.setValue (i == 0 ? "micLeft" : "micRight",
                               juce::jlimit (0.0f, 100.0f, text.getFloatValue()));
            updatePickup();
        };
        addAndMakeVisible (value);
        addAndMakeVisible (slider);
        micAttachments[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
            (p.parameters, i == 0 ? "micLeft" : "micRight", slider);
        slider.setTextValueSuffix (" %");
    }
    bodyType.setTitle ("Instrument type and end conditions");
    instrument.copyAllExplicitColoursTo (bodyType);
    bodyType.addItemList (LDSP_Horn2AudioProcessor::typeNames(), 1);
    addAndMakeVisible (bodyType);
    typeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
        (p.parameters, "bodyType", bodyType);
    // Menu order is independent of saved bank IDs. JUCE reserves zero.
    const auto addGroup = [this] (const char* title, std::initializer_list<int> ids)
    {
        instrument.addSectionHeading (title);
        for (int id : ids)
            instrument.addItem (Instruments::name (id), id + 1);
    };
    instrument.addItem (Instruments::name (0), 1);
    addGroup ("Concert Woodwind", { 10, 9, 44, 45, 6, 29, 11, 41, 4, 40, 46, 47, 42, 48, 12, 43, 5, 16, 17, 39 });
    addGroup ("Concert Brass", { 32, 34, 33, 21, 13, 35, 36, 23, 24, 14, 20, 30, 18, 19, 31, 37, 25, 22, 27, 28, 26, 15, 38 });
    addGroup ("Historical Instruments", { 1, 2, 3, 7, 8 });
    instrument.onChange = [this]
    {
        if (const int id = instrument.getSelectedId() - 1; id >= 0)
            horn.selectInstrument (id);
        triggerAsyncUpdate();
    };
    addAndMakeVisible (instrument);

    initialiseMarkers();
    segmentCount.setName ("Segments");
    segmentCount.setTitle ("Bore segments");
    segmentCount.setSliderStyle (juce::Slider::LinearHorizontal);
    segmentCount.setTextBoxStyle (juce::Slider::TextBoxRight, false, 52, 30);
    segmentCount.setColour (juce::Slider::trackColourId, blue);
    segmentCount.setColour (juce::Slider::textBoxTextColourId, primary);
    segmentCount.setColour (juce::Slider::textBoxBackgroundColourId, recess);
    segmentCount.setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff343e3f));
    segmentCount.setRange (1, 512, 1);
    segmentCount.setSkewFactorFromMidPoint (64);
    segmentCount.onValueChange = [this] { horn.setCount (juce::roundToInt (segmentCount.getValue())); };
    addAndMakeVisible (segmentCount);

    const juce::Colour amber (0xffefb36e);
    attenuation.setTitle ("Specific damping in dB");
    attenuation.setWantsKeyboardFocus (true);
    attenuation.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    attenuation.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    attenuation.setColour (juce::Slider::rotarySliderFillColourId, amber);
    attenuation.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff343e3f));
    attenuation.setColour (juce::Slider::thumbColourId, primary);
    lossLabel.setColour (juce::Label::textColourId, amber);
    lossLabel.setBorderSize (juce::BorderSize<int> (0));
    attenuation.onValueChange = [this]
    {
        lossLabel.setText (juce::String (attenuation.getValue(), 2) + " dB", juce::dontSendNotification);
    };
    lossAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
        (p.parameters, "attenuationDb", attenuation);
    attenuation.setDoubleClickReturnValue (true, 0);
    attenuation.onValueChange();
    addAndMakeVisible (attenuation);
    addAndMakeVisible (lossLabel);

    mouthpiece.setTitle ("Mouthpiece detune in cents");
    mouthpiece.setWantsKeyboardFocus (true);
    mouthpiece.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    mouthpiece.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    mouthpiece.setColour (juce::Slider::rotarySliderFillColourId, teal);
    mouthpiece.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff343e3f));
    mouthpiece.setColour (juce::Slider::thumbColourId, primary);
    tuningMode.setName ("Tuning mode");
    tuningMode.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff343e3f));
    tuningMode.onClick = [this]
    {
        const auto cents = Instruments::concertCents[horn.fingeringIndex()];
        if (cents != 0)
            horn.setValue ("mouthpieceCents", std::abs (mouthpiece.getValue() - cents) < .05 ? 0 : cents);
    };
    addChildComponent (tuningMode);
    mouthpiece.onValueChange = [this] { updateTuningMode(); repaint(); };
    tuningAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
        (p.parameters, "mouthpieceCents", mouthpiece);
    mouthpiece.setDoubleClickReturnValue (true, 0);
    addAndMakeVisible (mouthpiece);

    masterVolume.setTitle ("Master volume in dB");
    masterVolume.setWantsKeyboardFocus (true);
    masterVolume.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    masterVolume.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    masterVolume.setColour (juce::Slider::rotarySliderFillColourId, blue);
    masterVolume.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff343e3f));
    masterVolume.setColour (juce::Slider::thumbColourId, primary);
    masterVolume.onValueChange = [this] { repaint (542, 25, 57, 20); };
    masterAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
        (p.parameters, "masterDb", masterVolume);
    masterVolume.setDoubleClickReturnValue (true, 0);
    addAndMakeVisible (masterVolume);

    masterMute.setTitle ("Mute master output");
    masterMute.setClickingTogglesState (true);
    masterMute.setWantsKeyboardFocus (true);
    masterMute.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff343e3f));
    masterMute.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffff8f85));
    masterMute.setColour (juce::TextButton::textColourOffId, primary);
    masterMute.setColour (juce::TextButton::textColourOnId, recess);
    muteAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
        (p.parameters, "masterMute", masterMute);
    addAndMakeVisible (masterMute);

    randomize.onClick = [this]
    {
        rejected = !horn.randomize (false);
        repaint();
    };
    menu.onClick = [this] { showChecklist (!checklist.isVisible()); };
    addAndMakeVisible (menu);
    addChildComponent (checklist);
    checklist.setTitle ("Randomization locks");
    for (size_t i = 0; i < checks.size(); ++i)
    {
        auto& check = checks[i];
        checklist.addAndMakeVisible (check);
        check.setColour (juce::ToggleButton::tickColourId, teal);
        check.onClick = [this, i]
        {
            const int mask = int (horn.parameters.getRawParameterValue ("locks")->load());
            horn.setValue ("locks", float (mask ^ (1 << i)));
        };
    }
    // Attachments can fire before the state tree updates its raw values.
    // Refresh once after the complete parameter gesture.
    for (const auto* id : { "geometrySeed", "lengthSeed", "diameterSeed", "segmentCount",
                            "extendedCount", "totalLength", "locks", "instrument", "excitation",
                            "attenuationDb", "boreMethod", "bodyType", "inputMm", "outputMm" })
        listeners.push_back (std::make_unique<juce::ParameterAttachment> (*p.parameters.getParameter (id),
                             [this] (float) { triggerAsyncUpdate(); }));
    updateProfile();
    addAndMakeVisible (randomize);
    resetShape.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff343e3f));
    resetShape.setColour (juce::TextButton::textColourOffId, primary);
    resetShape.setTitle ("Reset bore geometry at the current segment count");
    resetShape.onClick = [this] { rejected = false; horn.randomize (true); repaint(); };
    addAndMakeVisible (resetShape);
    for (auto* id : { "pickup", "micLeft", "micRight" })
        listeners.push_back (std::make_unique<juce::ParameterAttachment> (*p.parameters.getParameter (id),
                             [this] (float) { triggerAsyncUpdate(); }));
    constexpr std::array ids { "expressionCC", "depthCC", "rateCC" };
    for (size_t i = 0; i < ccBoxes.size(); ++i)
    {
        auto& parameter = *horn.parameters.getParameter (ids[i]);
        ccBoxes[i] = std::make_unique<CCBox> (parameter, parameter.getName (64));
        addAndMakeVisible (*ccBoxes[i]);
    }
    setSize (720, 850);
    startTimerHz (30);
}

LDSP_Horn2AudioProcessorEditor::~LDSP_Horn2AudioProcessorEditor() = default;

static juce::String valveLabel (int id, unsigned mask)
{
    juce::String label;
    if (id == 20) { label = (mask & 8) ? "F " : "Bb "; mask &= 7; }
    if (id == 32) { label = (mask & 16) ? "A " : "Bb "; mask &= 15; }
    if (!mask) return label + "open";
    for (int i = 0; i < 5; ++i)
        if (mask & (1u << i)) label += juce::String (i + 1);
    return label;
}

void LDSP_Horn2AudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (background);
    drawProfile (g);
    drawKeyboard (g);

    drawPanel (g, { 368, 134, 332, 56 }, "Physics");
    drawPanel (g, { 20, 552, 680, 68 }, "Microphones");
    drawPanel (g, { 20, 644, 680, 68 }, "MIDI CC assignments");
    g.setColour (primary);
    g.setFont (juce::FontOptions (16.0f, juce::Font::bold));
    constexpr std::array ccLabels { "Expression", "Vibrato depth", "Vibrato rate" };
    for (size_t i = 0; i < ccLabels.size(); ++i)
        g.drawText (ccLabels[i], 40 + 220 * int (i), 663, 114, 36, juce::Justification::centredLeft);
    g.drawText ("Pickup method:", 40, 571, 120, 36, juce::Justification::centredLeft);
    g.drawText ("Mic placement:", 368, 571, 120, 36, juce::Justification::centredLeft);
    if (!placement.isVisible())
    {
        g.setColour (secondary);
        g.setFont (juce::FontOptions (16.0f));
        g.drawText (horn.bodyType() == Instruments::Source::lip ? "Fixed at bell" : "Fixed at outlet",
                    492, 571, 188, 36, juce::Justification::centredLeft);
    }

    g.setColour (primary);
    g.setFont (juce::FontOptions (15.0f, juce::Font::bold));
    g.drawText ("Specific damping", 388, 144, 120, 21, juce::Justification::centredLeft);
    juce::Path wave;
    wave.startNewSubPath (21, 29);
    for (auto point : { juce::Point<float> { 25, 29 }, { 29, 20 }, { 34, 38 }, { 39, 13 },
                        { 44, 35 }, { 48, 29 }, { 53, 29 } })
        wave.lineTo (point);
    g.setColour (teal);
    g.strokePath (wave, juce::PathStrokeType (2.5f, juce::PathStrokeType::curved));
    g.setColour (primary);
    g.setFont (juce::FontOptions (21.0f, juce::Font::bold));
    g.drawText ("TootYourOwnHorn", 65, 4, 187, 26, juce::Justification::centredLeft);
    g.setColour (secondary);
    g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
    g.drawText ("v" JucePlugin_VersionString, 65, 28, 187, 18, juce::Justification::centredLeft);
    g.setColour (blue);
    g.setFont (juce::FontOptions (16.0f, juce::Font::bold));
    g.drawText ("Preset", 20, 54, 220, 20, juce::Justification::centredLeft);
    g.drawText ("Instrument type", 480, 54, 220, 20, juce::Justification::centredLeft);
    const auto note = Technique::lookup (horn.fingeringIndex(), shownNote);
    if (note.playable && horn.fingeringIndex())
    {
        juce::String detail = "Breath " + juce::String (note.air, 2) + "x";
        if (note.position)
        {
            const auto state = horn.profile();
            const double rest = state.totalMm() - state.inputMm - state.outputMm;
            detail += "\nSlide travel " + juce::String (ModernSlides::uses (horn.fingeringIndex()) ? ModernSlides::travel (horn.fingeringIndex(), note) : rest * (note.lengthRatio - 1) / 2, 1) + " mm";
        }
        if (Technique::valveMap (horn.fingeringIndex()) || (note.position && note.valves))
        {
            detail += "\nValves ";
            detail += valveLabel (horn.fingeringIndex(), note.valves);
        }
        g.setColour (teal);
        g.setFont (juce::FontOptions (14.0f, juce::Font::bold));
        g.drawFittedText (detail, 255, 5, 134, 44, juce::Justification::centred, 2);
    }
    g.setColour (primary);
    g.setFont (juce::FontOptions (15.0f, juce::Font::bold));
    g.drawText ("Mouthpiece", 396, 7, 87, 20, juce::Justification::centredLeft);
    g.drawText ("Master", 542, 7, 57, 20, juce::Justification::centredLeft);
    g.setColour (teal);
    const auto cents = mouthpiece.getValue();
    g.drawText ((cents > 0 ? "+" : "") + juce::String (cents, 1) + " cents",
                396, 25, 87, 20, juce::Justification::centredLeft);
    g.setColour (blue);
    const auto db = masterVolume.getValue();
    g.drawFittedText ((db > 0 ? "+" : "") + juce::String (db, 1) + " dB",
                      542, 25, 57, 20, juce::Justification::centredLeft, 1);
}

void LDSP_Horn2AudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (20).withTrimmedTop (102).withHeight (68);
    excitation->setBounds (area.removeFromLeft ((area.getWidth() - 16) / 2));
    spatializer.setBounds (556, 538, 124, 28);
    pickup.setBounds (165, 571, 166, 36);
    placement.setBounds (492, 571, 188, 36);
    micValues[0].setBounds (64, 427, 64, 24);
    micValues[1].setBounds (146, 427, 68, 24);
    bodyType.setBounds (480, 75, 220, 32);
    for (size_t i = 0; i < ccBoxes.size(); ++i)
        ccBoxes[i]->setBounds (154 + 220 * int (i), 663, 86, 36);
    advanced.setBounds (577, 147, 108, 34);
    details.setBounds (356, 475, 132, 32);
    instrument.setBounds (20, 75, 450, 32);
    tuningMode.setBounds (323, 52, 147, 21);
    segmentCount.setBounds (134, 470, 212, 42);
    mouthpiece.setBounds (483, 1, 52, 52);
    masterVolume.setBounds (599, 1, 52, 52);
    masterMute.setBounds (654, 12, 46, 30);
    attenuation.setBounds (510, 136, 52, 52);
    lossLabel.setBounds (388, 162, 120, 21);
    menu.setBounds (564, 475, 42, 32);
    checklist.setBounds (356, 146, 250, 280);
    for (size_t i = 0; i < checks.size(); ++i)
        checks[i].setBounds (12, 51 + int (i)*31, 228, 30);
    randomize.setBounds (498, 475, 62, 32);
    resetShape.setBounds (614, 475, 68, 32);
}

void LDSP_Horn2AudioProcessorEditor::showChecklist (bool show)
{
    checklist.setVisible (show);
    if (show)
    {
        checklist.toFront (false);
        for (auto& check : checks)
            if (check.isEnabled())
            {
                check.grabKeyboardFocus();
                break;
            }
    }
    else menu.grabKeyboardFocus();
    repaint();
}

bool LDSP_Horn2AudioProcessorEditor::keyPressed (const juce::KeyPress& key)
{
    if (physics && physics->isVisible() && key == juce::KeyPress::escapeKey)
    {
        physics->setVisible (false);
        return true;
    }
    if (!checklist.isVisible()) return false;
    if (key == juce::KeyPress::escapeKey) { showChecklist (false); return true; }
    for (size_t i = 0; i < checks.size(); ++i)
    {
        if (!checks[i].hasKeyboardFocus (true)) continue;
        if (key == juce::KeyPress::spaceKey)
        {
            checks[i].triggerClick();
            return true;
        }
        if (key == juce::KeyPress::upKey || key == juce::KeyPress::downKey)
        {
            const auto step = key == juce::KeyPress::upKey ? checks.size() - 1 : 1;
            auto next = i;
            do { next = (next + step) % checks.size(); }
            while (next != i && !checks[next].isEnabled());
            checks[next].grabKeyboardFocus();
            return true;
        }
    }
    return false;
}

void LDSP_Horn2AudioProcessorEditor::timerCallback()
{
    if (physics && physics->isVisible()) physics->refresh();
    if (shownRevision != horn.editRevision() || shownMap != horn.fingeringIndex()) updateProfile();
    const auto current = horn.currentNote();
    const auto held = horn.heldNotes();
    if (shownNote != current || shownKeys != held)
    {
        shownNote = current;
        shownKeys = held;
        repaint();
    }
}

void LDSP_Horn2AudioProcessorEditor::updatePickup()
{
    const bool stereo = horn.parameters.getRawParameterValue ("pickup")->load() < 0.5f;
    for (auto& slider : mic) slider.setVisible (stereo);
    placement.setVisible (stereo);
    for (std::size_t i = 0; i < mic.size(); ++i)
    {
        micValues[i].setVisible (stereo);
        if (!micValues[i].isBeingEdited())
            micValues[i].setText (juce::String (mic[i].getValue(), 1) + "%", juce::dontSendNotification);
    }
    const auto left = horn.parameters.getRawParameterValue ("micLeft")->load();
    const auto right = horn.parameters.getRawParameterValue ("micRight")->load();
    for (int id = 1; id <= 4; ++id)
    {
        const auto pair = micPair (id, horn.bodyType());
        if (std::abs (left - pair[0]) < 0.05f && std::abs (right - pair[1]) < 0.05f)
        {
            placement.setSelectedId (id, juce::dontSendNotification);
            return;
        }
    }
    placement.setText ("Custom", juce::dontSendNotification);
}

void LDSP_Horn2AudioProcessorEditor::updateTuningMode()
{
    const auto cents = Instruments::concertCents[horn.fingeringIndex()];
    tuningMode.setVisible (cents != 0);
    if (cents == 0) return;
    const auto value = mouthpiece.getValue();
    const bool concert = std::abs (value - cents) < .05;
    tuningMode.setButtonText (concert ? "Concert tuning" : std::abs (value) < .05 ? "Original tuning" : "Manual tuning");
    tuningMode.setColour (juce::TextButton::textColourOffId, concert ? teal : primary);
    tuningMode.setTitle (concert ? "Switch to original tuning" : "Restore concert tuning");
    tuningMode.setTooltip (tuningMode.getTitle());
}

void LDSP_Horn2AudioProcessorEditor::updateProfile()
{
    const auto state = horn.profile();
    rejected = false;
    updatePickup();
    excitation->refresh();
    if (customizedSource)
        instrument.changeItemText (customizedSource + 1, Instruments::name (customizedSource));
    const int source = horn.displayInstrument();
    shownMap = state.fingering;
    updateTuningMode();
    customizedSource = source != shownMap ? source : 0;
    if (customizedSource)
    {
        const auto label = juce::String (Instruments::name (source)) + " (customized)";
        // Leave the choice unselected so clicking its own row reloads the preset.
        instrument.setText (label, juce::dontSendNotification);
        instrument.changeItemText (source + 1, label);
    }
    else
        instrument.setSelectedId (source + 1, juce::dontSendNotification);
    segmentCount.setValue (state.count, juce::dontSendNotification);
    shownRevision = state.revision;
    segments = horn.fullGeometry (state);
    if (segmentWindow) segmentWindow->refresh();
    updateMarkers (state);
    positionMarkers();
    const int locks = int (horn.parameters.getRawParameterValue ("locks")->load());
    const int mask = Profile::effective (locks);
    randomize.setEnabled (state.canRoll (locks));
    const char* names[] { "Segment count", "Segment lengths", "Bore diameters", "Specific damping",
                          "Total length", "Bore method", "Excitation" };
    for (size_t i = 0; i < checks.size(); ++i)
    {
        const bool dependent = (Profile::effective (locks & ~(1 << i)) & (1 << i)) != 0;
        checks[i].setButtonText (juce::String (names[i]) + (dependent ? " (profile locked)" : ""));
        checks[i].setEnabled (!dependent);
        checks[i].setToggleState ((mask & (1 << i)) != 0, juce::dontSendNotification);
    }
    repaint();
}

void LDSP_Horn2AudioProcessorEditor::drawKeyboard (juce::Graphics& g) const
{
    const int preset = horn.fingeringIndex();
    const auto map = Technique::mapFor (preset);
    const auto name = [] (int n) { return juce::MidiMessage::getMidiNoteName (n, true, true, 4); };
    auto title = "MIDI range    " + name (map.lowest) + " to " + name (map.highest)
               + "    (" + juce::String (map.lowest) + "-" + juce::String (map.highest) + ")";
    int count = 0;
    constexpr int first = 21, last = 108;
    std::array<bool, last - first + 1> playable {};
    for (int n = first; n <= last; ++n)
    {
        const bool valid = Technique::lookup (preset, n).playable;
        playable[std::size_t (n - first)] = valid;
        if (valid) ++count;
    }
    if (preset && count < map.highest - map.lowest + 1)
        title += "    " + juce::String (count) + " playable keys";
    drawPanel (g, { 20, 736, 680, 98 }, title);

    g.setFont (juce::FontOptions (15.f, juce::Font::bold));
    g.setColour (blue);
    g.drawText ("Note velocity", 36, 801, 110, 28, juce::Justification::centredLeft);
    g.setColour (primary);
    g.setFont (juce::FontOptions (15.f));
    g.drawText ("Controls breath attack. Low velocity builds slowly. High velocity starts fast.",
                146, 801, 538, 28, juce::Justification::centredLeft);

    // Draw the 52 naturals first. Accidentals sit across the joins.
    constexpr float width = 650.0f / 52;
    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
    for (bool black : { false, true })
    {
        int white = 0;
        for (int n = first; n <= last; ++n)
        {
            const bool sharp = juce::MidiMessage::isMidiNoteBlack (n);
            const float x = 35.0f + width * float (white);
            if (!sharp) ++white;
            if (sharp != black) continue;

            const bool valid = playable[std::size_t (n - first)];
            const bool held = (shownKeys[std::size_t (n / 64)] & (std::uint64_t { 1 } << (n % 64))) != 0;
            auto colour = black ? juce::Colour (0xff303030) : juce::Colour (0xff929292);
            if (valid) colour = black ? juce::Colour (0xff258a96) : teal;
            if (valid && held) colour = juce::Colour (0xffff9138);
            const juce::Rectangle<float> key (black ? x - 4 : x, 752, black ? 8 : width, black ? 27 : 44);
            g.setColour (colour);
            g.fillRoundedRectangle (key, 1.5f);
            g.setColour (recess);
            g.drawRoundedRectangle (key, 1.5f, 1.0f);
            if (n % 12 == 0)
                g.drawText (name (n), key.withTrimmedTop (28), juce::Justification::centred);
        }
    }
}

void LDSP_Horn2AudioProcessorEditor::drawProfile (juce::Graphics& g) const
{
    drawPanel (g, { 20, 222, 680, 302 }, "Bore profile");
    g.setColour (recess);
    g.fillRoundedRectangle (36, 244, 648, 210, 7);

    g.setColour (primary);
    g.setFont (juce::FontOptions (17.0f, juce::Font::bold));
    g.drawText ("Segments", 40, 470, 94, 42, juce::Justification::centredLeft);

    const int preset = horn.fingeringIndex();
    const auto note = Technique::lookup (preset, shownNote);
    double length = 0.0, radius = 0.0;
    for (const auto& section : segments)
    {
        if (! (section.length > 0.0 && section.radius > 0.0))
            return;
        length += section.length;
        radius = std::max (radius, section.radius);
    }
    if (segments.empty() || ! std::isfinite (length) || ! std::isfinite (radius))
        return;

    // A fixed horizontal scale keeps the entire marker travel usable, even
    // for a short, wide pipe. Cap radial magnification to fit between tracks.
    const double rest = length - (inputMarker.getValue() + outputMarker.getValue()) * 0.001;
    const double extension = rest * (note.lengthRatio - 1.0);
    const auto moving = PlayingBore::variableSection (preset, segments.size());
    const auto pressed = juce::Colour (0xffff9138);
    const bool variable = note.playable && (Technique::slideMap (preset) || Technique::valveMap (preset));
    const bool pairedSlide = Technique::slideMap (preset)
                          && inputMarker.getValue() < 1e-6 && outputMarker.getValue() < 1e-6
                          && AcousticGeometry::matchesBody (segments, preset);
    const bool ports = Technique::valveMap (preset)
                    && inputMarker.getValue() < 1e-6 && outputMarker.getValue() < 1e-6
                    && AcousticGeometry::matchesBody (segments, preset);
    std::array<juce::Rectangle<float>, 3> activeSections;
    const double sounding = Flute::uses (preset)
        ? rest + (horn.profile().type == Instruments::Source::jet && AcousticGeometry::matchesBody (horn.profile().activeGeometry(), preset)
                  ? Flute::inlet (preset).depth * .001 : 0.)
        : rest;
    const double delta = PlayingBore::mouthpieceDelta (sounding + extension, mouthpiece.getValue());
    double remaining = delta;
    double skip = inputMarker.getValue() * 0.001;
    auto playingLength = [&] (const Bore::Segment& s)
    {
        const auto index = std::size_t (&s - segments.data());
        const bool extends = index == moving || (pairedSlide && index == moving + 2);
        const double rotor = pairedSlide && ModernSlides::uses (preset)
                           ? ModernSlides::loop (preset, note.valves) * .001 : 0.;
        const double added = ports ? rest * Technique::valveExtension (preset, note.valves, int (index) - 5)
                                   : extends ? (extension - rotor) / (pairedSlide ? 2 : 1) : index == moving + 3 ? rotor : 0.;
        // The editor reduction groups additional circuits at the last port.
        double base = s.length + added;
        if (ports && index == 7)
            for (int v = 3; v < ConcertValves::ports (preset); ++v)
                base += rest * Technique::valveExtension (preset, note.valves, v);
        if (ports && index < 4) return base;
        if (pairedSlide && index < moving) return base;
        if (std::abs (remaining) < 1e-12) return base;
        const double beforeInlet = std::min (skip, base);
        skip -= beforeInlet;
        if (beforeInlet >= base) return base;
        return beforeInlet + PlayingBore::adjustedLength (base - beforeInlet, remaining);
    };
    length += extension + delta;
    const auto scale = 600.0 / length;
    const auto radialScale = std::min (scale, 41.0 / radius);
    constexpr float inlet = 60, centre = 338;
    double distance = 0.0;
    float x = inlet;
    juce::Path walls;
    const auto dense = segments.size() > 8;
    for (const auto& section : segments)
    {
        distance += playingLength (section);
        const auto end = inlet + static_cast<float> (distance * scale);
        const auto r = static_cast<float> (section.radius * radialScale);
        const auto width = end - x;
        if (ports)
        {
            const auto port = int (&section - segments.data()) - 5;
            if (port >= 0 && port < 3 && (!note.valves || (port == 2 && note.valves >= 8) || (note.valves & (1u << port))))
                activeSections[std::size_t (port)] = { x, centre - r, width, 2 * r };
        }
        else if (variable && &section == &segments[moving])
            activeSections[0] = { x, centre - r, width, 2 * r };
        if (variable && pairedSlide && &section == &segments[moving + 2])
            activeSections[1] = { x, centre - r, width, 2 * r };
        if (&section == &segments.front())
            walls.startNewSubPath (x, centre - r);
        else
            walls.lineTo (x, centre - r);
        walls.lineTo (end, centre - r);

        g.setColour (blue.withAlpha (0.18f));
        g.fillRect (x, centre - r, width, 2 * r);
        if (x > inlet)
        {
            g.setColour (blue.withAlpha (dense ? 0.32f : 0.45f));
            g.drawLine (x, centre - r, x, centre + r, std::min (1.0f, width * 0.4f));
        }
        x = end;
    }

    g.setColour (blue);
    const juce::PathStrokeType stroke (dense ? 1.5f : 3.0f, juce::PathStrokeType::curved);
    g.strokePath (walls, stroke);
    g.strokePath (walls, stroke, juce::AffineTransform::scale (1, -1, 0, centre));

    for (const auto& activeSection : activeSections)
    {
        if (activeSection.isEmpty()) continue;
        // First position and open valves still identify the movable section.
        if (extension > 0)
        {
            g.setColour (pressed.withAlpha (0.48f));
            g.fillRect (activeSection);
        }
        g.setColour (pressed);
        g.drawRect (activeSection.expanded (1.0f), 2.0f);
    }

    const auto mm = [] (double value)
    {
        auto number = juce::String (value, 2).trimCharactersAtEnd ("0").trimCharactersAtEnd (".");
        return number + " mm";
    };
    g.setFont (juce::FontOptions (15.0f, juce::Font::bold));
    g.setColour (primary);
    g.drawText ("Total " + mm (length * 1000.0), 254, 248, 212, 22, juce::Justification::centred);
    g.setColour (juce::Colour (0xff343e3f));
    g.drawLine (inlet, 282, 660, 282);
    using Instruments::Source;
    const auto body = horn.bodyType();
    if (!outputMarker.isVisible())
    {
        juce::String outlet = "By fingering";
        if (note.playable)
        {
            const auto first = ToneHoles::firstOpen (preset, note.openMask);
            if (first < Technique::holeCount (preset))
                outlet = "Hole " + juce::String (preset == 4 ? 24 - first : first + 1);
            else
                outlet = body == Source::stopped ? "Closed" : body == Source::jet ? "Foot" : "Bell";
        }
        g.setColour (juce::Colour (0xffefb36e));
        g.drawText ("Pressure out: " + outlet, 462, 248, 206, 22, juce::Justification::centredRight);
    }
    for (const auto* marker : { &inputMarker, &outputMarker })
    {
        if (!marker->isVisible()) continue;
        const bool out = marker->output;
        const auto colour = out ? blue : teal;
        g.setColour (colour);
        g.drawText ((out ? "Pressure out " : "Pressure in ") + mm (marker->getValue()),
                    out ? 462 : 52, 248, 206, 22,
                    out ? juce::Justification::centredRight : juce::Justification::centredLeft);
        const auto y = float (marker->getBounds().getCentreY());
        const auto px = marker->markerX();
        g.drawLine (out ? 660.0f : inlet, 282, px, 282, 1.5f);
        g.drawLine (px, y, px, centre, 1.5f);
    }
    if (body == Source::stopped)
    {
        g.setColour (juce::Colour (0xffefb36e));
        const auto h = float (segments.back().radius * radialScale);
        g.fillRect (outputMarker.markerX() - 2, centre - h - 2, 5.0f, 2 * h + 4);
        g.drawText ("Stopped", int (outputMarker.markerX()) - 40, 358, 78, 20, juce::Justification::centred);
    }
    else if (body != Source::manual)
    {
        const bool cork = body == Source::jet;
        const float inputX = inputMarker.markerX();
        const float boundary = cork ? inlet : inputX;
        float r = 0, edge = inlet;
        for (const auto& section : segments)
        {
            r = float (section.radius * radialScale);
            edge += float (playingLength (section) * scale);
            if (edge >= inputX) break;
        }
        const auto amber = juce::Colour (0xffefb36e);
        g.setColour (amber);
        if (cork)
        {
            const auto head = float (segments.front().radius * radialScale);
            g.fillRoundedRectangle (inlet - 5, centre - head - 2, 6, 2 * head + 4, 1.5f);
            g.setColour (recess);
            g.fillEllipse (inputX - 6, centre - r - 3, 12, 6);
            g.setColour (teal);
            g.drawEllipse (inputX - 6, centre - r - 3, 12, 6, 1.5f);
        }
        else
        {
            // The lip or reed behaves as a high-impedance valve, not a plug.
            const auto h = std::max (r, 5.0f);
            for (float dx : { -4.f, 4.f })
            {
                g.drawLine (boundary + dx, centre - h, boundary, centre, 2.5f);
                g.drawLine (boundary, centre, boundary + dx, centre + h, 2.5f);
            }
        }
        g.setColour (amber);
        g.setFont (juce::FontOptions (14.0f, juce::Font::bold));
        g.drawText (cork ? "Cork" : body == Source::reed ? "Reed valve" : "Lip valve",
                    std::min (int (boundary) - 4, 582), 360, 92, 18, juce::Justification::centredLeft);

    }

    g.setColour (juce::Colour (0xff465455));
    g.drawLine (float (pickupRange.getStart()), 393, float (pickupRange.getEnd()), 393, 2);
    g.setFont (juce::FontOptions (15.0f, juce::Font::bold));
    if (mic[0].isVisible())
    {
        g.setColour (teal);
        g.drawText ("L", 52, 427, 14, 24, juce::Justification::centredLeft);
        g.setColour (blue);
        g.drawText ("R", 134, 427, 14, 24, juce::Justification::centredLeft);
    }
    else
    {
        const auto end = pickupRange.getEnd();
        drawPickup (g, end, 393, "M", blue);
        g.setColour (blue);
        g.drawText (body == Source::lip ? "Mono at bell" : "Mono at outlet",
                    52, 427, 158, 24, juce::Justification::centredLeft);
    }
    const bool showKey = shownNote >= 0 && note.playable && !rejected;
    if (showKey)
    {
        const auto key = juce::MidiMessage::getMidiNoteName (shownNote, true, true, 4)
                       + " (" + juce::String (shownNote) + ")";
        g.setColour (pressed);
        g.drawText (key, 580, 427, 88, 24, juce::Justification::centredRight);
    }
    if (preset && !rejected)
    {
        const auto map = Technique::mapFor (preset);

        juce::String info = "MIDI " + juce::String (map.lowest) + "-" + juce::String (map.highest);
        if (map.holes && showKey)
            info = "Partial " + juce::String (note.harmonic);
        else if (shownNote >= 0)
        {
            if (!note.playable) info += "   |   " + juce::String (shownNote) + " muted";
            else
            {
                info += "   |   Partial " + juce::String (note.harmonic);
                if (note.position) info += "   Slide " + juce::String (note.position);
            }
        }
        if ((preset == 9 || preset == 10 || Flute::low (preset)) && showKey)
        {
            const auto written = shownNote - Technique::mapFor (preset).lowest + (preset == 10 ? 62 : 60);
            if (written == 74 || written == 75 || written == 86)
                info = "C# pad vent   |   " + info;
            else if (written >= 86)
                info = "Upper register   |   " + info;
            else if (written >= 76)
                info = "Overblown   |   " + info;
        }
        if (Flute::historical (preset) && showKey)
        {
            const auto action = preset == 1 ? (note.halfMask ? "Half-hole" : "Six holes")
                                           : (note.openMask & 64u ? "Foot key open" : "Foot key closed");
            info = juce::String (action) + "   |   Register " + juce::String (note.jetGroup + 1);
        }
        if (DoubleReed::uses (preset) && showKey)
        {
            const auto vents = note.openMask & DoubleReed::registers (preset);
            const juce::String action = note.halfMask ? "Half-hole"
                : (preset == 12 || preset == 43) ? (vents & 2u ? "Flick" : vents ? "Whisper open" : "Whisper closed")
                : vents == 1 ? "Second octave vent" : vents == 2 ? "First octave vent" : "Vents closed";
            info = action + "   |   " + info;
        }
        if ((Technique::valveMap (preset) || (note.position && note.valves)) && note.playable)
        {
            info += "   |   Valves ";
            info += valveLabel (preset, note.valves);
        }
        g.setColour (secondary);
        g.drawText (info, 216, 427, showKey ? 364 : 452, 24, juce::Justification::centredRight);
        const auto holeX = [&] (int hole)
        {
            const float left = inputMarker.markerX();
            const auto distanceToHole = rest * ToneHoles::fraction (preset, hole) + delta;
            return left + (outputMarker.markerX() - left) * float (distanceToHole / (rest + delta));
        };
        if (map.holes && note.playable && (note.openMask || body != Source::stopped))
        {
            // Display the vent itself. Chimney and fork corrections extend
            // the acoustic length without moving the physical opening.
            const auto front = ToneHoles::firstOpen (preset, note.openMask);
            const float vent = front < map.holes ? holeX (front)
                                             : outputMarker.markerX();
            g.setColour (juce::Colour (0xffefb36e));
            g.drawLine (vent, centre - 24, vent, centre - 10, 2);
            g.fillEllipse (vent - 3, centre - 12, 6, 6);
        }
        for (int hole = 0; hole < map.holes; ++hole)
        {
            const auto bit = 1u << hole;
            const float hx = holeX (hole);
            const bool halfOpen = note.playable && (note.halfMask & bit);
            const bool fullyOpen = note.playable && (note.openMask & bit) && !halfOpen;
            float hy = centre;
            if (DoubleReed::uses (preset) && (bit & DoubleReed::registers (preset))) hy += 10;
            if (preset == 5)
            {
                if (bit == Soprano::body) hy -= 10;
                if (bit == Soprano::neck)
                {
                    const auto vents = note.openMask & Soprano::registers;
                    g.setColour (vents ? teal : secondary);
                    g.drawText (vents == Soprano::neck ? "Neck vent" : vents ? "Body vent" : "Vents closed",
                                juce::roundToInt (hx) - 48, juce::roundToInt (centre) + 13,
                                96, 20, juce::Justification::centred);
                }
            }
            if (preset == 4)
            {
                // Stagger adjacent key drillings without moving their axial stations.
                if (hole == 7 || hole == 11 || hole == 17) hy += 10;
                if (hole == 12) hy -= 10;
                if (hole == 0)
                {
                    g.setColour (fullyOpen ? teal : secondary);
                    g.drawText (fullyOpen ? "Register open" : "Register closed",
                                juce::roundToInt (hx) - 61, juce::roundToInt (centre) + 13,
                                122, 20, juce::Justification::centred);
                }
            }
            g.setColour (fullyOpen ? teal : recess);
            g.fillEllipse (hx - 4, hy - 4, 8, 8);
            g.setColour (teal);
            if (halfOpen) g.fillRect (hx - 1, hy - 4, 2.0f, 8.0f);
            g.drawEllipse (hx - 4, hy - 4, 8, 8, 1.4f);
        }
    }
    if (rejected)
    {
        g.setColour (primary);
        g.drawText ("Roll rejected. Previous settings retained.", 218, 427, 450, 24,
                    juce::Justification::centredRight);
    }
}

void LDSP_Horn2AudioProcessorEditor::positionMarkers()
{
    const auto start = inputMarker.markerX();
    const auto width = outputMarker.markerX() - start;
    // Stagger coincident handles so either remains independently draggable.
    outputMarker.setTopLeftPosition (48, width < 24 ? 292 : 270);
    // Mounts are fixed on the reference body, even when a vent opens.
    const auto span = width;
    const int first = juce::roundToInt (start + span * Instruments::pickupFraction (horn.bodyType(), 0));
    const int last = juce::roundToInt (start + span);
    pickupRange = { first, last };
    const int pixels = std::max (1, last - first);
    const bool stacked = std::abs (mic[0].getValue() - mic[1].getValue()) * pixels < 2400;
    for (auto& slider : mic)
        slider.setBounds (first - 12, slider.right && stacked ? 403 : 381, pixels + 24, 24);
}

void LDSP_Horn2AudioProcessorEditor::MicMarker::paint (juce::Graphics& g)
{
    drawPickup (g, juce::roundToInt (getPositionOfValue (getValue())), 12, right ? "R" : "L",
                hasKeyboardFocus (true) ? primary : right ? blue : teal);
}

bool LDSP_Horn2AudioProcessorEditor::MicMarker::keyPressed (const juce::KeyPress& key)
{
    if (key.getKeyCode() != juce::KeyPress::leftKey && key.getKeyCode() != juce::KeyPress::rightKey)
        return Slider::keyPressed (key);
    const double step = key.getModifiers().isShiftDown() ? 0.1 : 1.0;
    setValue (getValue() + (key.getKeyCode() == juce::KeyPress::rightKey ? step : -step),
              juce::sendNotificationSync);
    return true;
}

void LDSP_Horn2AudioProcessorEditor::initialiseMarkers()
{
    for (auto* marker : { &inputMarker, &outputMarker })
    {
        const auto* id = marker->output ? "outputMm" : "inputMm";
        auto* param = horn.parameters.getParameter (id);
        marker->setTitle (marker->output ? "Pressure out distance from right end" : "Pressure in distance from left end");
        marker->setSliderStyle (juce::Slider::LinearHorizontal);
        marker->setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        marker->setTextValueSuffix (" mm");
        marker->setMouseCursor (juce::MouseCursor::LeftRightResizeCursor);
        marker->setWantsKeyboardFocus (true);
        marker->setDoubleClickReturnValue (true, 0);
        marker->setBounds (48, 270, 624, 24);
        marker->onDragStart = [marker, param] { marker->dragging = true; param->beginChangeGesture(); };
        marker->onDragEnd = [marker, param] { marker->dragging = false; param->endChangeGesture(); };
        marker->onValueChange = [this, marker, param, id]
        {
            const float value = float (std::min (marker->getValue(), marker->limit));
            if (marker->dragging)
                param->setValueNotifyingHost (param->convertTo0to1 (value));
            else
                horn.setValue (id, value);
            repaint();
        };
        addAndMakeVisible (*marker);
    }
}

void LDSP_Horn2AudioProcessorEditor::updateMarkers (const Profile& state)
{
    outputMarker.setVisible (Technique::holeCount (state.fingering) == 0);
    const auto total = state.totalMm();
    for (auto* marker : { &inputMarker, &outputMarker })
    {
        const double other = marker->output ? state.inputMm : state.outputMm;
        marker->limit = std::max (0.0, total - other - 1.0);
        marker->setRange (0.0, total, 0.01);
        marker->setValue (marker->output ? state.outputMm : state.inputMm, juce::dontSendNotification);
    }
}

double LDSP_Horn2AudioProcessorEditor::PortMarker::proportionOfLengthToValue (double position)
{
    return Slider::proportionOfLengthToValue (output ? 1.0 - position : position);
}

double LDSP_Horn2AudioProcessorEditor::PortMarker::valueToProportionOfLength (double value)
{
    const double position = Slider::valueToProportionOfLength (value);
    return output ? 1.0 - position : position;
}

bool LDSP_Horn2AudioProcessorEditor::PortMarker::keyPressed (const juce::KeyPress& key)
{
    const bool right = key.getKeyCode() == juce::KeyPress::rightKey;
    if (! right && key.getKeyCode() != juce::KeyPress::leftKey)
        return Slider::keyPressed (key);
    const double step = key.getModifiers().isShiftDown() ? 0.01 : 1.0;
    setValue (std::clamp (getValue() + (right != output ? step : -step), 0.0, limit),
              juce::sendNotificationSync);
    return true;
}

void LDSP_Horn2AudioProcessorEditor::PortMarker::paint (juce::Graphics& g)
{
    const float px = getPositionOfValue (getValue());
    g.setColour (hasKeyboardFocus (true) ? primary : output ? blue : teal);
    g.fillRect (juce::roundToInt (px) - 4, 8, 8, 8);
}
