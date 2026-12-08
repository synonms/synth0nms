#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "MeterComponent.h"
#include "../processing/Synth0nmsAudioProcessor.h"

class MasterComponent : public juce::Component
{
public:
    MasterComponent(Synth0nmsAudioProcessor& audioProcessor);
    ~MasterComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    MeterComponent m_meterComponent;

    juce::Label m_titleLabel {"lblTitle", "MASTER"};

    juce::Slider m_gainSlider;
    juce::Label m_gainLabel {"lblGain", "Gain"};
    juce::Label m_leftMeterLabel {"lblLeftMeter", "L"};
    juce::Label m_rightMeterLabel {"lblRightMeter", "R"};

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_masterGainAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MasterComponent)
};
