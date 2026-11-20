#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_utils/juce_audio_utils.h>

#include "../processing/Synth0nmsAudioProcessor.h"

class OscillatorComponent : public juce::Component
{
public:
    OscillatorComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix, bool isEnabledByDefault);
    ~OscillatorComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    juce::TextButton m_isEnabledButton;
    juce::ComboBox m_waveformComboBox;
    juce::Slider m_frequencySlider;
    juce::Slider m_detuneSlider;
    juce::TextButton m_hasKeyboardButton;
    juce::TextButton m_isFreqLfoModulatedButton;
    juce::TextButton m_isFreqAdsrModulatedButton;
    juce::TextButton m_isDetuneLfoModulatedButton;
    juce::TextButton m_isDetuneAdsrModulatedButton;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_isEnabledAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> m_waveformAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_frequencyAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_detuneAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_hasKeyboardAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_isFreqLfoModulatedAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_isFreqAdsrModulatedAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_isDetuneLfoModulatedAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> m_isDetuneAdsrModulatedAttachment;
};
