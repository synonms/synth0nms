#include "OscillatorComponent.h"

#include "UiHelpers.h"
#include "utilities/ComponentLayout.h"
#include "utilities/ControlBlockLayout.h"

OscillatorComponent::OscillatorComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    const juce::StringArray functions { "Sine", "Sawtooth", "Square", "Triangle" };
    m_waveformAComboBox.addItemList(functions, 1);
    m_waveformBComboBox.addItemList(functions, 1);
    addAndMakeVisible(m_waveformAComboBox);
    addAndMakeVisible(m_waveformBComboBox);

    UiHelpers::configureVerticalBarSlider(m_waveformBlendSlider);
    m_waveformBlendSlider.setTitle("lfo");
    m_waveformBlendSlider.setTextBoxStyle(juce::Slider::TextEntryBoxPosition::NoTextBox, true, 0, 0);
    addAndMakeVisible(m_waveformBlendSlider);

    UiHelpers::configureRotarySlider(m_frequencySlider);
    addAndMakeVisible(m_frequencySlider);

    UiHelpers::configureLabel(m_frequencyLabel);
    addAndMakeVisible(m_frequencyLabel);

    UiHelpers::configureRotarySlider(m_detuneSlider);
    addAndMakeVisible(m_detuneSlider);

    UiHelpers::configureLabel(m_detuneLabel);
    addAndMakeVisible(m_detuneLabel);

    UiHelpers::configureHorizonalSlider(m_lfoFreqModDepthSlider);
    addAndMakeVisible(m_lfoFreqModDepthSlider);

    UiHelpers::configureLabel(m_lfoFreqModLabel);
    addAndMakeVisible(m_lfoFreqModLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_waveformAAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscAWaveform, m_waveformAComboBox);
    m_waveformBAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscBWaveform, m_waveformBComboBox);
    m_waveformBlendAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscWaveformBlend, m_waveformBlendSlider);
    m_frequencyAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscFrequency, m_frequencySlider);
    m_detuneAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscDetuneCents, m_detuneSlider);
    m_lfoFreqModDepthAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoFreqModDepth, m_lfoFreqModDepthSlider);
}

void OscillatorComponent::paint(juce::Graphics& graphics)
{
    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(getLocalBounds().toFloat(), UiHelpers::Layout::defaultCornerRadius, 1.0);
}

void OscillatorComponent::resized()
{
    /*
    ---------------------------
    | WAVE B |       |        |
    |    ^   |  []   |  []    |
    |    -   |  ()   |  ()    |
    |    v   | FREQ  | DETUNE |
    | WAVE A |  LFO  |  <->   |
    ---------------------------
    */

    const auto bounds = getLocalBounds();
    const auto layout = ComponentLayout(bounds.reduced(
        juce::jmin(UiHelpers::Layout::defaultPadding, bounds.getWidth() / 2),
        juce::jmin(UiHelpers::Layout::defaultPadding, bounds.getHeight() / 2)), 3);
    const auto col1Bounds = layout.getControlBlockBounds(0);
    const auto col2Bounds = layout.getControlBlockBounds(1);
    const auto col3Bounds = layout.getControlBlockBounds(2);

    m_waveformAComboBox.setBounds(col1Bounds.getFooterBounds());
    m_waveformBlendSlider.setBounds(col1Bounds.getFullBodyBounds());
    m_waveformBComboBox.setBounds(col1Bounds.getHeaderBounds());

    m_frequencySlider.setBounds(col2Bounds.getBodyBounds());
    m_detuneSlider.setBounds(col3Bounds.getBodyBounds());

    m_frequencyLabel.setBounds(col2Bounds.getLabelBounds());
    m_detuneLabel.setBounds(col3Bounds.getLabelBounds());

    m_lfoFreqModLabel.setBounds(col2Bounds.getFooterBounds());
    m_lfoFreqModDepthSlider.setBounds(col3Bounds.getFooterBounds());
}
