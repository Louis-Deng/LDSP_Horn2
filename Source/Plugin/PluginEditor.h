#pragma once

#include "PluginProcessor.h"

class LDSP_Horn2AudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::AsyncUpdater, private juce::Timer
{
public:
    explicit LDSP_Horn2AudioProcessorEditor (LDSP_Horn2AudioProcessor&);
    ~LDSP_Horn2AudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    class ModeSwitch;
    std::vector<Bore::Segment> segments;
    struct IconButton : juce::Button
    {
        explicit IconButton (bool dice) : Button (dice ? "Randomize unlocked settings" : "Randomization locks"), die (dice) {}
        void paintButton (juce::Graphics&, bool, bool) override;
        bool die;
    };
    LDSP_Horn2AudioProcessor& horn;
    struct FlatSlider final : juce::Slider
    {
        FlatSlider() { setRepaintsOnMouseActivity (true); }
        bool showMarker = true;
        void paint (juce::Graphics&) override;
    };

    struct RotaryDial final : juce::Slider
    {
        void paint (juce::Graphics&) override;
    };
    juce::ComboBox pickup { "Pickup method" }, placement { "Mic placement" };
    struct MicMarker final : juce::Slider
    {
        bool right = false;
        void paint (juce::Graphics&) override;
        bool hitTest (int x, int) override { return std::abs (float (x) - getPositionOfValue (getValue())) <= 12; }
        bool keyPressed (const juce::KeyPress&) override;
    };
    std::array<MicMarker, 2> mic;
    std::array<juce::Label, 2> micValues;
    void positionMarkers();
    juce::Range<int> pickupRange;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> pickupAttachment;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 2> micAttachments;
    void updatePickup();
    juce::ComboBox bodyType { "Instrument type" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> typeAttachment;
    int shownMap = -1, customizedSource = 0;
    juce::ComboBox instrument { "Instrument" };
    class CCBox;
    std::array<std::unique_ptr<CCBox>, 3> ccBoxes;
    class SpatializerWindow;
    std::unique_ptr<SpatializerWindow> spatializerWindow;
    juce::TextButton spatializer { "Spatializer" };
    class PhysicsPanel;
    std::unique_ptr<PhysicsPanel> physics;
    class SegmentWindow;
    std::unique_ptr<SegmentWindow> segmentWindow;
    juce::TextButton advanced { "Advanced" }, details { "Segment details" };
    FlatSlider segmentCount;
    RotaryDial attenuation, mouthpiece, masterVolume;
    juce::TextButton tuningMode { "Concert tuning" };
    void updateTuningMode();
    juce::TextButton masterMute { "Mute" };
    juce::Label lossLabel;
    IconButton randomize { true }, menu { false };
    juce::TextButton resetShape { "Reset" };
    struct Checklist final : juce::Component
    {
        void paint (juce::Graphics&) override;
    };
    Checklist checklist;
    std::array<juce::ToggleButton, 7> checks;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> lossAttachment, tuningAttachment, masterAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> muteAttachment;
    std::vector<std::unique_ptr<juce::ParameterAttachment>> listeners;
    bool rejected = false;
    void showChecklist (bool);
    bool keyPressed (const juce::KeyPress&) override;
    void updateProfile();
    void timerCallback() override;
    unsigned shownRevision = 0;
    int shownNote = -1;
    HeldKeys::Mask shownKeys {};
    void drawKeyboard (juce::Graphics&) const;
    void handleAsyncUpdate() override { updateProfile(); }
    void drawProfile (juce::Graphics&) const;
    struct PortMarker final : juce::Slider
    {
        explicit PortMarker (bool fromRight) : output (fromRight) {}
        const bool output;
        bool hitTest (int x, int) override { return std::abs (float (x) - getPositionOfValue (getValue())) <= 12; }
        double limit = 0;
        bool dragging = false;
        void paint (juce::Graphics&) override;
        bool keyPressed (const juce::KeyPress&) override;
        double proportionOfLengthToValue (double) override;
        double valueToProportionOfLength (double) override;
        double snapValue (double value, DragMode) override { return std::clamp (value, 0.0, limit); }
        float markerX() const { return float (getX()) + getPositionOfValue (getValue()); }
    };
    PortMarker inputMarker { false }, outputMarker { true };
    void initialiseMarkers();
    void updateMarkers (const Profile&);
    std::unique_ptr<ModeSwitch> excitation;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LDSP_Horn2AudioProcessorEditor)
};
