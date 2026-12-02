#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include "../processing/Synth0nmsAudioProcessor.h"

class DelayComponent : public juce::Component
{
public:
    DelayComponent(Synth0nmsAudioProcessor& audioProcessor);
    ~DelayComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    juce::TextButton m_isEnabledButton;
    juce::Label m_titleLabel { "lblDelayTitle", "DELAY" };

    juce::Slider m_dryWetSlider;
    juce::Label m_dryWetLabel { "lblDelayDryWet", "Dry/Wet" };

    juce::Slider m_delayTimeSlider;
    juce::Label m_delayTimeLabel { "lblDelayTime", "Time" };

    juce::Slider m_feedbackSlider;
    juce::Label m_feedbackLabel { "lblDelayFeedback", "Feedback" };

    juce::Slider m_rateSlider;
    juce::Label m_rateLabel { "lblDelayRate", "Rate" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_isEnabledAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_dryWetAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_delayTimeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_feedbackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_rateAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DelayComponent)
};
