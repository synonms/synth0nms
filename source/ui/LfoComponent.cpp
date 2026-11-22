#include "LfoComponent.h"

#include "UiHelpers.h"

LfoComponent::LfoComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    const juce::StringArray functions { "Sine", "Sawtooth", "Square", "Triangle" };
    m_waveformComboBox.addItemList(functions, 1);
    addAndMakeVisible(m_waveformComboBox);

    UiHelpers::configureVerticalSlider(m_frequencySlider);
    addAndMakeVisible(m_frequencySlider);

    Synth0nmsState& state = audioProcessor.getState();

    m_waveformAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoWaveform, m_waveformComboBox);
    m_frequencyAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoFrequency, m_frequencySlider);
}

void LfoComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colours::darkred);
    graphics.setColour(juce::Colours::black);
    graphics.drawRect(getLocalBounds());
}

void LfoComponent::resized()
{
    /*
    ----------------------
    |             | FREQ |
    | WAVEFORM    |  ^   |
    |             |  v   |
    ----------------------
         3           1
    */

    auto padding = 10;
    auto bounds = getLocalBounds().reduced(padding);
    auto headerHeight = bounds.getHeight() / 4;
    auto bodyHeight = bounds.getHeight() - headerHeight;
    auto columnWidth = bounds.getWidth() / 4;
    auto comboBoxHeight = 40;

    m_waveformComboBox.setBounds(bounds.getX(), bounds.getY() + headerHeight, columnWidth * 3, comboBoxHeight);

    m_frequencySlider.setBounds(bounds.getX() + columnWidth * 3, bounds.getY() + headerHeight, columnWidth, bodyHeight);
}
