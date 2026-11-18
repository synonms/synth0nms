#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class XYPad : public juce::Component
{
public:
    std::function<void(float, float)> onValueChange;

    void paint(juce::Graphics& g) override;
    void mouseDrag(const juce::MouseEvent &event) override;

private:
    float xPos = 0.5f;
    float yPos = 0.5f;
};
