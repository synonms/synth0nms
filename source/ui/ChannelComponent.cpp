#include "ChannelComponent.h"

#include "Synth0nmsLookAndFeel.h"
#include "../processing/Synth0nmsState.h"

ChannelComponent::ChannelComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix, const bool isEnabledByDefault)
    : m_lfoComponent(audioProcessor, parameterPrefix)
    , m_oscillatorComponent(audioProcessor, parameterPrefix)
    , m_filterComponent(audioProcessor, parameterPrefix)
    , m_adsrComponent(audioProcessor, parameterPrefix)
    , m_gainStageComponent(audioProcessor, parameterPrefix)
{
    Synth0nmsLookAndFeel::configureToggleButton(m_isEnabledButton, "O");
    m_isEnabledButton.setState(isEnabledByDefault ? juce::Button::ButtonState::buttonDown : juce::Button::ButtonState::buttonNormal);
    addAndMakeVisible(m_isEnabledButton);

    Synth0nmsLookAndFeel::configureTitleLabel(m_lfoLabel);
    addAndMakeVisible(m_lfoLabel);
    Synth0nmsLookAndFeel::configureTitleLabel(m_oscLabel);
    addAndMakeVisible(m_oscLabel);
    Synth0nmsLookAndFeel::configureTitleLabel(m_filterLabel);
    addAndMakeVisible(m_filterLabel);
    Synth0nmsLookAndFeel::configureTitleLabel(m_adsrLabel);
    addAndMakeVisible(m_adsrLabel);
    Synth0nmsLookAndFeel::configureTitleLabel(m_gainLabel);
    addAndMakeVisible(m_gainLabel);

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
    const auto bounds = getLocalBounds().toFloat();
    auto boundsWithoutChrome = getLocalBounds().toFloat();
    boundsWithoutChrome.removeFromLeft(static_cast<float>(Synth0nmsLookAndFeel::Layout::chromeThickness()));
    boundsWithoutChrome.removeFromTop(static_cast<float>(Synth0nmsLookAndFeel::Layout::chromeThickness()));

    graphics.fillAll(juce::Colours::darkgrey);

    graphics.setColour(juce::Colours::ivory.darker());
    graphics.fillRoundedRectangle(boundsWithoutChrome, Synth0nmsLookAndFeel::Layout::cornerRadius());

    boundsWithoutChrome.removeFromBottom(static_cast<float>(Synth0nmsLookAndFeel::Layout::footerHeight()));

    graphics.setColour(juce::Colours::ivory);
    graphics.fillRoundedRectangle(boundsWithoutChrome, Synth0nmsLookAndFeel::Layout::cornerRadius());

    graphics.setColour(juce::Colours::darkgrey.darker());
    graphics.drawRoundedRectangle(bounds, Synth0nmsLookAndFeel::Layout::cornerRadius(), 4.0f);
}

void ChannelComponent::resized()
{
    /*
    -----------------------------------------
    | [x] | LFO | OSC | FILTER | ADSR | AMP |
    -----------------------------------------
       0     1     2      2       4      2
    */

    const auto bounds = getLocalBounds();
    auto bodyBounds = bounds;
    bodyBounds.removeFromLeft(Synth0nmsLookAndFeel::Layout::chromeThickness());
    bodyBounds.removeFromTop(Synth0nmsLookAndFeel::Layout::chromeThickness());

    const auto columnWidth = bodyBounds.getWidth() / 11;
    const auto buttonSize = Synth0nmsLookAndFeel::Layout::chromeThickness() - (Synth0nmsLookAndFeel::Layout::padding() * 2);

    m_isEnabledButton.setBounds(Synth0nmsLookAndFeel::Layout::padding(), Synth0nmsLookAndFeel::Layout::padding(), buttonSize, buttonSize);

    m_lfoComponent.setBounds(bodyBounds.getX(), bodyBounds.getY(), columnWidth, bodyBounds.getHeight());
    m_lfoLabel.setBounds(m_lfoComponent.getX(), bounds.getY(), m_lfoComponent.getWidth(), Synth0nmsLookAndFeel::Layout::chromeThickness());

    m_oscillatorComponent.setBounds(m_lfoComponent.getRight(), m_lfoComponent.getY(), columnWidth * 2, bodyBounds.getHeight());
    m_oscLabel.setBounds(m_oscillatorComponent.getX(), bounds.getY(), m_oscillatorComponent.getWidth(), Synth0nmsLookAndFeel::Layout::chromeThickness());

    m_filterComponent.setBounds(m_oscillatorComponent.getRight(), m_oscillatorComponent.getY(), columnWidth * 2, bodyBounds.getHeight());
    m_filterLabel.setBounds(m_filterComponent.getX(), bounds.getY(), m_filterComponent.getWidth(), Synth0nmsLookAndFeel::Layout::chromeThickness());

    m_adsrComponent.setBounds(m_filterComponent.getRight(), m_filterComponent.getY(), columnWidth * 4, bodyBounds.getHeight());
    m_adsrLabel.setBounds(m_adsrComponent.getX(), bounds.getY(), m_adsrComponent.getWidth(), Synth0nmsLookAndFeel::Layout::chromeThickness());

    m_gainStageComponent.setBounds(m_adsrComponent.getRight(), m_adsrComponent.getY(), columnWidth * 2, bodyBounds.getHeight());
    m_gainLabel.setBounds(m_gainStageComponent.getX(), bounds.getY(), m_gainStageComponent.getWidth(), Synth0nmsLookAndFeel::Layout::chromeThickness());
}
