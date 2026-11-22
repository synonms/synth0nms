#include "ChannelComponent.h"

#include "UiHelpers.h"
#include "../processing/Synth0nmsState.h"

ChannelComponent::ChannelComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix, const bool isEnabledByDefault)
    : m_lfoComponent(audioProcessor, parameterPrefix)
    , m_oscillatorComponent(audioProcessor, parameterPrefix)
    , m_filterComponent(audioProcessor, parameterPrefix)
{
    UiHelpers::configureToggleButton(m_isEnabledButton, "Enabled");
    m_isEnabledButton.setState(isEnabledByDefault ? juce::Button::ButtonState::buttonDown : juce::Button::ButtonState::buttonNormal);
    addAndMakeVisible(m_isEnabledButton);

    addAndMakeVisible(m_lfoComponent);
    addAndMakeVisible(m_oscillatorComponent);
    addAndMakeVisible(m_filterComponent);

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
    -----------------------------------
    | ENABLED [x] CHANNEL N           |
    -----------------------------------
    | LFO | OSC | FILTER | ADSR | AMP |
    -----------------------------------
       1     2      1       2      2
    */

    const auto bounds = getLocalBounds();
    const auto headerHeight = bounds.getHeight() / 5;
    const auto bodyHeight = bounds.getHeight() - headerHeight;
    const auto columnWidth = bounds.getWidth() / 8;

    m_lfoComponent.setBounds(bounds.getX(), bounds.getY() + headerHeight, columnWidth, bodyHeight);
    m_oscillatorComponent.setBounds(m_lfoComponent.getRight(), m_lfoComponent.getY(), columnWidth * 2, bodyHeight);
    m_filterComponent.setBounds(m_oscillatorComponent.getRight(), m_oscillatorComponent.getY(), columnWidth, bodyHeight);
}
