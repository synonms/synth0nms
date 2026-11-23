#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "../processing/Synth0nmsAudioProcessor.h"

class GainStageComponent : public juce::Component
{
public:
    GainStageComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix);
    ~GainStageComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    juce::Slider m_gainSlider;
    juce::Label m_gainLabel {"lblGain", "Gain"};

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_gainAttachment;
};

