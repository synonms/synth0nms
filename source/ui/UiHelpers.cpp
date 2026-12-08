#include "UiHelpers.h"

float UiHelpers::horizontalScale = 1.0f;
float UiHelpers::verticalScale = 1.0f;

void UiHelpers::Window::setSize(const int width, const int height)
{
    jassert(width > 0);
    jassert(height > 0);

    horizontalScale = static_cast<float>(width) / static_cast<float>(defaultWidth);
    verticalScale = static_cast<float>(height) / static_cast<float>(defaultHeight);
}

float UiHelpers::Window::getHorizontalScale()
{
    return horizontalScale;
}

float UiHelpers::Window::getVerticalScale()
{
    return verticalScale;
}

int UiHelpers::scaleHorizontally(const int value)
{
    return juce::roundToInt(static_cast<float>(value) * horizontalScale);
}

int UiHelpers::scaleVertically(const int value)
{
    return juce::roundToInt(static_cast<float>(value) * verticalScale);
}

int UiHelpers::scale(const int value)
{
    return juce::roundToInt(static_cast<float>(value) * juce::jmin(horizontalScale, verticalScale));
}

int UiHelpers::Layout::padding()
{
    return scale(defaultPadding);
}

float UiHelpers::Layout::cornerRadius()
{
    return static_cast<float>(defaultCornerRadius) * juce::jmin(horizontalScale, verticalScale);
}

int UiHelpers::Layout::chromeThickness()
{
    return scale(defaultChromeThickness);
}

int UiHelpers::Layout::headerHeight()
{
    return scaleVertically(defaultHeaderHeight);
}

int UiHelpers::Layout::labelHeight()
{
    return scaleVertically(defaultLabelHeight);
}

int UiHelpers::Layout::footerHeight()
{
    return scaleVertically(defaultFooterHeight);
}

int UiHelpers::Layout::bodyControlsY()
{
    return scaleVertically(defaultBodyControlsY);
}

int UiHelpers::Controls::RotarySlider::width()
{
    return scaleHorizontally(defaultWidth);
}

int UiHelpers::Controls::RotarySlider::offsetX()
{
    return scaleHorizontally(defaultOffsetX);
}

int UiHelpers::Controls::RotarySlider::height()
{
    return scaleVertically(defaultHeight);
}

int UiHelpers::Controls::RotarySlider::textBoxWidth()
{
    return scaleHorizontally(defaultTextBoxWidth);
}

int UiHelpers::Controls::RotarySlider::textBoxHeight()
{
    return scaleVertically(defaultTextBoxHeight);
}

int UiHelpers::Controls::LinearSlider::thickness()
{
    return scale(defaultThickness);
}

int UiHelpers::Controls::LinearSlider::offset()
{
    return scale(defaultOffset);
}

int UiHelpers::Controls::LinearSlider::horizontalTextBoxWidth()
{
    return scaleHorizontally(defaultHorizontalTextBoxWidth);
}

int UiHelpers::Controls::LinearSlider::horizontalTextBoxHeight()
{
    return scaleVertically(defaultHorizontalTextBoxHeight);
}

int UiHelpers::Controls::LinearSlider::textBoxWidth()
{
    return scaleHorizontally(defaultTextBoxWidth);
}

int UiHelpers::Controls::LinearSlider::textBoxHeight()
{
    return scaleVertically(defaultTextBoxHeight);
}

int UiHelpers::Controls::ComboBox::height()
{
    return scaleVertically(defaultHeight);
}

int UiHelpers::Controls::Meter::thickness()
{
    return scale(defaultThickness);
}

int UiHelpers::Controls::Meter::spacing()
{
    return scale(defaultSpacing);
}

void UiHelpers::configureHorizontalSlider(juce::Slider& slider, const bool hasTextBox)
{
    slider.setColour(juce::Slider::ColourIds::textBoxTextColourId, juce::Colours::darkgrey);
    slider.setSliderStyle(juce::Slider::SliderStyle::LinearHorizontal);
    slider.setTextBoxStyle(
        hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox,
        true,
        Controls::LinearSlider::horizontalTextBoxWidth(),
        Controls::LinearSlider::horizontalTextBoxHeight());
}

void UiHelpers::configureHorizontalBarSlider(juce::Slider& slider, const bool hasTextBox)
{
    slider.setColour(juce::Slider::ColourIds::textBoxTextColourId, juce::Colours::darkgrey);
    slider.setSliderStyle(juce::Slider::SliderStyle::LinearBar);
    slider.setTextBoxStyle(
        hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox,
        true,
        Controls::LinearSlider::horizontalTextBoxWidth(),
        Controls::LinearSlider::horizontalTextBoxHeight());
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
    slider.setTextBoxStyle(juce::Slider::TextBoxAbove, true, Controls::RotarySlider::textBoxWidth(), Controls::RotarySlider::textBoxHeight());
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
    slider.setTextBoxStyle(hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox, true, Controls::LinearSlider::textBoxWidth(), Controls::LinearSlider::textBoxHeight());
}

void UiHelpers::configureVerticalBarSlider(juce::Slider& slider, const bool hasTextBox)
{
    slider.setColour(juce::Slider::ColourIds::textBoxTextColourId, juce::Colours::darkgrey);
    slider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
    slider.setTextBoxStyle(hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox, true, Controls::LinearSlider::textBoxWidth(), Controls::LinearSlider::textBoxHeight());
}
