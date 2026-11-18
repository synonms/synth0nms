#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class Synth0nmsLookAndFeel : public juce::LookAndFeel_V4
{
public:
    Synth0nmsLookAndFeel();

    void drawRotarySlider(juce::Graphics &, int x, int y, int width, int height, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle, juce::Slider &) override;
};
