#include "UiHelpers.h"

void UiHelpers::configureHorizonalSlider(juce::Slider& slider)
{
    slider.setSliderStyle(juce::Slider::SliderStyle::LinearBar);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, true, 50, 25);
}

void UiHelpers::configureToggleButton(juce::TextButton& button, const juce::String& label)
{
    button.setButtonText(label);
    button.setClickingTogglesState(true);
    button.setColour(juce::TextButton::ColourIds::buttonColourId, juce::Colours::darkgrey);
    button.setColour(juce::TextButton::ColourIds::buttonOnColourId, juce::Colours::green);
}

void UiHelpers::configureVerticalSlider(juce::Slider& slider)
{
    slider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, true, 50, 25);
}
