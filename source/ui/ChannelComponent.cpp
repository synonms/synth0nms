#include "ChannelComponent.h"

#include "UiHelpers.h"
#include "../processing/Synth0nmsState.h"

ChannelComponent::ChannelComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix, const bool isEnabledByDefault)
    : m_oscillatorComponent(audioProcessor, parameterPrefix)
{
    UiHelpers::configureToggleButton(m_isEnabledButton, "Enabled");
    m_isEnabledButton.setState(isEnabledByDefault ? juce::Button::ButtonState::buttonDown : juce::Button::ButtonState::buttonNormal);
    addAndMakeVisible(m_isEnabledButton);

    addAndMakeVisible(m_oscillatorComponent);

    Synth0nmsState& state = audioProcessor.getState();

    m_isEnabledAttachment = state.addButtonAttachment(parameterPrefix + Synth0nmsState::ParameterIds::isEnabled, m_isEnabledButton);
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
    ----------------------------------
    | ENABLED [x] CHANNEL N          |
    ----------------------------------
    OSC          | FILTER      |     |
    ---------------------------| AMP |
    LFO          | ADSR        |     |
    ----------------------------------
    */

    const auto bounds = getLocalBounds();
    const auto headerHeight = bounds.getHeight() / 5;
    const auto columnWidth = bounds.getWidth() / 5;
    const auto rowHeight = headerHeight * 2;

    m_oscillatorComponent.setBounds(bounds.getX(), bounds.getY(), columnWidth * 2, rowHeight);
}
