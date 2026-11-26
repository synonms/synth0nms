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

    UiHelpers::configureToggleButton(m_hasKeyboardButton, "K");
    m_hasKeyboardButton.setState(juce::Button::ButtonState::buttonDown);
    addAndMakeVisible(m_hasKeyboardButton);

    UiHelpers::configureTitleLabel(m_lfoLabel);
    addAndMakeVisible(m_lfoLabel);
    UiHelpers::configureTitleLabel(m_oscLabel);
    addAndMakeVisible(m_oscLabel);
    UiHelpers::configureTitleLabel(m_filterLabel);
    addAndMakeVisible(m_filterLabel);
    UiHelpers::configureTitleLabel(m_adsrLabel);
    addAndMakeVisible(m_adsrLabel);
    UiHelpers::configureTitleLabel(m_gainLabel);
    addAndMakeVisible(m_gainLabel);

    addAndMakeVisible(m_lfoComponent);
    addAndMakeVisible(m_oscillatorComponent);
    addAndMakeVisible(m_filterComponent);
    addAndMakeVisible(m_adsrComponent);
    addAndMakeVisible(m_gainStageComponent);

    Synth0nmsState& state = audioProcessor.getState();

    m_isEnabledAttachment = state.addButtonAttachment(parameterPrefix + Synth0nmsState::ParameterIds::isEnabled, m_isEnabledButton);
    m_hasKeyboardAttachment = state.addButtonAttachment(parameterPrefix + Synth0nmsState::ParameterIds::hasKeyboard, m_hasKeyboardButton);
}

void ChannelComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colours::darkgrey);

    auto boundsWithoutChrome = getLocalBounds().toFloat();
    boundsWithoutChrome.removeFromLeft(UiHelpers::Layout::defaultChromeThickness);
    boundsWithoutChrome.removeFromTop(UiHelpers::Layout::defaultChromeThickness);

    graphics.setColour(juce::Colours::ivory.darker());
    graphics.fillRoundedRectangle(boundsWithoutChrome, UiHelpers::Layout::defaultCornerRadius);

    boundsWithoutChrome.removeFromBottom(UiHelpers::Layout::defaultFooterHeight);

    graphics.setColour(juce::Colours::ivory);
    graphics.fillRoundedRectangle(boundsWithoutChrome, UiHelpers::Layout::defaultCornerRadius);
}

void ChannelComponent::resized()
{
    /*
    -----------------------------------------
    | [x] | LFO | OSC | FILTER | ADSR | AMP |
    -----------------------------------------
       0     1     3      2       4      2
    */

    const auto bounds = getLocalBounds();
    auto bodyBounds = bounds;
    bodyBounds.removeFromLeft(UiHelpers::Layout::defaultChromeThickness);
    bodyBounds.removeFromTop(UiHelpers::Layout::defaultChromeThickness);

    const auto columnWidth = bodyBounds.getWidth() / 12;
    const auto buttonSize = UiHelpers::Layout::defaultChromeThickness - (UiHelpers::Layout::defaultPadding * 2);

    m_isEnabledButton.setBounds(UiHelpers::Layout::defaultPadding, UiHelpers::Layout::defaultPadding, buttonSize, buttonSize);
    m_hasKeyboardButton.setBounds(UiHelpers::Layout::defaultPadding, m_isEnabledButton.getBottom() + UiHelpers::Layout::defaultPadding, buttonSize, buttonSize);


    m_lfoComponent.setBounds(bodyBounds.getX(), bodyBounds.getY(), columnWidth, bodyBounds.getHeight());
    m_lfoLabel.setBounds(m_lfoComponent.getX(), bounds.getY(), m_lfoComponent.getWidth(), UiHelpers::Layout::defaultChromeThickness);

    m_oscillatorComponent.setBounds(m_lfoComponent.getRight(), m_lfoComponent.getY(), columnWidth * 3, bodyBounds.getHeight());
    m_oscLabel.setBounds(m_oscillatorComponent.getX(), bounds.getY(), m_oscillatorComponent.getWidth(), UiHelpers::Layout::defaultChromeThickness);

    m_filterComponent.setBounds(m_oscillatorComponent.getRight(), m_oscillatorComponent.getY(), columnWidth * 2, bodyBounds.getHeight());
    m_filterLabel.setBounds(m_filterComponent.getX(), bounds.getY(), m_filterComponent.getWidth(), UiHelpers::Layout::defaultChromeThickness);

    m_adsrComponent.setBounds(m_filterComponent.getRight(), m_filterComponent.getY(), columnWidth * 4, bodyBounds.getHeight());
    m_adsrLabel.setBounds(m_adsrComponent.getX(), bounds.getY(), m_adsrComponent.getWidth(), UiHelpers::Layout::defaultChromeThickness);

    m_gainStageComponent.setBounds(m_adsrComponent.getRight(), m_adsrComponent.getY(), columnWidth * 2, bodyBounds.getHeight());
    m_gainLabel.setBounds(m_gainStageComponent.getX(), bounds.getY(), m_gainStageComponent.getWidth(), UiHelpers::Layout::defaultChromeThickness);
}
