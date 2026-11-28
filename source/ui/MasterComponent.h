#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "MeterComponent.h"
#include "ReverbComponent.h"
#include "../processing/Synth0nmsAudioProcessor.h"

class MasterComponent : public juce::Component
{
public:
    MasterComponent(Synth0nmsAudioProcessor& audioProcessor);
    ~MasterComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    ReverbComponent m_reverbComponent;
    MeterComponent m_meterComponent;

    juce::Slider m_gainSlider;
    juce::Label m_titleLabel {"lblTitle", "MASTER"};
    juce::Label m_gainLabel {"GAINLABEL", "Gain"};

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_masterGainAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MasterComponent)
};
