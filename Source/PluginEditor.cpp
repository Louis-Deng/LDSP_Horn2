#include "PluginEditor.h"

namespace
{
const juce::Colour background { 0xff171b1c }, surface { 0xff222829 }, recess { 0xff111718 };
const juce::Colour primary { 0xffeaf0ee }, secondary { 0xffa6b6b2 };
const juce::Colour teal { 0xff63d4bc }, blue { 0xff77bfeb };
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
    ModeSwitch (juce::RangedAudioParameter& param, const juce::String& heading, juce::Colour colour)
        : Component (heading), accent (colour),
          left (param.getText (0.0f, 32), colour), right (param.getText (1.0f, 32), colour),
          attachment (param, [this] (float value)
          {
              (value < 0.5f ? left : right).setToggleState (true, juce::dontSendNotification);
              if (auto* parent = getParentComponent()) parent->repaint();
          })
    {
        setWantsKeyboardFocus (true);
        for (auto* segment : { &left, &right })
        {
            addAndMakeVisible (*segment);
            segment->setTitle (heading + " " + segment->getButtonText());
            segment->setRadioGroupId (1);
            segment->setWantsKeyboardFocus (false);
            segment->onClick = [this, segment]
            {
                grabKeyboardFocus();
                attachment.setValueAsCompleteGesture (segment == &left ? 0.0f : 1.0f);
            };
        }
        attachment.sendInitialUpdate();
    }

    bool isRight() const noexcept { return right.getToggleState(); }

    bool keyPressed (const juce::KeyPress& key) override
    {
        if (key != juce::KeyPress::leftKey && key != juce::KeyPress::rightKey)
            return false;

        attachment.setValueAsCompleteGesture (key == juce::KeyPress::leftKey ? 0.0f : 1.0f);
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
        g.setColour (accent);
        g.setFont (font);
        g.drawText (getName(), 14, 2, width, 20, juce::Justification::centred);

        const auto track = left.getBounds().getUnion (right.getBounds()).expanded (4).toFloat();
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
        auto area = getLocalBounds().reduced (20, 0).withTrimmedTop (42).withHeight (48);
        left.setBounds (area.removeFromLeft (area.getWidth() / 2));
        right.setBounds (area);
    }

private:
    const juce::Colour accent;
    Segment left, right;
    juce::ParameterAttachment attachment;
};

LDSP_Horn2AudioProcessorEditor::LDSP_Horn2AudioProcessorEditor (LDSP_Horn2AudioProcessor& p)
    : AudioProcessorEditor (&p),
      seedAttachment (*p.parameters.getParameter ("geometrySeed"), [this] (float seed)
      {
          geometrySeed = juce::roundToInt (seed);
          updateProfile();
      }),
      excitation (std::make_unique<ModeSwitch> (*p.parameters.getParameter ("excitation"), "Excitation", teal)),
      bore (std::make_unique<ModeSwitch> (*p.parameters.getParameter ("boreMethod"), "Bore method", blue))
{
    addAndMakeVisible (*excitation);
    addAndMakeVisible (*bore);

    segmentCount.setName ("Segments");
    segmentCount.setTitle ("Bore segments");
    segmentCount.setSliderStyle (juce::Slider::LinearHorizontal);
    segmentCount.setTextBoxStyle (juce::Slider::TextBoxRight, false, 52, 30);
    segmentCount.setColour (juce::Slider::thumbColourId, blue);
    segmentCount.setColour (juce::Slider::trackColourId, blue);
    segmentCount.setColour (juce::Slider::backgroundColourId, juce::Colour (0xff343e3f));
    segmentCount.setColour (juce::Slider::textBoxTextColourId, primary);
    segmentCount.setColour (juce::Slider::textBoxBackgroundColourId, recess);
    segmentCount.setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff343e3f));
    segmentAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
        (p.parameters, "segmentCount", segmentCount);
    segmentCount.onValueChange = [this] { updateProfile(); };
    seedAttachment.sendInitialUpdate();
    addAndMakeVisible (segmentCount);

    randomize.setColour (juce::TextButton::buttonColourId, blue);
    randomize.setColour (juce::TextButton::textColourOffId, recess);
    randomize.setTitle ("Randomize bore lengths and radii");
    randomize.onClick = [this]
    {
        const auto offset = 1 + juce::Random::getSystemRandom().nextInt (65535);
        seedAttachment.setValueAsCompleteGesture (static_cast<float> ((geometrySeed + offset) % 65536));
    };
    addAndMakeVisible (randomize);
    resetShape.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff343e3f));
    resetShape.setColour (juce::TextButton::textColourOffId, primary);
    resetShape.setTitle ("Reset bore geometry at the current segment count");
    resetShape.onClick = [this] { seedAttachment.setValueAsCompleteGesture (0.0f); };
    addAndMakeVisible (resetShape);
    setSize (720, 474);
}

