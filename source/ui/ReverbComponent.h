#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_utils/juce_audio_utils.h>

#include "../processing/Synth0nmsAudioProcessor.h"

class ReverbComponent : public juce::Component
{
public:
    ReverbComponent(Synth0nmsAudioProcessor& audioProcessor);
    ~ReverbComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    juce::TextButton m_isEnabledButton;
    juce::Label m_titleLabel { "lblReverbTitle", "REVERB" };

    juce::Slider m_dryWetSlider;
    juce::Label m_dryWetLabel { "lblReverbDryWet", "Dry/Wet" };

    juce::Slider m_sizeSlider;
    juce::Label m_sizeLabel { "lblReverbSize", "Size" };

    juce::Slider m_densitySlider;
    juce::Label m_densityLabel { "lblReverbDensity", "Density" };

    juce::Slider m_colourSlider;
    juce::Label m_colourLabel { "lblReverbColour", "Colour" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_isEnabledAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_dryWetAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_sizeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_densityAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_colourAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ReverbComponent)
};
