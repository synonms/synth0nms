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

        static constexpr std::string lfoWaveform = "LfoWaveform";
        static constexpr std::string lfoFrequency = "LfoFrequency";

        static constexpr std::string oscAWaveform = "OscAWaveform";
        static constexpr std::string oscBWaveform = "OscBWaveform";
        static constexpr std::string oscWaveformBlend = "OscBlend";
        static constexpr std::string oscFrequency = "OscFrequency";
        static constexpr std::string oscDetuneCents = "OscDetuneCents";
        static constexpr std::string oscLfoModDepth = "OscLfoModDepth";
        static constexpr std::string oscAdsrModDepth = "OscAdsrModDepth";

        static constexpr std::string filterType = "FilterType";
        static constexpr std::string filterCutoff = "FilterCutoff";
        static constexpr std::string filterResonance = "FilterResonance";
    };

    juce::AudioParameterChoice* ch1LfoWaveform = nullptr;
    juce::AudioParameterFloat* ch1LfoFrequency = nullptr;

    juce::AudioParameterBool* ch1IsEnabled = nullptr;
    juce::AudioParameterBool* ch1HasKeyboard = nullptr;
    juce::AudioParameterChoice* ch1OscAWaveform = nullptr;
    juce::AudioParameterChoice* ch1OscBWaveform = nullptr;
    juce::AudioParameterFloat* ch1OscWaveformBlend = nullptr;
    juce::AudioParameterFloat* ch1OscFrequency = nullptr;
    juce::AudioParameterFloat* ch1OscDetuneCents = nullptr;
    juce::AudioParameterFloat* ch1OscLfoModDepth = nullptr;
    juce::AudioParameterFloat* ch1OscAdsrModDepth = nullptr;

    juce::AudioParameterChoice* ch1FilterType = nullptr;
    juce::AudioParameterFloat* ch1FilterCutoff = nullptr;
    juce::AudioParameterFloat* ch1FilterResonance = nullptr;

    juce::AudioParameterChoice* ch2LfoWaveform = nullptr;
    juce::AudioParameterFloat* ch2LfoFrequency = nullptr;

    juce::AudioParameterBool* ch2IsEnabled = nullptr;
    juce::AudioParameterBool* ch2HasKeyboard = nullptr;
    juce::AudioParameterChoice* ch2OscAWaveform = nullptr;
    juce::AudioParameterChoice* ch2OscBWaveform = nullptr;
    juce::AudioParameterFloat* ch2OscWaveformBlend = nullptr;
    juce::AudioParameterFloat* ch2OscFrequency = nullptr;
    juce::AudioParameterFloat* ch2OscDetuneCents = nullptr;
    juce::AudioParameterFloat* ch2OscLfoModDepth = nullptr;
    juce::AudioParameterFloat* ch2OscAdsrModDepth = nullptr;

    juce::AudioParameterChoice* ch2FilterType = nullptr;
    juce::AudioParameterFloat* ch2FilterCutoff = nullptr;
    juce::AudioParameterFloat* ch2FilterResonance = nullptr;

    juce::AudioParameterChoice* ch3LfoWaveform = nullptr;
    juce::AudioParameterFloat* ch3LfoFrequency = nullptr;

    juce::AudioParameterBool* ch3IsEnabled = nullptr;
    juce::AudioParameterBool* ch3HasKeyboard = nullptr;
    juce::AudioParameterChoice* ch3OscAWaveform = nullptr;
    juce::AudioParameterChoice* ch3OscBWaveform = nullptr;
    juce::AudioParameterFloat* ch3OscWaveformBlend = nullptr;
    juce::AudioParameterFloat* ch3OscFrequency = nullptr;
    juce::AudioParameterFloat* ch3OscDetuneCents = nullptr;
    juce::AudioParameterFloat* ch3OscLfoModDepth = nullptr;
    juce::AudioParameterFloat* ch3OscAdsrModDepth = nullptr;

    juce::AudioParameterChoice* ch3FilterType = nullptr;
    juce::AudioParameterFloat* ch3FilterCutoff = nullptr;
    juce::AudioParameterFloat* ch3FilterResonance = nullptr;


    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> addButtonAttachment(const juce::String& parameterId, juce::Button& button);
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> addComboBoxAttachment(const juce::String& parameterId, juce::ComboBox& comboBox);
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> addSliderAttachment(const juce::String& parameterId, juce::Slider& slider);

    juce::AudioProcessorValueTreeState& getValueTreeState() { return m_apValueTreeState; }

private:
    juce::AudioProcessorValueTreeState m_apValueTreeState;

    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
};
