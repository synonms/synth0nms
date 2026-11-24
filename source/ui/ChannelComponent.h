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
    juce::TextButton m_hasKeyboardButton;

    juce::Label m_lfoLabel {"lblLfo", "LFO"};
    juce::Label m_oscLabel {"lblOsc", "OSCILLATORS"};
    juce::Label m_filterLabel {"lblFilter", "FILTER"};
    juce::Label m_adsrLabel {"lblAdsr", "ENVELOPE"};
    juce::Label m_gainLabel {"lblGain", "GAIN"};

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_isEnabledAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_hasKeyboardAttachment;

    LfoComponent m_lfoComponent;
    OscillatorComponent m_oscillatorComponent;
    FilterComponent m_filterComponent;
    AdsrComponent m_adsrComponent;
    GainStageComponent m_gainStageComponent;
};
