#include "Synth0nmsLookAndFeel.h"

float Synth0nmsLookAndFeel::horizontalScale = 1.0f;
float Synth0nmsLookAndFeel::verticalScale = 1.0f;

Synth0nmsLookAndFeel::Synth0nmsLookAndFeel()
{
    setColour(juce::Label::textColourId, juce::Colours::darkgrey);
    setColour(juce::Slider::textBoxTextColourId, juce::Colours::darkgrey);
    setColour(juce::Slider::thumbColourId, juce::Colours::darkred);
    setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::darkred);
    setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colours::darkgrey);
    setColour(juce::TextButton::buttonColourId, juce::Colours::darkgrey);
    setColour(juce::TextButton::buttonOnColourId, juce::Colours::green);
}

void Synth0nmsLookAndFeel::Window::setSize(const int width, const int height)
{
    jassert(width > 0);
    jassert(height > 0);

    horizontalScale = static_cast<float>(width) / static_cast<float>(defaultWidth);
    verticalScale = static_cast<float>(height) / static_cast<float>(defaultHeight);
}

float Synth0nmsLookAndFeel::Window::getHorizontalScale()
{
    return horizontalScale;
}

float Synth0nmsLookAndFeel::Window::getVerticalScale()
{
    return verticalScale;
}

int Synth0nmsLookAndFeel::scaleHorizontally(const int value)
{
    return juce::roundToInt(static_cast<float>(value) * horizontalScale);
}

int Synth0nmsLookAndFeel::scaleVertically(const int value)
{
    return juce::roundToInt(static_cast<float>(value) * verticalScale);
}

int Synth0nmsLookAndFeel::scale(const int value)
{
    return juce::roundToInt(
        static_cast<float>(value) * juce::jmin(horizontalScale, verticalScale));
}

int Synth0nmsLookAndFeel::Layout::padding()
{
    return scale(defaultPadding);
}

float Synth0nmsLookAndFeel::Layout::cornerRadius()
{
    return static_cast<float>(defaultCornerRadius) * juce::jmin(horizontalScale, verticalScale);
}

int Synth0nmsLookAndFeel::Layout::chromeThickness()
{
    return scale(defaultChromeThickness);
}

int Synth0nmsLookAndFeel::Layout::headerHeight()
{
    return scaleVertically(defaultHeaderHeight);
}

int Synth0nmsLookAndFeel::Layout::labelHeight()
{
    return scaleVertically(defaultLabelHeight);
}

int Synth0nmsLookAndFeel::Layout::footerHeight()
{
    return scaleVertically(defaultFooterHeight);
}

int Synth0nmsLookAndFeel::Layout::bodyControlsY()
{
    return scaleVertically(defaultBodyControlsY);
}

int Synth0nmsLookAndFeel::Controls::RotarySlider::width()
{
    return scaleHorizontally(defaultWidth);
}

int Synth0nmsLookAndFeel::Controls::RotarySlider::offsetX()
{
    return scaleHorizontally(defaultOffsetX);
}

int Synth0nmsLookAndFeel::Controls::RotarySlider::height()
{
    return scaleVertically(defaultHeight);
}

int Synth0nmsLookAndFeel::Controls::RotarySlider::textBoxWidth()
{
    return scaleHorizontally(defaultTextBoxWidth);
}

int Synth0nmsLookAndFeel::Controls::RotarySlider::textBoxHeight()
{
    return scaleVertically(defaultTextBoxHeight);
}

int Synth0nmsLookAndFeel::Controls::LinearSlider::thickness()
{
    return scale(defaultThickness);
}

int Synth0nmsLookAndFeel::Controls::LinearSlider::offset()
{
    return scale(defaultOffset);
}

int Synth0nmsLookAndFeel::Controls::LinearSlider::horizontalTextBoxWidth()
{
    return scaleHorizontally(defaultHorizontalTextBoxWidth);
}

int Synth0nmsLookAndFeel::Controls::LinearSlider::horizontalTextBoxHeight()
{
    return scaleVertically(defaultHorizontalTextBoxHeight);
}

int Synth0nmsLookAndFeel::Controls::LinearSlider::textBoxWidth()
{
    return scaleHorizontally(defaultTextBoxWidth);
}

int Synth0nmsLookAndFeel::Controls::LinearSlider::textBoxHeight()
{
    return scaleVertically(defaultTextBoxHeight);
}

