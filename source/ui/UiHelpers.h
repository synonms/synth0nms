#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class UiHelpers
{
public:
    static constexpr int defaultWidth = 2048;
    static constexpr int defaultHeight = 1024;
    static constexpr int defaultTitleBarHeight = 50;
    static constexpr int defaultCornerSize = 5;

    static void configureHorizonalSlider(juce::Slider& slider);
    static void configureVerticalSlider(juce::Slider& slider);
    static void configureToggleButton(juce::TextButton& button, const juce::String& label);
};

