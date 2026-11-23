#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_utils/juce_audio_utils.h>

#include "../processing/Synth0nmsAudioProcessor.h"

class OscillatorComponent : public juce::Component
{
public:
    OscillatorComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix);
    ~OscillatorComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    juce::TextButton m_hasKeyboardButton;

    juce::ComboBox m_waveformAComboBox;
    juce::ComboBox m_waveformBComboBox;
    juce::Slider m_waveformBlendSlider;

    juce::Slider m_frequencySlider;
    juce::Label m_frequencyLabel { "lblFreq", "Freq" };
    juce::Slider m_detuneSlider;
    juce::Label m_detuneLabel { "lblFreq", "Detune" };
    juce::Slider m_lfoFreqModDepthSlider;
    juce::Label m_lfoFreqModLabel { "lblLfoFreqMod", "LFO Mod" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_hasKeyboardAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> m_waveformAAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> m_waveformBAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_waveformBlendAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_frequencyAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_detuneAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_lfoFreqModDepthAttachment;
};
