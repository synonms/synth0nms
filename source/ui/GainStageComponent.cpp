#include "GainStageComponent.h"

#include "Synth0nmsLookAndFeel.h"
#include "utilities/ComponentLayout.h"

GainStageComponent::GainStageComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    Synth0nmsLookAndFeel::configureRotarySlider(m_gainSlider);
    addAndMakeVisible(m_gainSlider);

    Synth0nmsLookAndFeel::configureLabel(m_gainLabel);
    addAndMakeVisible(m_gainLabel);

    Synth0nmsLookAndFeel::configureRotarySlider(m_panSlider);
    addAndMakeVisible(m_panSlider);

    Synth0nmsLookAndFeel::configureLabel(m_panLabel);
    addAndMakeVisible(m_panLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_gainAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::gain, m_gainSlider);
    m_panAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::pan, m_panSlider);
}

void GainStageComponent::paint(juce::Graphics& graphics)
{
    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(getLocalBounds().toFloat(), Synth0nmsLookAndFeel::Layout::cornerRadius(), 1.0f);
}

void GainStageComponent::resized()
{
    Synth0nmsLookAndFeel::configureRotarySlider(m_gainSlider);
    Synth0nmsLookAndFeel::configureRotarySlider(m_panSlider);

    /*
    ---------------
    !      |      !
    |  []  |  []  |
    |  ()  |  ()  |
    | PAN  | GAIN |
    ---------------
    */

    const auto bounds = getLocalBounds();
    const auto layout = ComponentLayout(bounds.reduced(
        juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), bounds.getWidth() / 2),
        juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), bounds.getHeight() / 2)), 2);
    const auto col1Bounds = layout.getControlBlockBounds(0);
    const auto col2Bounds = layout.getControlBlockBounds(1);

    m_panSlider.setBounds(col1Bounds.getBodyBounds());
    m_gainSlider.setBounds(col2Bounds.getBodyBounds());

    m_panLabel.setBounds(col1Bounds.getLabelBounds());
    m_gainLabel.setBounds(col2Bounds.getLabelBounds());
}
