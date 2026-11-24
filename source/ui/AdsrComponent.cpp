#include "AdsrComponent.h"

#include "UiHelpers.h"

AdsrComponent::AdsrComponent(Synth0nmsAudioProcessor& audioProcessor, const juce::String& parameterPrefix)
{
    UiHelpers::configureVerticalSlider(m_attackSlider);
    addAndMakeVisible(m_attackSlider);

    UiHelpers::configureLabel(m_attackLabel);
    addAndMakeVisible(m_attackLabel);

    UiHelpers::configureVerticalSlider(m_decaySlider);
    addAndMakeVisible(m_decaySlider);

    UiHelpers::configureLabel(m_decayLabel);
    addAndMakeVisible(m_decayLabel);

    UiHelpers::configureVerticalSlider(m_sustainSlider);
    addAndMakeVisible(m_sustainSlider);

    UiHelpers::configureLabel(m_sustainLabel);
    addAndMakeVisible(m_sustainLabel);

    UiHelpers::configureVerticalSlider(m_releaseSlider);
    addAndMakeVisible(m_releaseSlider);

    UiHelpers::configureLabel(m_releaseLabel);
    addAndMakeVisible(m_releaseLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_attackAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::attack, m_attackSlider);
    m_decayAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::decay, m_decaySlider);
    m_sustainAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::sustain, m_sustainSlider);
    m_releaseAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::release, m_releaseSlider);
}

void AdsrComponent::paint(juce::Graphics& graphics)
{
    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(getLocalBounds().toFloat(), UiHelpers::Layout::defaultCornerRadius, 1.0);
}

void AdsrComponent::resized()
{
    const juce::Rectangle<int> bounds = getLocalBounds().reduced(UiHelpers::Layout::defaultPadding);
    const auto columnWidth = bounds.getWidth() / 4;
    const auto sliderHeight = bounds.getHeight() - UiHelpers::Layout::defaultHeaderHeight - UiHelpers::Layout::defaultFooterHeight - (UiHelpers::Layout::defaultPadding * 2);
    const auto labelY = bounds.getHeight() - UiHelpers::Layout::defaultFooterHeight;
    const auto attackCenterX = columnWidth / 2;
    const auto decayCenterX = attackCenterX + columnWidth;
    const auto sustainCenterX = decayCenterX + columnWidth;
    const auto releaseCenterX = sustainCenterX + columnWidth;

    m_attackSlider.setBounds (attackCenterX - UiHelpers::Controls::defaultLinearSliderOffset, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultLinearSliderThickness, sliderHeight);
    m_decaySlider.setBounds (decayCenterX - UiHelpers::Controls::defaultLinearSliderOffset, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultLinearSliderThickness, sliderHeight);
    m_sustainSlider.setBounds (sustainCenterX - UiHelpers::Controls::defaultLinearSliderOffset, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultLinearSliderThickness, sliderHeight);
    m_releaseSlider.setBounds (releaseCenterX - UiHelpers::Controls::defaultLinearSliderOffset, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultLinearSliderThickness, sliderHeight);

    m_attackLabel.setBounds(0, labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
    m_decayLabel.setBounds(columnWidth, labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
    m_sustainLabel.setBounds(columnWidth * 2, labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
    m_releaseLabel.setBounds(columnWidth * 3, labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
}
