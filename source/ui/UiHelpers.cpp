#include "UiHelpers.h"

void UiHelpers::configureHorizonalSlider(juce::Slider& slider)
{
    slider.setColour(juce::Slider::ColourIds::textBoxTextColourId, juce::Colours::darkgrey);
    slider.setSliderStyle(juce::Slider::SliderStyle::LinearHorizontal);
    slider.setTextBoxStyle(juce::Slider::TextBoxAbove, true, 50, 25);
}

void UiHelpers::configureLabel(juce::Label& label)
{
    label.setColour(juce::Label::ColourIds::textColourId, juce::Colours::darkgrey);
    label.setJustificationType(juce::Justification::centred);
}

void UiHelpers::configureRotarySlider(juce::Slider& slider)
{
    slider.setColour(juce::Slider::ColourIds::textBoxTextColourId, juce::Colours::darkgrey);
    slider.setSliderStyle(juce::Slider::SliderStyle::RotaryVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxAbove, true, Controls::defaultRotarySliderTextBoxWidth, Controls::defaultRotarySliderTextBoxHeight);
}

void UiHelpers::configureTitleLabel(juce::Label& label)
{
    label.setTransform(juce::AffineTransform::rotation(-juce::MathConstants<float>::halfPi));
    label.setColour(juce::Label::ColourIds::textColourId, juce::Colours::ivory);
    label.setJustificationType(juce::Justification::centredLeft);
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
    slider.setColour(juce::Slider::ColourIds::textBoxTextColourId, juce::Colours::darkgrey);
    slider.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);
    slider.setTextBoxStyle(juce::Slider::TextBoxAbove, true, Controls::defaultLinearSliderTextBoxWidth, Controls::defaultLinearSliderTextBoxHeight);
}
