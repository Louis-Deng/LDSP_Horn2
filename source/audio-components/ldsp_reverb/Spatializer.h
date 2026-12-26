#pragma once

#include <JuceHeader.h>
#include <juce_dsp/juce_dsp.h>
#include <BinaryData.h>
#include <ConvolutionManager.h>
#include <LateReverbManager.h>
#undef MATDIM
#undef APCASC

// HybridReverb2's room IR feeds both the early return and the late network.
// Process only the finished microphone signal, outside instrument feedback.
class Spatializer
{
public:
    void prepare (double rate, int maxBlock, int channels)
    {
        const auto capacity = juce::jmax (1, maxBlock);
        channels = juce::jlimit (1, 2, channels);
        early.setSize (channels, capacity);
        late.setSize (channels, capacity);
        rooms.changeIR (roomIds[0]);
        rooms.prepare (rate, capacity, channels);
        for (int ch = 0; ch < channels; ++ch)
        {
            auto& tail = tails[ch];
            tail.setSamplingRate (static_cast<float> (rate));
            tail.changeModulationAmp (2.0f, true);
            tail.changeModulationSpd (0.35f, true);
            tail.changeDamping (8.5f, true);
            tail.setMatrixBlend (1.0, true);
        }
        wet.reset (rate, 0.025);
        reset();
    }

    void reset()
    {
        if (early.getNumSamples() == 0) return;
        if (active >= 0) clearRoom();
        active = -1;
        wet.setCurrentAndTargetValue (0.0f);
        firstBlock = true;
    }

    void process (juce::AudioBuffer<float>& audio, int roomIndex, float mixPercent)
    {
        const int channels = early.getNumChannels();
        if (channels == 0 || audio.getNumChannels() != channels) return;
        juce::ScopedNoDenormals noDenormals;
        const auto requested = juce::jlimit (0, 2, roomIndex);
        const float amount = juce::jlimit (0.0f, 50.0f, mixPercent) * 0.01f;
        for (int start = 0; start < audio.getNumSamples();)
        {
            // Fade through dry before changing IR or delay lengths.
            if (wet.getCurrentValue() <= 0.0f)
            {
                if (amount <= 0.0f)
                {
                    if (active >= 0) clearRoom();
                    active = -1;
                    firstBlock = false;
                    return;
                }
                if (active != requested) selectRoom (requested);
            }
            if (firstBlock) wet.setCurrentAndTargetValue (amount);
            firstBlock = false;
            wet.setTargetValue (active == requested ? amount : 0.0f);

            const int n = juce::jmin (early.getNumSamples(), audio.getNumSamples() - start);
            for (int ch = 0; ch < channels; ++ch)
                early.copyFrom (ch, 0, audio, ch, start, n);
            auto block = juce::dsp::AudioBlock<float> (early).getSubBlock (0, static_cast<size_t> (n));
            rooms.processBlock (block);
            for (int ch = 0; ch < channels; ++ch)
            {
                late.copyFrom (ch, 0, early, ch, 0, n);
                tails[ch].processBuffer (late.getWritePointer (ch), n);
            }

            for (int i = 0; i < n; ++i)
            {
                const float mix = wet.getNextValue();
                for (int ch = 0; ch < channels; ++ch)
                {
                    // The late network sums 16 lines. Compensate by 1/sqrt(16).
                    const float room = 0.7f * early.getSample (ch, i)
                                     + 0.3f * 0.25f * late.getSample (ch, i);
                    const float dry = audio.getSample (ch, start + i);
                    // JUCE normalises the strongest IR channel to 0.125 L2 norm.
                    // Restore 75% of unit norm before the dry/wet blend.
                    constexpr float returnGain = 0.75f / 0.125f;
                    audio.setSample (ch, start + i, dry + mix * (returnGain * room - dry));
                }
            }
            start += n;
        }
    }

private:
    void clearRoom()
    {
        // Moving to the unused Meeting room flushes the previous convolution.
        rooms.changeIR (3);
        rooms.applyPendingRoomChange();
        for (int ch = 0; ch < early.getNumChannels(); ++ch) tails[ch].clear();
    }

    void selectRoom (int next)
    {
        rooms.changeIR (roomIds[next]);
        rooms.applyPendingRoomChange();
        const float seconds = static_cast<float> (rooms.getActiveRT60Seconds());
        for (int ch = 0; ch < early.getNumChannels(); ++ch)
        {
            auto& tail = tails[ch];
            if (active >= 0) tail.clear();
            tail.t60ToLBCFLength (seconds, true);
            tail.t60ToAPLength (seconds, true);
        }
        active = next;
    }

    static constexpr int roomIds[] { 4, 2, 1 }; // Office, Lecture, Aula Carolina (one-based)
    ConvolutionManager<float> rooms;
    LateReverbManager<double> tails[2];
    juce::AudioBuffer<float> early, late;
    juce::SmoothedValue<float> wet;
    int active = -1;
    bool firstBlock = true;
};
