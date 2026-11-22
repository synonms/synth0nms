#include "GainStageComponent.h"

#include "UiHelpers.h"

GainStageComponent::GainStageComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    UiHelpers::configureVerticalSlider(m_gainSlider);
    addAndMakeVisible(m_gainSlider);

    Synth0nmsState& state = audioProcessor.getState();

    m_gainAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::gain, m_gainSlider);
}

void GainStageComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colours::orange);
    graphics.setColour(juce::Colours::black);
    graphics.drawRect(getLocalBounds());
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

    auto padding = 10;
    auto bounds = getLocalBounds().reduced(padding);
    auto headerHeight = bounds.getHeight() / 4;
    auto bodyHeight = bounds.getHeight() - headerHeight;

    m_gainSlider.setBounds(bounds.getX(), bounds.getY() + headerHeight, bounds.getWidth(), bodyHeight);
}
