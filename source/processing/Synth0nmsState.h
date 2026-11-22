#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

class Synth0nmsState
{
public:
    Synth0nmsState(juce::AudioProcessor& audioProcessor);

    class ParameterIds
    {
    public:
        static constexpr std::string isEnabled = "IsEnabled";
        static constexpr std::string hasKeyboard = "HasKeyboard";
        static constexpr std::string oscAWaveform = "OscAWaveform";
        static constexpr std::string oscBWaveform = "OscBWaveform";
        static constexpr std::string oscWaveformBlend = "OscBlend";
        static constexpr std::string oscFrequency = "OscFrequency";
        static constexpr std::string oscDetuneCents = "OscDetuneCents";
        static constexpr std::string oscLfoModDepth = "OscLfoModDepth";
        static constexpr std::string oscAdsrModDepth = "OscAdsrModDepth";
    };

    juce::AudioParameterBool* ch1IsEnabled = nullptr;
    juce::AudioParameterBool* ch1HasKeyboard = nullptr;
    juce::AudioParameterChoice* ch1OscAWaveform = nullptr;
    juce::AudioParameterChoice* ch1OscBWaveform = nullptr;
    juce::AudioParameterFloat* ch1OscWaveformBlend = nullptr;
    juce::AudioParameterFloat* ch1OscFrequency = nullptr;
    juce::AudioParameterFloat* ch1OscDetuneCents = nullptr;
    juce::AudioParameterFloat* ch1OscLfoModDepth = nullptr;
    juce::AudioParameterFloat* ch1OscAdsrModDepth = nullptr;

    juce::AudioParameterBool* ch2IsEnabled = nullptr;
    juce::AudioParameterBool* ch2HasKeyboard = nullptr;
    juce::AudioParameterChoice* ch2OscAWaveform = nullptr;
    juce::AudioParameterChoice* ch2OscBWaveform = nullptr;
    juce::AudioParameterFloat* ch2OscWaveformBlend = nullptr;
    juce::AudioParameterFloat* ch2OscFrequency = nullptr;
    juce::AudioParameterFloat* ch2OscDetuneCents = nullptr;
    juce::AudioParameterFloat* ch2OscLfoModDepth = nullptr;
    juce::AudioParameterFloat* ch2OscAdsrModDepth = nullptr;

    juce::AudioParameterBool* ch3IsEnabled = nullptr;
    juce::AudioParameterBool* ch3HasKeyboard = nullptr;
    juce::AudioParameterChoice* ch3OscAWaveform = nullptr;
    juce::AudioParameterChoice* ch3OscBWaveform = nullptr;
    juce::AudioParameterFloat* ch3OscWaveformBlend = nullptr;
    juce::AudioParameterFloat* ch3OscFrequency = nullptr;
    juce::AudioParameterFloat* ch3OscDetuneCents = nullptr;
    juce::AudioParameterFloat* ch3OscLfoModDepth = nullptr;
    juce::AudioParameterFloat* ch3OscAdsrModDepth = nullptr;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> addButtonAttachment(const juce::String& parameterId, juce::Button& button);
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> addComboBoxAttachment(const juce::String& parameterId, juce::ComboBox& comboBox);
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> addSliderAttachment(const juce::String& parameterId, juce::Slider& slider);

    juce::AudioProcessorValueTreeState& getValueTreeState() { return m_apValueTreeState; }

private:
    juce::AudioProcessorValueTreeState m_apValueTreeState;

    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
};
