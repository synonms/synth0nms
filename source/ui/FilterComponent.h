#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_utils/juce_audio_utils.h>

#include "../processing/Synth0nmsAudioProcessor.h"

class FilterComponent : public juce::Component
{
public:
    FilterComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix);
    ~FilterComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    juce::ComboBox m_filterTypeComboBox;

    juce::Slider m_cutoffSlider;
    juce::Label m_cutoffLabel {"lblCutoff", "Cutoff"};

    juce::Slider m_lfoCutoffModSlider;
    juce::Label m_lfoCutoffModLabel {"lblLfoCutoffMod", "LFO"};

    juce::Slider m_resonanceSlider;
    juce::Label m_resonanceLabel {"lblRes", "Resonance"};

    juce::Slider m_lfoResModSlider;
    juce::Label m_lfoResModLabel {"lblLfoResMod", "LFO"};

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> m_filterTypeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_cutoffAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_resonanceAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_lfoCutoffModAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_lfoResonanceModAttachment;
};
