#pragma once

#include <juce_audio_utils/juce_audio_utils.h>

#include "ChannelComponent.h"
#include "DelayComponent.h"
#include "DistortionComponent.h"
#include "MasterComponent.h"
#include "ReverbComponent.h"

class SynthesiserComponent : public juce::Component
{
public:
    SynthesiserComponent(Synth0nmsAudioProcessor& audioProcessor);
    ~SynthesiserComponent() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

    MasterComponent& getMasterComponent()
    {
        return m_masterComponent;
    }

private:
    ChannelComponent m_channel1Component;
    ChannelComponent m_channel2Component;
    ChannelComponent m_channel3Component;
    MasterComponent m_masterComponent;
    DistortionComponent m_distortionComponent;
    DelayComponent m_delayComponent;
    ReverbComponent m_reverbComponent;

    juce::MidiKeyboardComponent m_keyboardComponent;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SynthesiserComponent)
};
