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
        static constexpr std::string lfoFreqModDepth = "LfoFreqModDepth";
        static constexpr std::string lfoAmpModDepth = "LfoAmpModDepth";
        static constexpr std::string lfoCutoffModDepth = "LfoCutModDepth";
        static constexpr std::string lfoResModDepth = "LfoResModDepth";

        static constexpr std::string oscAWaveform = "OscAWaveform";
        static constexpr std::string oscBWaveform = "OscBWaveform";
        static constexpr std::string oscWaveformBlend = "OscBlend";
        static constexpr std::string oscFrequency = "OscFrequency";
        static constexpr std::string oscDetuneCents = "OscDetuneCents";

        static constexpr std::string filterType = "FilterType";
        static constexpr std::string filterCutoff = "FilterCutoff";
        static constexpr std::string filterResonance = "FilterResonance";

        static constexpr std::string attack = "Attack";
        static constexpr std::string decay = "Decay";
        static constexpr std::string sustain = "Sustain";
        static constexpr std::string release = "Release";

        static constexpr std::string gain = "Gain";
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
    juce::AudioParameterFloat* ch1LfoFreqModDepth = nullptr;
    juce::AudioParameterFloat* ch1LfoAmpModDepth = nullptr;

    juce::AudioParameterChoice* ch1FilterType = nullptr;
    juce::AudioParameterFloat* ch1FilterCutoff = nullptr;
    juce::AudioParameterFloat* ch1FilterResonance = nullptr;
    juce::AudioParameterFloat* ch1LfoCutoffModDepth = nullptr;
    juce::AudioParameterFloat* ch1LfoResModDepth = nullptr;

    juce::AudioParameterFloat* ch1Attack = nullptr;
    juce::AudioParameterFloat* ch1Decay = nullptr;
    juce::AudioParameterFloat* ch1Sustain = nullptr;
    juce::AudioParameterFloat* ch1Release = nullptr;

    juce::AudioParameterFloat* ch1Gain = nullptr;

    juce::AudioParameterChoice* ch2LfoWaveform = nullptr;
    juce::AudioParameterFloat* ch2LfoFrequency = nullptr;

    juce::AudioParameterBool* ch2IsEnabled = nullptr;
    juce::AudioParameterBool* ch2HasKeyboard = nullptr;
    juce::AudioParameterChoice* ch2OscAWaveform = nullptr;
    juce::AudioParameterChoice* ch2OscBWaveform = nullptr;
    juce::AudioParameterFloat* ch2OscWaveformBlend = nullptr;
    juce::AudioParameterFloat* ch2OscFrequency = nullptr;
    juce::AudioParameterFloat* ch2OscDetuneCents = nullptr;
    juce::AudioParameterFloat* ch2LfoFreqModDepth = nullptr;
    juce::AudioParameterFloat* ch2LfoAmpModDepth = nullptr;

    juce::AudioParameterChoice* ch2FilterType = nullptr;
    juce::AudioParameterFloat* ch2FilterCutoff = nullptr;
    juce::AudioParameterFloat* ch2FilterResonance = nullptr;
    juce::AudioParameterFloat* ch2LfoCutoffModDepth = nullptr;
    juce::AudioParameterFloat* ch2LfoResModDepth = nullptr;

    juce::AudioParameterFloat* ch2Attack = nullptr;
    juce::AudioParameterFloat* ch2Decay = nullptr;
    juce::AudioParameterFloat* ch2Sustain = nullptr;
    juce::AudioParameterFloat* ch2Release = nullptr;

    juce::AudioParameterFloat* ch2Gain = nullptr;

    juce::AudioParameterChoice* ch3LfoWaveform = nullptr;
    juce::AudioParameterFloat* ch3LfoFrequency = nullptr;

    juce::AudioParameterBool* ch3IsEnabled = nullptr;
    juce::AudioParameterBool* ch3HasKeyboard = nullptr;
    juce::AudioParameterChoice* ch3OscAWaveform = nullptr;
    juce::AudioParameterChoice* ch3OscBWaveform = nullptr;
    juce::AudioParameterFloat* ch3OscWaveformBlend = nullptr;
    juce::AudioParameterFloat* ch3OscFrequency = nullptr;
    juce::AudioParameterFloat* ch3OscDetuneCents = nullptr;
    juce::AudioParameterFloat* ch3LfoFreqModDepth = nullptr;
    juce::AudioParameterFloat* ch3LfoAmpModDepth = nullptr;

    juce::AudioParameterChoice* ch3FilterType = nullptr;
    juce::AudioParameterFloat* ch3FilterCutoff = nullptr;
    juce::AudioParameterFloat* ch3FilterResonance = nullptr;
    juce::AudioParameterFloat* ch3LfoCutoffModDepth = nullptr;
    juce::AudioParameterFloat* ch3LfoResModDepth = nullptr;

    juce::AudioParameterFloat* ch3Attack = nullptr;
    juce::AudioParameterFloat* ch3Decay = nullptr;
    juce::AudioParameterFloat* ch3Sustain = nullptr;
    juce::AudioParameterFloat* ch3Release = nullptr;

    juce::AudioParameterFloat* ch3Gain = nullptr;


    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> addButtonAttachment(const juce::String& parameterId, juce::Button& button);
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> addComboBoxAttachment(const juce::String& parameterId, juce::ComboBox& comboBox);
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> addSliderAttachment(const juce::String& parameterId, juce::Slider& slider);

    juce::AudioProcessorValueTreeState& getValueTreeState() { return m_apValueTreeState; }

private:
    juce::AudioProcessorValueTreeState m_apValueTreeState;

    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
};
