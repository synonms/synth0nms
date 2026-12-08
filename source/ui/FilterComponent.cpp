#include "FilterComponent.h"

#include "Synth0nmsLookAndFeel.h"
#include "utilities/ComponentLayout.h"

FilterComponent::FilterComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    juce::StringArray filterTypes { "None", "LowPass", "HighPass", "BandPass", "Notch" };
    m_filterTypeComboBox.addItemList(filterTypes, 1);
    addAndMakeVisible(m_filterTypeComboBox);

    Synth0nmsLookAndFeel::configureRotarySlider(m_cutoffSlider);
    addAndMakeVisible(m_cutoffSlider);

    Synth0nmsLookAndFeel::configureLabel(m_cutoffLabel);
    addAndMakeVisible(m_cutoffLabel);

    Synth0nmsLookAndFeel::configureHorizontalSlider(m_lfoCutoffModSlider, false);
    addAndMakeVisible(m_lfoCutoffModSlider);

    Synth0nmsLookAndFeel::configureRotarySlider(m_resonanceSlider);
    addAndMakeVisible(m_resonanceSlider);

    Synth0nmsLookAndFeel::configureLabel(m_resonanceLabel);
    addAndMakeVisible(m_resonanceLabel);

    Synth0nmsLookAndFeel::configureHorizontalSlider(m_lfoResModSlider, false);
    addAndMakeVisible(m_lfoResModSlider);

    Synth0nmsState& state = audioProcessor.getState();

    m_filterTypeAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::filterType, m_filterTypeComboBox);
    m_cutoffAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::filterCutoff, m_cutoffSlider);
    m_resonanceAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::filterResonance, m_resonanceSlider);
    m_lfoCutoffModAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoCutoffModDepth, m_lfoCutoffModSlider);
    m_lfoResonanceModAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoResModDepth, m_lfoResModSlider);
}

void FilterComponent::paint(juce::Graphics& graphics)
{
    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(getLocalBounds().toFloat(), Synth0nmsLookAndFeel::Layout::cornerRadius(), 1.0f);
}

void FilterComponent::resized()
{
    Synth0nmsLookAndFeel::configureRotarySlider(m_cutoffSlider);
    Synth0nmsLookAndFeel::configureHorizontalSlider(m_lfoCutoffModSlider, false);
    Synth0nmsLookAndFeel::configureRotarySlider(m_resonanceSlider);
    Synth0nmsLookAndFeel::configureHorizontalSlider(m_lfoResModSlider, false);

    /*
    ---------------------
    |   TYPE            |
    |    []   | []      |
    |    ()   | ()      |
    |  CUTOFF | RES     |
    | LFO <-> | LFO <-> |
    ---------------------
    */

    const auto bounds = getLocalBounds();
    const auto layout = ComponentLayout(bounds.reduced(
        juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), bounds.getWidth() / 2),
        juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), bounds.getHeight() / 2)), 2);
    const auto col1Bounds = layout.getControlBlockBounds(0);
    const auto col2Bounds = layout.getControlBlockBounds(1);

    m_filterTypeComboBox.setBounds(col1Bounds.getHeaderBounds());

    m_cutoffSlider.setBounds(col1Bounds.getBodyBounds());
    m_resonanceSlider.setBounds(col2Bounds.getBodyBounds());

    m_cutoffLabel.setBounds(col1Bounds.getLabelBounds());
    m_resonanceLabel.setBounds(col2Bounds.getLabelBounds());

    m_lfoCutoffModSlider.setBounds(col1Bounds.getLfoModFooterBounds());
    m_lfoResModSlider.setBounds(col2Bounds.getLfoModFooterBounds());
}
