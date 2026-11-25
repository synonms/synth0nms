#include "GainStageComponent.h"

#include "UiHelpers.h"

GainStageComponent::GainStageComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    UiHelpers::configureRotarySlider(m_gainSlider);
    addAndMakeVisible(m_gainSlider);

    UiHelpers::configureLabel(m_gainLabel);
    addAndMakeVisible(m_gainLabel);

    UiHelpers::configureRotarySlider(m_panSlider);
    addAndMakeVisible(m_panSlider);

    UiHelpers::configureLabel(m_panLabel);
    addAndMakeVisible(m_panLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_gainAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::gain, m_gainSlider);
    m_panAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::pan, m_panSlider);
}

void GainStageComponent::paint(juce::Graphics& graphics)
{
    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(getLocalBounds().toFloat(), UiHelpers::Layout::defaultCornerRadius, 1.0);
}

void GainStageComponent::resized()
{
    /*
    ---------------
    !      |      !
    |  []  |  []  |
    |  ()  |  ()  |
    | PAN  | GAIN |
    ---------------
    */

    const auto bounds = getLocalBounds().reduced(UiHelpers::Layout::defaultPadding);
    const auto columnWidth = bounds.getWidth() / 2;
    const auto labelY = bounds.getHeight() - UiHelpers::Layout::defaultFooterHeight;
    const auto panCenterX = bounds.getX() + (columnWidth / 2);
    const auto gainCenterX = panCenterX + columnWidth;

    m_panSlider.setBounds(panCenterX - UiHelpers::Controls::defaultRotarySliderOffsetX, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultRotarySliderWidth, UiHelpers::Controls::defaultRotarySliderHeight);
    m_gainSlider.setBounds(gainCenterX - UiHelpers::Controls::defaultLinearSliderOffset, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultRotarySliderWidth, UiHelpers::Controls::defaultRotarySliderHeight);

    m_panLabel.setBounds(bounds.getX(), labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
    m_gainLabel.setBounds(columnWidth, labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
}
