#include "OscillatorComponent.h"

#include "Synth0nmsLookAndFeel.h"
#include "utilities/ComponentLayout.h"
#include "utilities/ControlBlockLayout.h"

OscillatorComponent::OscillatorComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    const juce::StringArray functions { "Sine", "Sawtooth", "Square", "Triangle" };
    m_waveformAComboBox.addItemList(functions, 1);
    m_waveformBComboBox.addItemList(functions, 1);
    addAndMakeVisible(m_waveformAComboBox);
    addAndMakeVisible(m_waveformBComboBox);

    Synth0nmsLookAndFeel::configureVerticalBarSlider(m_waveformBlendSlider, false);
    m_waveformBlendSlider.setTitle("lfo");
    addAndMakeVisible(m_waveformBlendSlider);

    Synth0nmsLookAndFeel::configureRotarySlider(m_detuneSlider);
    addAndMakeVisible(m_detuneSlider);

    Synth0nmsLookAndFeel::configureLabel(m_detuneLabel);
    addAndMakeVisible(m_detuneLabel);

    Synth0nmsLookAndFeel::configureHorizontalSlider(m_lfoFreqModDepthSlider, false);
    addAndMakeVisible(m_lfoFreqModDepthSlider);

    Synth0nmsState& state = audioProcessor.getState();

    m_waveformAAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscAWaveform, m_waveformAComboBox);
    m_waveformBAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscBWaveform, m_waveformBComboBox);
    m_waveformBlendAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscWaveformBlend, m_waveformBlendSlider);
    m_detuneAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscDetuneCents, m_detuneSlider);
    m_lfoFreqModDepthAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoFreqModDepth, m_lfoFreqModDepthSlider);
}

void OscillatorComponent::paint(juce::Graphics& graphics)
{
    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(getLocalBounds().toFloat(), Synth0nmsLookAndFeel::Layout::cornerRadius(), 1.0f);
}

void OscillatorComponent::resized()
{
    Synth0nmsLookAndFeel::configureVerticalBarSlider(m_waveformBlendSlider, false);
    Synth0nmsLookAndFeel::configureRotarySlider(m_detuneSlider);
    Synth0nmsLookAndFeel::configureHorizontalSlider(m_lfoFreqModDepthSlider, false);

    /*
    -------------------
    | WAVE B |        |
    |    ^   |   []   |
    |    -   |   ()   |
    |    v   | DETUNE |
    | WAVE A |  <-->  |
    -------------------
    */

    const auto bounds = getLocalBounds();
    const auto layout = ComponentLayout(bounds.reduced(
        juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), bounds.getWidth() / 2),
        juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), bounds.getHeight() / 2)), 2);
    const auto col1Bounds = layout.getControlBlockBounds(0);
    const auto col2Bounds = layout.getControlBlockBounds(1);

    m_waveformAComboBox.setBounds(col1Bounds.getLabelBounds());
    m_waveformBlendSlider.setBounds(col1Bounds.getBodyBounds());
    m_waveformBComboBox.setBounds(col1Bounds.getHeaderBounds());

    m_detuneSlider.setBounds(col2Bounds.getBodyBounds());
    m_detuneLabel.setBounds(col2Bounds.getLabelBounds());

    m_lfoFreqModDepthSlider.setBounds(col2Bounds.getLfoModFooterBounds());
}
