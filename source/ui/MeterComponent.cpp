#include "MeterComponent.h"

#include "Synth0nmsLookAndFeel.h"

MeterComponent::MeterComponent(Synth0nmsAudioProcessor &ap)
    : m_audioProcessor(ap)
{
    startTimerHz(60);
}

void MeterComponent::timerCallback()
{
    float newLevelLeft = m_audioProcessor.currentRmsLevelLeft.load();
    float newLevelRight = m_audioProcessor.currentRmsLevelRight.load();

    bool requiresRepaint = false;

    if (std::abs(m_currentLevelLeft - newLevelLeft) > 0.001f)
    {
        m_currentLevelLeft = newLevelLeft;
        requiresRepaint = true;
    }

    if (std::abs(m_currentLevelRight - newLevelRight) > 0.001f)
    {
        m_currentLevelRight = newLevelRight;
        requiresRepaint = true;
    }

    if (requiresRepaint)
    {
        repaint();
    }
}

void MeterComponent::paint(juce::Graphics& graphics)
{
    const auto bounds = getLocalBounds().reduced(Synth0nmsLookAndFeel::Layout::padding()).toFloat();

    graphics.setColour(juce::Colours::darkgrey);
    graphics.fillRect(bounds);

    const auto height = (bounds.getHeight() / 2) - static_cast<float>(Synth0nmsLookAndFeel::Controls::Meter::spacing());
    const float widthLeft = bounds.getWidth() * m_currentLevelLeft;
    const float widthRight = bounds.getWidth() * m_currentLevelRight;

    const auto leftBounds = juce::Rectangle<float>()
        .withX(bounds.getX())
        .withY(bounds.getY())
        .withWidth(widthLeft)
        .withHeight(height);
    const auto rightBounds = juce::Rectangle<float>()
        .withX(bounds.getX())
        .withY(bounds.getY() + height + static_cast<float>(Synth0nmsLookAndFeel::Controls::Meter::spacing()))
        .withWidth(widthRight)
        .withHeight(height);

    graphics.setColour(juce::Colours::green);

    graphics.fillRect(leftBounds);
    graphics.fillRect(rightBounds);
}