LDSP_Horn2AudioProcessorEditor::~LDSP_Horn2AudioProcessorEditor() = default;

void LDSP_Horn2AudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (background);
    drawProfile (g);
    juce::Path wave;
    wave.startNewSubPath (21, 29);
    for (auto point : { juce::Point<float> { 25, 29 }, { 29, 20 }, { 34, 38 }, { 39, 13 },
                        { 44, 35 }, { 48, 29 }, { 53, 29 } })
        wave.lineTo (point);
    g.setColour (teal);
    g.strokePath (wave, juce::PathStrokeType (2.5f, juce::PathStrokeType::curved));
    g.setColour (primary);
    g.setFont (juce::FontOptions (24.0f, juce::Font::bold));
    g.drawText ("TootYourOwnHorn", 65, 10, 400, 34, juce::Justification::centredLeft);
    g.setColour (secondary);
    g.setFont (juce::FontOptions (16.0f, juce::Font::bold));
    g.drawText ("v" JucePlugin_VersionString, getWidth() - 130, 10, 110, 34, juce::Justification::centredRight);
}

void LDSP_Horn2AudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (20).withTrimmedTop (34).withHeight (112);
    excitation->setBounds (area.removeFromLeft ((area.getWidth() - 16) / 2));
    bore->setBounds (area.withTrimmedLeft (16));
    segmentCount.setBounds (134, 400, 346, 42);
    randomize.setBounds (498, 405, 108, 32);
    resetShape.setBounds (614, 405, 68, 32);
}

void LDSP_Horn2AudioProcessorEditor::updateProfile()
{
    segments = Bore::makeSegments (juce::roundToInt (segmentCount.getValue()), geometrySeed);
    repaint();
}

