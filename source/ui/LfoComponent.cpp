#include "LfoComponent.h"

#include "UiHelpers.h"
#include "utilities/ComponentLayout.h"
#include "utilities/ControlBlockLayout.h"

LfoComponent::LfoComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    const juce::StringArray functions { "Sine", "Sawtooth", "Square", "Triangle" };
    m_waveformComboBox.addItemList(functions, 1);
    addAndMakeVisible(m_waveformComboBox);

    UiHelpers::configureRotarySlider(m_frequencySlider);
    addAndMakeVisible(m_frequencySlider);

    UiHelpers::configureLabel(m_frequencyLabel);
    addAndMakeVisible(m_frequencyLabel);

    UiHelpers::configureLabel(m_lfoModLabel);
    addAndMakeVisible(m_lfoModLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_waveformAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoWaveform, m_waveformComboBox);
    m_frequencyAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoFrequency, m_frequencySlider);
}

void LfoComponent::paint(juce::Graphics& graphics)
{
    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(getLocalBounds().toFloat(), UiHelpers::Layout::cornerRadius(), 1.0f);
}

void LfoComponent::resized()
{
    UiHelpers::configureRotarySlider(m_frequencySlider);

    /*
    ------------
    | WAVEFORM |
    |    []    |
    |    ()    |
    |   FREQ   |
    |xxxxxxxxxx|
    ------------
    */

    const auto bounds = getLocalBounds();
    const auto layout = ComponentLayout(bounds.reduced(
        juce::jmin(UiHelpers::Layout::padding(), bounds.getWidth() / 2),
        juce::jmin(UiHelpers::Layout::padding(), bounds.getHeight() / 2)), 1);
    const auto col1Bounds = layout.getControlBlockBounds(0);

    m_waveformComboBox.setBounds(col1Bounds.getHeaderBounds());
    m_frequencySlider.setBounds(col1Bounds.getBodyBounds());
    m_frequencyLabel.setBounds(col1Bounds.getLabelBounds());

    m_lfoModLabel.setBounds(col1Bounds.getLfoModFooterBounds());
}
