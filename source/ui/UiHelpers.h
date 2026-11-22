#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class UiHelpers
{
public:
    static void configureHorizonalSlider(juce::Slider& slider);
    static void configureVerticalSlider(juce::Slider& slider);
    static void configureToggleButton(juce::TextButton& button, const juce::String& label);
};

