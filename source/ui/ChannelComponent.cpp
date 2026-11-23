#include "ChannelComponent.h"

#include "UiHelpers.h"
#include "../processing/Synth0nmsState.h"

ChannelComponent::ChannelComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix, const bool isEnabledByDefault)
    : m_lfoComponent(audioProcessor, parameterPrefix)
    , m_oscillatorComponent(audioProcessor, parameterPrefix)
    , m_filterComponent(audioProcessor, parameterPrefix)
    , m_adsrComponent(audioProcessor, parameterPrefix)
    , m_gainStageComponent(audioProcessor, parameterPrefix)
{
    UiHelpers::configureToggleButton(m_isEnabledButton, "Enabled");
    m_isEnabledButton.setState(isEnabledByDefault ? juce::Button::ButtonState::buttonDown : juce::Button::ButtonState::buttonNormal);
    addAndMakeVisible(m_isEnabledButton);

    addAndMakeVisible(m_titleLabel);

    addAndMakeVisible(m_lfoComponent);
    addAndMakeVisible(m_oscillatorComponent);
    addAndMakeVisible(m_filterComponent);
    addAndMakeVisible(m_adsrComponent);
    addAndMakeVisible(m_gainStageComponent);

    Synth0nmsState& state = audioProcessor.getState();

    m_isEnabledAttachment = state.addButtonAttachment(parameterPrefix + Synth0nmsState::ParameterIds::isEnabled, m_isEnabledButton);
}

void ChannelComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colours::ivory);
    graphics.setColour(juce::Colours::darkgrey);
    graphics.fillRoundedRectangle(getLocalBounds().removeFromTop(UiHelpers::defaultTitleBarHeight).toFloat(), UiHelpers::defaultCornerSize);
}

void ChannelComponent::resized()
{
    /*
    -----------------------------------
    | ENABLED [x] CHANNEL N           |
    -----------------------------------
    | LFO | OSC | FILTER | ADSR | AMP |
    -----------------------------------
       1     2      1       2      1
    */

    const auto bounds = getLocalBounds();
    const auto padding = 10;
    const auto headerHeight = bounds.getHeight() / 5;
    const auto bodyHeight = bounds.getHeight() - headerHeight;
    const auto columnWidth = bounds.getWidth() / 7;

    m_isEnabledButton.setBounds(bounds.getX() + padding, bounds.getY() + padding, headerHeight * 4, headerHeight - (padding * 2));
    m_titleLabel.setBounds(m_isEnabledButton.getRight() + padding, m_isEnabledButton.getY(), bounds.getWidth() - m_isEnabledButton.getWidth() - padding, m_isEnabledButton.getHeight());

    m_lfoComponent.setBounds(bounds.getX(), bounds.getY() + headerHeight, columnWidth, bodyHeight);
    m_oscillatorComponent.setBounds(m_lfoComponent.getRight(), m_lfoComponent.getY(), columnWidth * 2, bodyHeight);
    m_filterComponent.setBounds(m_oscillatorComponent.getRight(), m_oscillatorComponent.getY(), columnWidth, bodyHeight);
    m_adsrComponent.setBounds(m_filterComponent.getRight(), m_filterComponent.getY(), columnWidth * 2, bodyHeight);
    m_gainStageComponent.setBounds(m_adsrComponent.getRight(), m_adsrComponent.getY(), columnWidth, bodyHeight);
}
