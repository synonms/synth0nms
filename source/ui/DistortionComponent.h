#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include "../processing/Synth0nmsAudioProcessor.h"

class DistortionComponent : public juce::Component
{
public:
    explicit DistortionComponent(Synth0nmsAudioProcessor& audioProcessor);
    ~DistortionComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    juce::TextButton m_isEnabledButton;
    juce::Label m_titleLabel { "lblDistortionTitle", "DISTORTION" };

    juce::Slider m_driveSlider;
    juce::Label m_driveLabel { "lblDistortionDrive", "Drive" };

    juce::Slider m_inertiaSlider;
    juce::Label m_inertiaLabel { "lblDistortionInertia", "Inertia" };

    juce::Slider m_dryWetSlider;
    juce::Label m_dryWetLabel { "lblDistortionDryWet", "Mix" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_isEnabledAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_driveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_inertiaAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_dryWetAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DistortionComponent)
};
