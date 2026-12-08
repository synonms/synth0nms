#include "DelayComponent.h"

#include "Synth0nmsLookAndFeel.h"
#include "utilities/ComponentLayout.h"

DelayComponent::DelayComponent(Synth0nmsAudioProcessor& audioProcessor)
{
    Synth0nmsLookAndFeel::configureToggleButton(m_isEnabledButton, "O");
    m_isEnabledButton.setToggleState(false, juce::dontSendNotification);
    addAndMakeVisible(m_isEnabledButton);

    Synth0nmsLookAndFeel::configureTitleLabel(m_titleLabel);
    m_titleLabel.setInterceptsMouseClicks(false, false);
    addAndMakeVisible(m_titleLabel);

    Synth0nmsLookAndFeel::configureRotarySlider(m_dryWetSlider);
    addAndMakeVisible(m_dryWetSlider);
    Synth0nmsLookAndFeel::configureLabel(m_dryWetLabel);
    addAndMakeVisible(m_dryWetLabel);

    Synth0nmsLookAndFeel::configureRotarySlider(m_delayTimeSlider);
    addAndMakeVisible(m_delayTimeSlider);
    Synth0nmsLookAndFeel::configureLabel(m_delayTimeLabel);
    addAndMakeVisible(m_delayTimeLabel);

    Synth0nmsLookAndFeel::configureRotarySlider(m_feedbackSlider);
    addAndMakeVisible(m_feedbackSlider);
    Synth0nmsLookAndFeel::configureLabel(m_feedbackLabel);
    addAndMakeVisible(m_feedbackLabel);

    Synth0nmsLookAndFeel::configureRotarySlider(m_rateSlider);
    addAndMakeVisible(m_rateSlider);
    Synth0nmsLookAndFeel::configureLabel(m_rateLabel);
    addAndMakeVisible(m_rateLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_isEnabledAttachment = state.addButtonAttachment(Synth0nmsState::ParameterIds::delayEnabled, m_isEnabledButton);
    m_dryWetAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::delayDryWet, m_dryWetSlider);
    m_delayTimeAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::delayTime, m_delayTimeSlider);
    m_feedbackAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::delayFeedback, m_feedbackSlider);
    m_rateAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::delayRate, m_rateSlider);
}

void DelayComponent::paint(juce::Graphics& graphics)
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

void DelayComponent::resized()
{
    Synth0nmsLookAndFeel::configureRotarySlider(m_dryWetSlider);
    Synth0nmsLookAndFeel::configureRotarySlider(m_delayTimeSlider);
    Synth0nmsLookAndFeel::configureRotarySlider(m_feedbackSlider);
    Synth0nmsLookAndFeel::configureRotarySlider(m_rateSlider);

    const auto bounds = getLocalBounds();
    auto titleBounds = bounds;
    titleBounds.removeFromBottom(bounds.getHeight() - Synth0nmsLookAndFeel::Layout::chromeThickness());
    auto bodyBounds = bounds;
    bodyBounds.removeFromTop(Synth0nmsLookAndFeel::Layout::chromeThickness());

    const auto layout = ComponentLayout(bodyBounds.reduced(
        juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), bodyBounds.getWidth() / 2),
        juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), bodyBounds.getHeight() / 2)), 4);
    const auto col1Bounds = layout.getControlBlockBounds(0);
    const auto col2Bounds = layout.getControlBlockBounds(1);
    const auto col3Bounds = layout.getControlBlockBounds(2);
    const auto col4Bounds = layout.getControlBlockBounds(3);
    const auto buttonSize = Synth0nmsLookAndFeel::Layout::chromeThickness() - (Synth0nmsLookAndFeel::Layout::padding() * 2);

    m_isEnabledButton.setBounds(
        titleBounds.getX() + Synth0nmsLookAndFeel::Layout::padding(),
        titleBounds.getY() + Synth0nmsLookAndFeel::Layout::padding(),
        buttonSize,
        buttonSize);

    m_titleLabel.setBounds(titleBounds);

    m_dryWetSlider.setBounds(col1Bounds.getBodyBounds());
    m_dryWetLabel.setBounds(col1Bounds.getLabelBounds());

    m_delayTimeSlider.setBounds(col2Bounds.getBodyBounds());
    m_delayTimeLabel.setBounds(col2Bounds.getLabelBounds());

    m_feedbackSlider.setBounds(col3Bounds.getBodyBounds());
    m_feedbackLabel.setBounds(col3Bounds.getLabelBounds());

    m_rateSlider.setBounds(col4Bounds.getBodyBounds());
    m_rateLabel.setBounds(col4Bounds.getLabelBounds());
}
