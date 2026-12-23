#pragma once

#include "PluginProcessor.h"

class LDSP_Horn2AudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit LDSP_Horn2AudioProcessorEditor (LDSP_Horn2AudioProcessor&);
    ~LDSP_Horn2AudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    class ModeSwitch;
    std::vector<Bore::Segment> segments;
    juce::Slider segmentCount;
    juce::TextButton randomize { "Randomize" }, resetShape { "Reset" };
    int geometrySeed = 0;
    juce::ParameterAttachment seedAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> segmentAttachment;
    void updateProfile();
    void drawProfile (juce::Graphics&) const;
    std::unique_ptr<ModeSwitch> excitation, bore;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LDSP_Horn2AudioProcessorEditor)
};
