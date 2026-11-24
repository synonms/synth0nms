#include "MeterComponent.h"

#include "UiHelpers.h"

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
    graphics.fillAll(juce::Colours::black);

    const auto bounds = getLocalBounds().toFloat();

    const auto width = (bounds.getWidth() / 2) - UiHelpers::Controls::defaultMeterSpacing;
    const float heightLeft = bounds.getHeight() * m_currentLevelLeft;
    const float heightRight = bounds.getHeight() * m_currentLevelRight;

    const auto leftBounds = juce::Rectangle<float>()
        .withX(bounds.getX())
        .withY(bounds.getBottom() - heightLeft)
        .withWidth(width)
        .withHeight(heightLeft);
    const auto rightBounds = juce::Rectangle<float>()
        .withX(bounds.getRight() - width)
        .withY(bounds.getBottom() - heightRight)
        .withWidth(width)
        .withHeight(heightRight);

    graphics.setColour(juce::Colours::green);

    graphics.fillRect(leftBounds);
    graphics.fillRect(rightBounds);
}

