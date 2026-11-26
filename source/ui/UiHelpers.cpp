#include "UiHelpers.h"

void UiHelpers::configureHorizontalSlider(juce::Slider& slider, const bool hasTextBox)
{
    slider.setColour(juce::Slider::ColourIds::textBoxTextColourId, juce::Colours::darkgrey);
    slider.setSliderStyle(juce::Slider::SliderStyle::LinearHorizontal);
    slider.setTextBoxStyle(hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox, true, 50, 25);
}

void UiHelpers::configureHorizontalBarSlider(juce::Slider& slider, const bool hasTextBox)
{
    slider.setColour(juce::Slider::ColourIds::textBoxTextColourId, juce::Colours::darkgrey);
    slider.setSliderStyle(juce::Slider::SliderStyle::LinearBar);
    slider.setTextBoxStyle(hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox, true, 50, 25);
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
    label.setColour(juce::Label::ColourIds::textColourId, juce::Colours::ivory);
    label.setJustificationType(juce::Justification::centred);
}

void UiHelpers::configureToggleButton(juce::TextButton& button, const juce::String& label)
{
    button.setButtonText(label);
    button.setClickingTogglesState(true);
    button.setColour(juce::TextButton::ColourIds::buttonColourId, juce::Colours::darkgrey);
    button.setColour(juce::TextButton::ColourIds::buttonOnColourId, juce::Colours::green);
}

void UiHelpers::configureVerticalSlider(juce::Slider& slider, const bool hasTextBox)
{
    slider.setColour(juce::Slider::ColourIds::textBoxTextColourId, juce::Colours::darkgrey);
    slider.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);
    slider.setTextBoxStyle(hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox, true, Controls::defaultLinearSliderTextBoxWidth, Controls::defaultLinearSliderTextBoxHeight);
}

void UiHelpers::configureVerticalBarSlider(juce::Slider& slider, const bool hasTextBox)
{
    slider.setColour(juce::Slider::ColourIds::textBoxTextColourId, juce::Colours::darkgrey);
    slider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
    slider.setTextBoxStyle(hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox, true, Controls::defaultLinearSliderTextBoxWidth, Controls::defaultLinearSliderTextBoxHeight);
}
