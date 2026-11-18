#pragma once

#include <juce_audio_utils/juce_audio_utils.h>

#include "../processing/Synth0nmsAudioProcessor.h"
#include "Synth0nmsLookAndFeel.h"

//==============================================================================
/**
*/
class Synth0nmsAudioProcessorEditor : public juce::AudioProcessorEditor, juce::Timer
{
public:
    Synth0nmsAudioProcessorEditor (Synth0nmsAudioProcessor&);
    ~Synth0nmsAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

private:
    Synth0nmsAudioProcessor& m_audioProcessor;
    Synth0nmsLookAndFeel lookAndFeel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Synth0nmsAudioProcessorEditor)
};