#include "MeterComponent.h"

MeterComponent::MeterComponent(Synth0nmsAudioProcessor &ap)
    : audioProcessor(ap)
{
    startTimerHz(60);
}

void MeterComponent::timerCallback()
{
    float newLevelLeft = audioProcessor.currentRmsLevelLeft.load();
    float newLevelRight = audioProcessor.currentRmsLevelRight.load();

    bool requiresRepaint = false;

    if (std::abs(currentLevelLeft - newLevelLeft) > 0.001f)
    {
        currentLevelLeft = newLevelLeft;
        requiresRepaint = true;
    }

    if (std::abs(currentLevelRight - newLevelRight) > 0.001f)
    {
        currentLevelRight = newLevelRight;
        requiresRepaint = true;
    }

    if (requiresRepaint)
    {
        repaint();
    }
}

void MeterComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colours::darkred);

    auto bounds = getLocalBounds().toFloat();

    auto width = (bounds.getWidth() / 2) - 10;
    float heightLeft = bounds.getHeight() * currentLevelLeft;
    float heightRight = bounds.getHeight() * currentLevelRight;

    graphics.setColour(juce::Colours::green);

    graphics.fillRect(bounds.removeFromBottom(heightLeft).removeFromLeft(width));
    graphics.fillRect(bounds.removeFromBottom(heightRight).removeFromRight(width));
}

