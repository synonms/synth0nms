#include "DistortionComponent.h"

#include "UiHelpers.h"
#include "utilities/ComponentLayout.h"

DistortionComponent::DistortionComponent(Synth0nmsAudioProcessor& audioProcessor)
{
    UiHelpers::configureToggleButton(m_isEnabledButton, "O");
    m_isEnabledButton.setToggleState(false, juce::dontSendNotification);
    addAndMakeVisible(m_isEnabledButton);

    UiHelpers::configureTitleLabel(m_titleLabel);
    m_titleLabel.setInterceptsMouseClicks(false, false);
    addAndMakeVisible(m_titleLabel);

    UiHelpers::configureRotarySlider(m_driveSlider);
    addAndMakeVisible(m_driveSlider);
    UiHelpers::configureLabel(m_driveLabel);
    addAndMakeVisible(m_driveLabel);

    UiHelpers::configureRotarySlider(m_inertiaSlider);
    addAndMakeVisible(m_inertiaSlider);
    UiHelpers::configureLabel(m_inertiaLabel);
    addAndMakeVisible(m_inertiaLabel);

    UiHelpers::configureRotarySlider(m_dryWetSlider);
    addAndMakeVisible(m_dryWetSlider);
    UiHelpers::configureLabel(m_dryWetLabel);
    addAndMakeVisible(m_dryWetLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_isEnabledAttachment = state.addButtonAttachment(
        Synth0nmsState::ParameterIds::distortionEnabled, m_isEnabledButton);
    m_driveAttachment = state.addSliderAttachment(
        Synth0nmsState::ParameterIds::distortionDrive, m_driveSlider);
    m_inertiaAttachment = state.addSliderAttachment(
        Synth0nmsState::ParameterIds::distortionInertia, m_inertiaSlider);
    m_dryWetAttachment = state.addSliderAttachment(
        Synth0nmsState::ParameterIds::distortionDryWet, m_dryWetSlider);
}

void DistortionComponent::paint(juce::Graphics& graphics)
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

void DistortionComponent::resized()
{
    UiHelpers::configureRotarySlider(m_driveSlider);
    UiHelpers::configureRotarySlider(m_inertiaSlider);
    UiHelpers::configureRotarySlider(m_dryWetSlider);

    const auto bounds = getLocalBounds();
    auto titleBounds = bounds;
    titleBounds.removeFromBottom(bounds.getHeight() - UiHelpers::Layout::chromeThickness());
    auto bodyBounds = bounds;
    bodyBounds.removeFromTop(UiHelpers::Layout::chromeThickness());

    const auto layout = ComponentLayout(bodyBounds.reduced(
        juce::jmin(UiHelpers::Layout::padding(), bodyBounds.getWidth() / 2),
        juce::jmin(UiHelpers::Layout::padding(), bodyBounds.getHeight() / 2)), 3);
    const auto driveBounds = layout.getControlBlockBounds(0);
    const auto inertiaBounds = layout.getControlBlockBounds(1);
    const auto mixBounds = layout.getControlBlockBounds(2);
    const auto buttonSize = UiHelpers::Layout::chromeThickness()
                          - (UiHelpers::Layout::padding() * 2);

    m_isEnabledButton.setBounds(
        titleBounds.getX() + UiHelpers::Layout::padding(),
        titleBounds.getY() + UiHelpers::Layout::padding(),
        buttonSize,
        buttonSize);

    m_titleLabel.setBounds(titleBounds);

    m_driveSlider.setBounds(driveBounds.getBodyBounds());
    m_driveLabel.setBounds(driveBounds.getLabelBounds());

    m_inertiaSlider.setBounds(inertiaBounds.getBodyBounds());
    m_inertiaLabel.setBounds(inertiaBounds.getLabelBounds());

    m_dryWetSlider.setBounds(mixBounds.getBodyBounds());
    m_dryWetLabel.setBounds(mixBounds.getLabelBounds());
}
