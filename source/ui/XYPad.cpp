#include "XYPad.h"

void XYPad::paint(juce::Graphics &g)
{
    auto bounds = getLocalBounds().toFloat();

    // Draw background
    g.setColour(juce::Colours::black);
    g.fillRoundedRectangle(bounds, 5.0f);
    g.setColour(juce::Colours::grey);
    g.drawRoundedRectangle(bounds, 5.0f, 1.0f);

    // Draw puck
    float puckSize = 10.0f;
    float x = xPos * bounds.getWidth();
    float y = (1.0f - yPos) * bounds.getHeight(); // Invert Y for audio standard (up is high)

    g.setColour(juce::Colours::cyan);
    g.fillEllipse(x - puckSize / 2, y - puckSize / 2, puckSize, puckSize);
}

void XYPad::mouseDrag(const juce::MouseEvent &event)
{
    // Normalise mouse co-ordinates to 0..1 range
    float newX = (float)(event.getPosition().x / getWidth());
    float newY = 1.0f - (float)(event.getPosition().y / getHeight());

    // Clamp to valid range
    xPos = std::clamp(newX, 0.0f, 1.0f);
    yPos = std::clamp(newY, 0.0f, 1.0f);

    // Notify listener and redraw
    if (onValueChange)
    {
        onValueChange(xPos, yPos);
    }

    repaint();
}
