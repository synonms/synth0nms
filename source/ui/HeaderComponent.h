#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "../processing/Synth0nmsAudioProcessor.h"

class HeaderComponent : public juce::Component
{
public:
    HeaderComponent(Synth0nmsAudioProcessor& ap);

    void resized() override;

private:
    Synth0nmsAudioProcessor& audioProcessor;

    float currentLevelLeft = 0.0f;
    float currentLevelRight = 0.0f;
};
