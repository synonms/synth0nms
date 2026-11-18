#include "Synth0nmsLookAndFeel.h"

Synth0nmsLookAndFeel::Synth0nmsLookAndFeel()
{
    // Set default colour palette
    setColour(juce::Slider::thumbColourId, juce::Colours::cyan);
    setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::cyan);
    setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colours::darkgrey);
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