void LDSP_Horn2AudioProcessorEditor::drawProfile (juce::Graphics& g) const
{
    g.setColour (surface);
    g.fillRoundedRectangle (20.5f, 194.5f, 679, 259, 9);
    g.setColour (juce::Colours::white.withAlpha (0.8f));
    g.drawRoundedRectangle (20.5f, 194.5f, 679, 259, 9, 1);
    g.setColour (background);
    g.fillRect (34, 184, 122, 20);
    g.setColour (blue);
    g.setFont (juce::FontOptions (18.0f, juce::Font::bold));
    g.drawText ("Bore profile", 34, 184, 122, 20, juce::Justification::centred);
    g.setColour (recess);
    g.fillRoundedRectangle (36, 216, 648, 168, 7);

    g.setColour (primary);
    g.setFont (juce::FontOptions (17.0f, juce::Font::bold));
    g.drawText ("Segments", 40, 400, 94, 42, juce::Justification::centredLeft);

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

    // One physical scale for both axes. Accumulate metres in double precision
    // so even subpixel sections contribute to the outlet position.
    const auto scale = std::min (540.0 / length, 45.0 / radius);
    constexpr float inlet = 110, centre = 306;
    double distance = 0.0;
    float x = inlet;
    juce::Path walls;
    const juce::Font caption { juce::FontOptions (15.0f, juce::Font::bold) };
    g.setFont (caption);
    const auto mm = [] (double metres)
    {
        const auto value = metres * 1000.0;
        return juce::String (value, std::abs (value - std::round (value)) < 0.001 ? 0 : 1);
    };
    const auto dense = segments.size() > 8;
    for (const auto& section : segments)
    {
        distance += section.length;
        const auto end = inlet + static_cast<float> (distance * scale);
        const auto r = static_cast<float> (section.radius * scale);
        const auto width = end - x;
        if (&section == &segments.front())
            walls.startNewSubPath (x, centre - r);
        else
            walls.lineTo (x, centre - r);
        walls.lineTo (end, centre - r);

        juce::ColourGradient fill (blue.withAlpha (0.3f), x, centre - r,
                                   blue.withAlpha (0.3f), x, centre + r, false);
        fill.addColour (0.5, blue.withAlpha (0.08f));
        g.setGradientFill (fill);
        g.fillRect (x, centre - r, width, 2 * r);
        if (x > inlet)
        {
            g.setColour (blue.withAlpha (dense ? 0.32f : 0.45f));
            g.drawLine (x, centre - r, x, centre + r, std::min (1.0f, width * 0.4f));
        }
        if (! dense)
        {
            g.setColour (secondary.withAlpha (0.5f));
            g.drawLine (x, 242, end, 242);
            g.drawLine (x, 236, x, 248);
            g.drawLine (end, 236, end, 248);

            const auto label = mm (section.length) + " mm";
            const auto size = juce::GlyphArrangement::getStringWidth (caption, label) + 8;
            const auto middle = (x + end) * 0.5f;
            if (size + 4 < width)
            {
                const juce::Rectangle<float> bounds { middle - size * 0.5f, 232, size, 20 };
                g.setColour (recess);
                g.fillRect (bounds);
                g.setColour (primary);
                g.drawText (label, bounds, juce::Justification::centred);
            }
            const auto diameter = juce::String (juce::CharPointer_UTF8 ("\xc3\x98 ")) + mm (section.radius * 2);
            if (r > 11 && width > juce::GlyphArrangement::getStringWidth (caption, diameter) + 8)
            {
                g.setColour (blue);
                g.drawText (diameter, juce::Rectangle<float> { x, centre - 10, width, 20 },
                            juce::Justification::centred);
            }
        }
        x = end;
    }

    g.setColour (blue);
    const juce::PathStrokeType stroke (dense ? 1.5f : 3.0f, juce::PathStrokeType::curved);
    g.strokePath (walls, stroke);
    g.strokePath (walls, stroke, juce::AffineTransform::scale (1, -1, 0, centre));

    const auto reed = excitation->isRight();
    const auto opening = static_cast<float> (segments.front().radius * scale);
    juce::Path mouth;
    if (reed)
    {
        mouth.addTriangle (0, -1, -52, -0.26f, 0, -0.4f);
        mouth.addTriangle (0, 1, -50, 0.22f, 0, -0.04f);
    }
    else
    {
        mouth.startNewSubPath (0, -1);
        mouth.quadraticTo (-34, -0.84f, -37, -0.24f);
        mouth.quadraticTo (-29, 0.09f, 0, -0.36f);
        mouth.closeSubPath();
        mouth.addPath (juce::Path (mouth), juce::AffineTransform::scale (1, -1));
    }
    g.setColour (teal);
    g.fillPath (mouth, juce::AffineTransform::scale (1, opening).translated (inlet, centre));
    g.drawText (reed ? "Reed" : "Lip", 48, 358, 72, 20, juce::Justification::centred);
    g.setColour (secondary);
    const auto note = dense ? juce::String (static_cast<int> (segments.size())) + " sections"
                            : juce::String ("Length and diameter in mm");
    g.drawText (note, 132, 358, 528, 20, juce::Justification::centredRight);
}
