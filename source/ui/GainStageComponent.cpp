#include "GainStageComponent.h"

#include "UiHelpers.h"

GainStageComponent::GainStageComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    UiHelpers::configureVerticalSlider(m_gainSlider);
    addAndMakeVisible(m_gainSlider);

    UiHelpers::configureLabel(m_gainLabel);
    addAndMakeVisible(m_gainLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_gainAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::gain, m_gainSlider);
}

void GainStageComponent::paint(juce::Graphics& graphics)
{
    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(getLocalBounds().toFloat(), UiHelpers::Layout::defaultCornerRadius, 1.0);
}

void GainStageComponent::resized()
{
    /*
    --------
    | GAIN |
    |  ^   |
    |  v   |
    --------
    */

    const auto bounds = getLocalBounds().reduced(UiHelpers::Layout::defaultPadding);
    const auto gainCenterX = bounds.getX() + (bounds.getWidth() / 2);
    const auto sliderHeight = bounds.getHeight() - UiHelpers::Layout::defaultHeaderHeight - UiHelpers::Layout::defaultFooterHeight - (UiHelpers::Layout::defaultPadding * 2);
    const auto labelY = bounds.getHeight() - UiHelpers::Layout::defaultFooterHeight;

    m_gainSlider.setBounds(gainCenterX - UiHelpers::Controls::defaultLinearSliderOffset, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultLinearSliderThickness, sliderHeight);
    m_gainLabel.setBounds(bounds.getX(), labelY, bounds.getWidth(), UiHelpers::Layout::defaultFooterHeight);
}
