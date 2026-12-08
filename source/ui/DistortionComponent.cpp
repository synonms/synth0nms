#include "DistortionComponent.h"

#include "Synth0nmsLookAndFeel.h"
#include "utilities/ComponentLayout.h"

DistortionComponent::DistortionComponent(Synth0nmsAudioProcessor& audioProcessor)
{
    Synth0nmsLookAndFeel::configureToggleButton(m_isEnabledButton, "O");
    m_isEnabledButton.setToggleState(false, juce::dontSendNotification);
    addAndMakeVisible(m_isEnabledButton);

    Synth0nmsLookAndFeel::configureTitleLabel(m_titleLabel);
    m_titleLabel.setInterceptsMouseClicks(false, false);
    addAndMakeVisible(m_titleLabel);

    Synth0nmsLookAndFeel::configureRotarySlider(m_driveSlider);
    addAndMakeVisible(m_driveSlider);
    Synth0nmsLookAndFeel::configureLabel(m_driveLabel);
    addAndMakeVisible(m_driveLabel);

    Synth0nmsLookAndFeel::configureRotarySlider(m_inertiaSlider);
    addAndMakeVisible(m_inertiaSlider);
    Synth0nmsLookAndFeel::configureLabel(m_inertiaLabel);
    addAndMakeVisible(m_inertiaLabel);

    Synth0nmsLookAndFeel::configureRotarySlider(m_dryWetSlider);
    addAndMakeVisible(m_dryWetSlider);
    Synth0nmsLookAndFeel::configureLabel(m_dryWetLabel);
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
    bodyBounds.removeFromTop(static_cast<float>(Synth0nmsLookAndFeel::Layout::chromeThickness()));

    graphics.fillAll(juce::Colours::darkgrey);

    graphics.setColour(juce::Colours::ivory);
    graphics.fillRoundedRectangle(bodyBounds, Synth0nmsLookAndFeel::Layout::cornerRadius());

    graphics.setColour(juce::Colours::darkgrey.darker());
    graphics.drawRoundedRectangle(bounds, Synth0nmsLookAndFeel::Layout::cornerRadius(), 4.0f);
}

void DistortionComponent::resized()
{
    Synth0nmsLookAndFeel::configureRotarySlider(m_driveSlider);
    Synth0nmsLookAndFeel::configureRotarySlider(m_inertiaSlider);
    Synth0nmsLookAndFeel::configureRotarySlider(m_dryWetSlider);

    const auto bounds = getLocalBounds();
    auto titleBounds = bounds;
    titleBounds.removeFromBottom(bounds.getHeight() - Synth0nmsLookAndFeel::Layout::chromeThickness());
    auto bodyBounds = bounds;
    bodyBounds.removeFromTop(Synth0nmsLookAndFeel::Layout::chromeThickness());

    const auto layout = ComponentLayout(bodyBounds.reduced(
        juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), bodyBounds.getWidth() / 2),
        juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), bodyBounds.getHeight() / 2)), 3);
    const auto driveBounds = layout.getControlBlockBounds(0);
    const auto inertiaBounds = layout.getControlBlockBounds(1);
    const auto mixBounds = layout.getControlBlockBounds(2);
    const auto buttonSize = Synth0nmsLookAndFeel::Layout::chromeThickness()
                          - (Synth0nmsLookAndFeel::Layout::padding() * 2);

    m_isEnabledButton.setBounds(
        titleBounds.getX() + Synth0nmsLookAndFeel::Layout::padding(),
        titleBounds.getY() + Synth0nmsLookAndFeel::Layout::padding(),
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
