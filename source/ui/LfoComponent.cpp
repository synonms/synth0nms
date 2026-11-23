#include "LfoComponent.h"

#include "UiHelpers.h"

LfoComponent::LfoComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    const juce::StringArray functions { "Sine", "Sawtooth", "Square", "Triangle" };
    m_waveformComboBox.addItemList(functions, 1);
    addAndMakeVisible(m_waveformComboBox);

    UiHelpers::configureRotarySlider(m_frequencySlider);
    addAndMakeVisible(m_frequencySlider);

    UiHelpers::configureLabel(m_frequencyLabel);
    addAndMakeVisible(m_frequencyLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_waveformAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoWaveform, m_waveformComboBox);
    m_frequencyAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoFrequency, m_frequencySlider);
}

void LfoComponent::paint(juce::Graphics& graphics)
{
//    graphics.setColour(juce::Colours::ivory);
//    graphics.fillRoundedRectangle(getLocalBounds().toFloat(), UiHelpers::Layout::defaultCornerRadius);
    graphics.setColour(juce::Colours::black);
    graphics.drawRoundedRectangle(getLocalBounds().toFloat(), UiHelpers::Layout::defaultCornerRadius, 1.0);
}

void LfoComponent::resized()
{
    /*
    ------------
    | WAVEFORM |
    |    []    |
    |    ()    |
    |   FREQ   |
    ------------
    */

    const auto bounds = getLocalBounds().reduced(UiHelpers::Layout::defaultPadding);
    const auto centerX = bounds.getX() + (bounds.getWidth() / 2);
    const auto labelY = bounds.getHeight() - UiHelpers::Layout::defaultFooterHeight;

    m_waveformComboBox.setBounds(bounds.getX(), bounds.getY(), bounds.getWidth(), UiHelpers::Controls::defaultComboBoxHeight);
    m_frequencySlider.setBounds(centerX - UiHelpers::Controls::defaultRotarySliderOffsetX, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultRotarySliderWidth, UiHelpers::Controls::defaultRotarySliderHeight);
    m_frequencyLabel.setBounds(bounds.getX(), labelY, bounds.getWidth(), UiHelpers::Layout::defaultFooterHeight);
}
