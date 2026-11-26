#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "../processing/Synth0nmsAudioProcessor.h"

class LfoComponent : public juce::Component
{
public:
    LfoComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix);
    ~LfoComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    juce::ComboBox m_waveformComboBox;
    juce::Slider m_frequencySlider;
    juce::Label m_frequencyLabel { "lblFreq", "Freq"};
    juce::Label m_lfoModLabel { "lblLfoMOd", "LFO MOD"};

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> m_waveformAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_frequencyAttachment;
};
