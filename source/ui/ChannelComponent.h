#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "AdsrComponent.h"
#include "FilterComponent.h"
#include "GainStageComponent.h"
#include "LfoComponent.h"
#include "OscillatorComponent.h"
#include "../processing/Synth0nmsAudioProcessor.h"

class ChannelComponent : public juce::Component
{
public:
    ChannelComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix, bool isEnabledByDefault);
    ~ChannelComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    juce::TextButton m_isEnabledButton;
    juce::Label m_titleLabel {"CHANNELLABEL", "Channel"};

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_isEnabledAttachment;

    LfoComponent m_lfoComponent;
    OscillatorComponent m_oscillatorComponent;
    FilterComponent m_filterComponent;
    AdsrComponent m_adsrComponent;
    GainStageComponent m_gainStageComponent;
};
