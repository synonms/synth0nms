#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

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

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_isEnabledAttachment;

    OscillatorComponent m_oscillatorComponent;
};
