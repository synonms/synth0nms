#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_utils/juce_audio_utils.h>

#include "../processing/Synth0nmsAudioProcessor.h"

class AdsrComponent : public juce::Component
{
public:
    AdsrComponent(Synth0nmsAudioProcessor& audioProcessor, const juce::String& parameterPrefix);
    ~AdsrComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    juce::Slider m_attackSlider;
    juce::Label m_attackLabel {"lblAttack", "A"};
    juce::Slider m_decaySlider;
    juce::Label m_decayLabel {"lblDecay", "D"};
    juce::Slider m_sustainSlider;
    juce::Label m_sustainLabel {"lblSustain", "S"};
    juce::Slider m_releaseSlider;
    juce::Label m_releaseLabel {"lblRelease", "R"};

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_attackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_decayAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_sustainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> m_releaseAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AdsrComponent)
};
