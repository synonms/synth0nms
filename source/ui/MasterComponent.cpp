#include "MasterComponent.h"

#include "UiHelpers.h"

MasterComponent::MasterComponent(Synth0nmsAudioProcessor& audioProcessor)
    : m_meterComponent(audioProcessor)
{
    UiHelpers::configureTitleLabel(m_titleLabel);
    addAndMakeVisible(m_titleLabel);

    UiHelpers::configureVerticalSlider(m_gainSlider);
    addAndMakeVisible(m_gainSlider);

    UiHelpers::configureLabel(m_gainLabel);
    addAndMakeVisible(m_gainLabel);

    addAndMakeVisible(m_meterComponent);

    Synth0nmsState& state = audioProcessor.getState();

    m_masterGainAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::masterGain, m_gainSlider);
}

void MasterComponent::paint(juce::Graphics& graphics)
{
    auto bounds = getLocalBounds().toFloat();
    const auto bodyBounds = bounds.removeFromBottom(bounds.getHeight() - UiHelpers::Layout::defaultChromeThickness);

    graphics.setColour(juce::Colours::darkgrey);
    graphics.fillRoundedRectangle(bounds, UiHelpers::Layout::defaultCornerRadius);

    graphics.setColour(juce::Colours::ivory);
    graphics.fillRoundedRectangle(bodyBounds, UiHelpers::Layout::defaultCornerRadius);

    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(bounds, UiHelpers::Layout::defaultCornerRadius, 1.0);
}

void MasterComponent::resized()
{
    auto bounds = getLocalBounds();
    const auto bodyBounds = bounds.removeFromBottom(bounds.getHeight() - UiHelpers::Layout::defaultChromeThickness);
    const auto gainSliderHeight = bodyBounds.getHeight() / 2;
    const auto meterX = bodyBounds.getWidth() - UiHelpers::Layout::defaultPadding - UiHelpers::Controls::defaultMeterThickness;

    m_titleLabel.setBounds(bounds.getX(), bounds.getY(), bounds.getWidth(), UiHelpers::Layout::defaultChromeThickness);

    m_gainSlider.setBounds(bodyBounds.getX() + UiHelpers::Layout::defaultPadding, bodyBounds.getY() + UiHelpers::Layout::defaultPadding, UiHelpers::Controls::defaultLinearSliderThickness, gainSliderHeight);
    m_gainLabel.setBounds(m_gainSlider.getX(), m_gainSlider.getBottom() + UiHelpers::Layout::defaultPadding, UiHelpers::Controls::defaultRotarySliderWidth, UiHelpers::Controls::defaultRotarySliderHeight);

    m_meterComponent.setBounds(meterX, bodyBounds.getY() + UiHelpers::Layout::defaultPadding, UiHelpers::Controls::defaultMeterThickness, bodyBounds.getHeight() - (UiHelpers::Layout::defaultPadding * 2));
}
