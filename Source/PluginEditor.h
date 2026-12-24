#pragma once

#include "PluginProcessor.h"

class LDSP_Horn2AudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::AsyncUpdater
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
    struct AttenuationDial final : juce::Slider
    {
        void paint (juce::Graphics&) override;
    };
    juce::ComboBox instrument { "Instrument" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> instrumentAttachment;
    juce::Slider segmentCount;
    AttenuationDial attenuation;
    juce::Label lossLabel;
    IconButton randomize { true }, menu { false };
    juce::TextButton resetShape { "Reset" };
    struct Checklist final : juce::Component
    {
        void paint (juce::Graphics&) override;
    };
    Checklist checklist;
    std::array<juce::ToggleButton, 7> checks;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> lossAttachment;
    std::vector<std::unique_ptr<juce::ParameterAttachment>> listeners;
    bool rejected = false;
    void showChecklist (bool);
    bool keyPressed (const juce::KeyPress&) override;
    void updateProfile();
    void handleAsyncUpdate() override { updateProfile(); }
    void drawProfile (juce::Graphics&) const;
    std::unique_ptr<ModeSwitch> excitation, bore;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LDSP_Horn2AudioProcessorEditor)
};
