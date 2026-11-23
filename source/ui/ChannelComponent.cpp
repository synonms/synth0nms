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
    UiHelpers::configureToggleButton(m_isEnabledButton, "O");
    m_isEnabledButton.setState(isEnabledByDefault ? juce::Button::ButtonState::buttonDown : juce::Button::ButtonState::buttonNormal);
    addAndMakeVisible(m_isEnabledButton);

    UiHelpers::configureTitleLabel(m_titleLabel);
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
    auto bounds = getLocalBounds().reduced(UiHelpers::Layout::defaultPadding / 2).toFloat();
    const auto sidebarBounds = bounds.removeFromLeft(UiHelpers::Layout::defaultSidebarWidth - UiHelpers::Layout::defaultPadding);

    graphics.setColour(juce::Colours::ivory);
    graphics.fillRoundedRectangle(bounds, UiHelpers::Layout::defaultCornerRadius);

    graphics.setColour(juce::Colours::darkgrey);
    graphics.fillRoundedRectangle(sidebarBounds, UiHelpers::Layout::defaultCornerRadius);
}

void ChannelComponent::resized()
{
    /*
    -----------------------------------------
    | [x] | LFO | OSC | FILTER | ADSR | AMP |
    -----------------------------------------
       0     4      3       2      1     1
    */

    auto bounds = getLocalBounds().reduced(UiHelpers::Layout::defaultPadding);

    const auto columnWidth = (bounds.getWidth() - UiHelpers::Layout::defaultSidebarWidth) / 11;
    const auto buttonSize = UiHelpers::Layout::defaultSidebarWidth - (UiHelpers::Layout::defaultPadding * 2);

    m_isEnabledButton.setBounds(UiHelpers::Layout::defaultPadding, UiHelpers::Layout::defaultPadding, buttonSize, buttonSize);
    m_titleLabel.setBounds(200, 200, 200, UiHelpers::Layout::defaultSidebarWidth);

    m_lfoComponent.setBounds(bounds.getX() + UiHelpers::Layout::defaultSidebarWidth, bounds.getY(), columnWidth, bounds.getHeight());
    m_oscillatorComponent.setBounds(m_lfoComponent.getRight(), m_lfoComponent.getY(), columnWidth * 4, bounds.getHeight());
    m_filterComponent.setBounds(m_oscillatorComponent.getRight(), m_oscillatorComponent.getY(), columnWidth * 3, bounds.getHeight());
    m_adsrComponent.setBounds(m_filterComponent.getRight(), m_filterComponent.getY(), columnWidth * 2, bounds.getHeight());
    m_gainStageComponent.setBounds(m_adsrComponent.getRight(), m_adsrComponent.getY(), columnWidth, bounds.getHeight());
}
