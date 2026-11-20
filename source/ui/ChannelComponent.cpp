#include "ChannelComponent.h"

ChannelComponent::ChannelComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix, const bool isEnabledByDefault)
    : m_oscillatorComponent(audioProcessor, parameterPrefix, isEnabledByDefault)
{
    addAndMakeVisible(m_oscillatorComponent);
}

void ChannelComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colours::ivory);
    graphics.setColour(juce::Colours::black);
    graphics.drawRect(getLocalBounds());
}

void ChannelComponent::resized()
{
    /*
    ---------------------
    OSC | FILTER  |     |
    --------------| AMP |
    LFO | ADSR    |     |
    ---------------------
    */

    const auto bounds = getLocalBounds();
    const auto columnWidth = bounds.getWidth() / 5;
    const auto rowHeight = bounds.getHeight() / 2;

    m_oscillatorComponent.setBounds(bounds.getX(), bounds.getY(), columnWidth * 2, rowHeight);
}