int Synth0nmsLookAndFeel::Controls::ComboBox::height()
{
    return scaleVertically(defaultHeight);
}

int Synth0nmsLookAndFeel::Controls::Meter::thickness()
{
    return scale(defaultThickness);
}

int Synth0nmsLookAndFeel::Controls::Meter::spacing()
{
    return scale(defaultSpacing);
}

void Synth0nmsLookAndFeel::configureHorizontalSlider(juce::Slider& slider, const bool hasTextBox)
{
    slider.setSliderStyle(juce::Slider::LinearHorizontal);
    slider.setTextBoxStyle(
        hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox,
        true,
        Controls::LinearSlider::horizontalTextBoxWidth(),
        Controls::LinearSlider::horizontalTextBoxHeight());
}

void Synth0nmsLookAndFeel::configureHorizontalBarSlider(
    juce::Slider& slider, const bool hasTextBox)
{
    slider.setSliderStyle(juce::Slider::LinearBar);
    slider.setTextBoxStyle(
        hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox,
        true,
        Controls::LinearSlider::horizontalTextBoxWidth(),
        Controls::LinearSlider::horizontalTextBoxHeight());
}

void Synth0nmsLookAndFeel::configureLabel(juce::Label& label)
{
    label.setJustificationType(juce::Justification::centred);
}

void Synth0nmsLookAndFeel::configureRotarySlider(juce::Slider& slider)
{
    slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    slider.setTextBoxStyle(
        juce::Slider::TextBoxAbove,
        true,
        Controls::RotarySlider::textBoxWidth(),
        Controls::RotarySlider::textBoxHeight());
}

void Synth0nmsLookAndFeel::configureTitleLabel(juce::Label& label)
{
    label.setColour(juce::Label::textColourId, juce::Colours::ivory);
    label.setJustificationType(juce::Justification::centred);
}

void Synth0nmsLookAndFeel::configureToggleButton(
    juce::TextButton& button, const juce::String& label)
{
    button.setButtonText(label);
    button.setClickingTogglesState(true);
}

void Synth0nmsLookAndFeel::configureVerticalSlider(juce::Slider& slider, const bool hasTextBox)
{
    slider.setSliderStyle(juce::Slider::LinearVertical);
    slider.setTextBoxStyle(
        hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox,
        true,
        Controls::LinearSlider::textBoxWidth(),
        Controls::LinearSlider::textBoxHeight());
}

void Synth0nmsLookAndFeel::configureVerticalBarSlider(
    juce::Slider& slider, const bool hasTextBox)
{
    slider.setSliderStyle(juce::Slider::LinearBarVertical);
    slider.setTextBoxStyle(
        hasTextBox ? juce::Slider::TextBoxAbove : juce::Slider::NoTextBox,
        true,
        Controls::LinearSlider::textBoxWidth(),
        Controls::LinearSlider::textBoxHeight());
}

void Synth0nmsLookAndFeel::drawRotarySlider(juce::Graphics &graphics, int x, int y, int width, int height,
    float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle, juce::Slider &slider)
{
    const float radius = (float) juce::jmin(width / 2, height / 2) - 4.0f;
    const auto center = juce::Point<float>((float) x + width * 0.5f, (float) y + height * 0.5f);

    // Calculate the angle for the current value
    const auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    // Draw background arc (track)
    graphics.setColour(slider.findColour(juce::Slider::rotarySliderOutlineColourId));
    juce::Path backgroundArc;
    backgroundArc.addCentredArc(center.x, center.y, radius, radius, 0.0f, rotaryStartAngle, rotaryStartAngle, true);
    graphics.strokePath(backgroundArc, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Draw value arc (fill)
    graphics.setColour(slider.findColour(juce::Slider::rotarySliderFillColourId));
    juce::Path valueArc;
    valueArc.addCentredArc(center.x, center.y, radius, radius, 0.0f, rotaryStartAngle, angle, true);
    graphics.strokePath(valueArc, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Draw pointer / thumb
    juce::Path p;
    const float pointerLength = radius * 0.33f;
    const float pointerThickness = 2.0f;
    p.addRectangle(-pointerThickness * 0.5f, -radius, pointerThickness, pointerLength);
    p.applyTransform(juce::AffineTransform::rotation(angle).translated(center));
    graphics.setColour(slider.findColour(juce::Slider::thumbColourId));
    graphics.fillPath(p);
}
