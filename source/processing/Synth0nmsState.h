#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

class Synth0nmsState
{
public:
    Synth0nmsState(juce::AudioProcessor& audioProcessor);

    class ParameterIds
    {
    public:
        static constexpr char isEnabled[] = "IsEnabled";
        static constexpr char hasKeyboard[] = "HasKeyboard";

        static constexpr char lfoWaveform[] = "LfoWaveform";
        static constexpr char lfoFrequency[] = "LfoFrequency";
        static constexpr char lfoFreqModDepth[] = "LfoFreqModDepth";
        static constexpr char lfoCutoffModDepth[] = "LfoCutModDepth";
        static constexpr char lfoResModDepth[] = "LfoResModDepth";

        static constexpr char oscAWaveform[] = "OscAWaveform";
        static constexpr char oscBWaveform[] = "OscBWaveform";
        static constexpr char oscWaveformBlend[] = "OscBlend";
        static constexpr char oscFrequency[] = "OscFrequency";
        static constexpr char oscDetuneCents[] = "OscDetuneCents";

        static constexpr char filterType[] = "FilterType";
        static constexpr char filterCutoff[] = "FilterCutoff";
        static constexpr char filterResonance[] = "FilterResonance";

        static constexpr char attack[] = "Attack";
        static constexpr char decay[] = "Decay";
        static constexpr char sustain[] = "Sustain";
        static constexpr char release[] = "Release";

        static constexpr char gain[] = "Gain";
        static constexpr char pan[] = "Pan";

        static constexpr char masterGain[] = "masterGain";

        static constexpr char distortionEnabled[] = "distortionEnabled";
        static constexpr char distortionDrive[] = "distortionDrive";
        static constexpr char distortionInertia[] = "distortionInertia";
        static constexpr char distortionDryWet[] = "distortionDryWet";

        static constexpr char delayEnabled[] = "delayEnabled";
        static constexpr char delayDryWet[] = "delayDryWet";
        static constexpr char delayTime[] = "delayTime";
        static constexpr char delayFeedback[] = "delayFeedback";
        static constexpr char delayRate[] = "delayRate";

        static constexpr char reverbEnabled[] = "reverbEnabled";
        static constexpr char reverbDryWet[] = "reverbDryWet";
        static constexpr char reverbSize[] = "reverbSize";
        static constexpr char reverbDensity[] = "reverbDensity";
        static constexpr char reverbColour[] = "reverbColour";
    };

    juce::AudioParameterChoice* ch1LfoWaveform = nullptr;
    juce::AudioParameterFloat* ch1LfoFrequency = nullptr;

    juce::AudioParameterBool* ch1IsEnabled = nullptr;
    juce::AudioParameterChoice* ch1OscAWaveform = nullptr;
    juce::AudioParameterChoice* ch1OscBWaveform = nullptr;
    juce::AudioParameterFloat* ch1OscWaveformBlend = nullptr;
    juce::AudioParameterFloat* ch1OscDetuneCents = nullptr;
    juce::AudioParameterFloat* ch1LfoFreqModDepth = nullptr;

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
    juce::AudioParameterFloat* ch1Pan = nullptr;

    juce::AudioParameterChoice* ch2LfoWaveform = nullptr;
    juce::AudioParameterFloat* ch2LfoFrequency = nullptr;

    juce::AudioParameterBool* ch2IsEnabled = nullptr;
    juce::AudioParameterChoice* ch2OscAWaveform = nullptr;
    juce::AudioParameterChoice* ch2OscBWaveform = nullptr;
    juce::AudioParameterFloat* ch2OscWaveformBlend = nullptr;
    juce::AudioParameterFloat* ch2OscDetuneCents = nullptr;
    juce::AudioParameterFloat* ch2LfoFreqModDepth = nullptr;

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
    juce::AudioParameterFloat* ch2Pan = nullptr;

    juce::AudioParameterChoice* ch3LfoWaveform = nullptr;
    juce::AudioParameterFloat* ch3LfoFrequency = nullptr;

    juce::AudioParameterBool* ch3IsEnabled = nullptr;
    juce::AudioParameterChoice* ch3OscAWaveform = nullptr;
    juce::AudioParameterChoice* ch3OscBWaveform = nullptr;
    juce::AudioParameterFloat* ch3OscWaveformBlend = nullptr;
    juce::AudioParameterFloat* ch3OscDetuneCents = nullptr;
    juce::AudioParameterFloat* ch3LfoFreqModDepth = nullptr;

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
    juce::AudioParameterFloat* ch3Pan = nullptr;

    juce::AudioParameterFloat* masterGain = nullptr;

    juce::AudioParameterBool* distortionEnabled = nullptr;
    juce::AudioParameterFloat* distortionDrive = nullptr;
    juce::AudioParameterFloat* distortionInertia = nullptr;
    juce::AudioParameterFloat* distortionDryWet = nullptr;

    juce::AudioParameterBool* delayEnabled = nullptr;
    juce::AudioParameterFloat* delayDryWet = nullptr;
    juce::AudioParameterFloat* delayTime = nullptr;
    juce::AudioParameterFloat* delayFeedback = nullptr;
    juce::AudioParameterFloat* delayRate = nullptr;

    juce::AudioParameterBool* reverbEnabled = nullptr;
    juce::AudioParameterFloat* reverbDryWet = nullptr;
    juce::AudioParameterFloat* reverbSize = nullptr;
    juce::AudioParameterFloat* reverbDensity = nullptr;
    juce::AudioParameterFloat* reverbColour = nullptr;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> addButtonAttachment(const juce::String& parameterId, juce::Button& button);
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> addComboBoxAttachment(const juce::String& parameterId, juce::ComboBox& comboBox);
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> addSliderAttachment(const juce::String& parameterId, juce::Slider& slider);

    juce::AudioProcessorValueTreeState& getValueTreeState() { return m_apValueTreeState; }

private:
    juce::AudioProcessorValueTreeState m_apValueTreeState;

    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
};
