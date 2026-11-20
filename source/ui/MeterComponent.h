#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "../processing/Synth0nmsAudioProcessor.h"

class MeterComponent : public juce::Component, public juce::Timer
{
public:
    MeterComponent(Synth0nmsAudioProcessor& audioProcessor);

    void timerCallback() override;
    void paint(juce::Graphics& g) override;

private:
    Synth0nmsAudioProcessor& audioProcessor;

    float currentLevelLeft = 0.0f;
    float currentLevelRight = 0.0f;
};
