#include "ReverbComponent.h"

#include "UiHelpers.h"
#include "utilities/ComponentLayout.h"

ReverbComponent::ReverbComponent(Synth0nmsAudioProcessor& audioProcessor)
{
    UiHelpers::configureToggleButton(m_isEnabledButton, "O");
    m_isEnabledButton.setToggleState(false, juce::dontSendNotification);
    addAndMakeVisible(m_isEnabledButton);

    UiHelpers::configureTitleLabel(m_titleLabel);
    m_titleLabel.setInterceptsMouseClicks(false, false);
    addAndMakeVisible(m_titleLabel);

    UiHelpers::configureRotarySlider(m_dryWetSlider);
    addAndMakeVisible(m_dryWetSlider);
    UiHelpers::configureLabel(m_dryWetLabel);
    addAndMakeVisible(m_dryWetLabel);

    UiHelpers::configureRotarySlider(m_sizeSlider);
    addAndMakeVisible(m_sizeSlider);
    UiHelpers::configureLabel(m_sizeLabel);
    addAndMakeVisible(m_sizeLabel);

    UiHelpers::configureRotarySlider(m_densitySlider);
    addAndMakeVisible(m_densitySlider);
    UiHelpers::configureLabel(m_densityLabel);
    addAndMakeVisible(m_densityLabel);

    UiHelpers::configureRotarySlider(m_colourSlider);
    addAndMakeVisible(m_colourSlider);
    UiHelpers::configureLabel(m_colourLabel);
    addAndMakeVisible(m_colourLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_isEnabledAttachment = state.addButtonAttachment(Synth0nmsState::ParameterIds::reverbEnabled, m_isEnabledButton);
    m_dryWetAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::reverbDryWet, m_dryWetSlider);
    m_sizeAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::reverbSize, m_sizeSlider);
    m_densityAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::reverbDensity, m_densitySlider);
    m_colourAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::reverbColour, m_colourSlider);
}

void ReverbComponent::paint(juce::Graphics& graphics)
{
    const auto bounds = getLocalBounds().toFloat();
    auto bodyBounds = bounds;
    bodyBounds.removeFromTop(static_cast<float>(UiHelpers::Layout::chromeThickness()));

    graphics.fillAll(juce::Colours::darkgrey);

    graphics.setColour(juce::Colours::ivory);
    graphics.fillRoundedRectangle(bodyBounds, UiHelpers::Layout::cornerRadius());

    graphics.setColour(juce::Colours::darkgrey.darker());
    graphics.drawRoundedRectangle(bounds, UiHelpers::Layout::cornerRadius(), 4.0f);
}

void ReverbComponent::resized()
{
    UiHelpers::configureRotarySlider(m_dryWetSlider);
    UiHelpers::configureRotarySlider(m_sizeSlider);
    UiHelpers::configureRotarySlider(m_densitySlider);
    UiHelpers::configureRotarySlider(m_colourSlider);

    const auto bounds = getLocalBounds();
    auto titleBounds = bounds;
    titleBounds.removeFromBottom(bounds.getHeight() - UiHelpers::Layout::chromeThickness());
    auto bodyBounds = bounds;
    bodyBounds.removeFromTop(UiHelpers::Layout::chromeThickness());

    const auto layout = ComponentLayout(bodyBounds.reduced(
    juce::jmin(UiHelpers::Layout::padding(), bodyBounds.getWidth() / 2),
    juce::jmin(UiHelpers::Layout::padding(), bodyBounds.getHeight() / 2)), 4);
    const auto col1Bounds = layout.getControlBlockBounds(0);
    const auto col2Bounds = layout.getControlBlockBounds(1);
    const auto col3Bounds = layout.getControlBlockBounds(2);
    const auto col4Bounds = layout.getControlBlockBounds(3);
    const auto buttonSize = UiHelpers::Layout::chromeThickness() - (UiHelpers::Layout::padding() * 2);

    m_isEnabledButton.setBounds(
        titleBounds.getX() + UiHelpers::Layout::padding(),
        titleBounds.getY() + UiHelpers::Layout::padding(),
        buttonSize,
        buttonSize);

    m_titleLabel.setBounds(titleBounds);

    m_dryWetSlider.setBounds(col1Bounds.getBodyBounds());
    m_dryWetLabel.setBounds(col1Bounds.getLabelBounds());

    m_sizeSlider.setBounds(col2Bounds.getBodyBounds());
    m_sizeLabel.setBounds(col2Bounds.getLabelBounds());

    m_densitySlider.setBounds(col3Bounds.getBodyBounds());
    m_densityLabel.setBounds(col3Bounds.getLabelBounds());

    m_colourSlider.setBounds(col4Bounds.getBodyBounds());
    m_colourLabel.setBounds(col4Bounds.getLabelBounds());
}
