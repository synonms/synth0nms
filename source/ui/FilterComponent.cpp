#include "FilterComponent.h"

#include "UiHelpers.h"

FilterComponent::FilterComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    juce::StringArray filterTypes { "lowpass", "bandpass", "highpass" };
    m_filterTypeComboBox.addItemList(filterTypes, 1);
    addAndMakeVisible(m_filterTypeComboBox);

    UiHelpers::configureVerticalSlider(m_cutoffSlider);
    addAndMakeVisible(m_cutoffSlider);
    UiHelpers::configureVerticalSlider(m_resonanceSlider);
    addAndMakeVisible(m_resonanceSlider);

    Synth0nmsState& state = audioProcessor.getState();

    m_filterTypeAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::filterType, m_filterTypeComboBox);
    m_cutoffAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::filterCutoff, m_cutoffSlider);
    m_resonanceAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::filterResonance, m_resonanceSlider);
}

void FilterComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colours::orange);
    graphics.setColour(juce::Colours::black);
    graphics.drawRect(getLocalBounds());
}

void FilterComponent::resized()
{
    /*
    ------------------------------
    |             | CUTOFF | RES |
    | WAVEFORM    |   ^    |  ^  |
    |             |   v    |  v  |
    ------------------------------
          2           1       1
    */

    auto padding = 10;
    auto bounds = getLocalBounds().reduced(padding);
    auto headerHeight = bounds.getHeight() / 4;
    auto bodyHeight = bounds.getHeight() - headerHeight;
    auto columnWidth = bounds.getWidth() / 4;
    auto comboBoxHeight = 40;

    m_filterTypeComboBox.setBounds(bounds.getX(), bounds.getY() + headerHeight, columnWidth * 2, comboBoxHeight);

    m_cutoffSlider.setBounds(bounds.getX() + columnWidth * 2, bounds.getY() + headerHeight, columnWidth, bodyHeight);
    m_resonanceSlider.setBounds(bounds.getX() + columnWidth * 3, bounds.getY() + headerHeight, columnWidth, bodyHeight);
}
