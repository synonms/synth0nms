#include "OscillatorComponent.h"

#include "UiHelpers.h"

OscillatorComponent::OscillatorComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    UiHelpers::configureToggleButton(m_hasKeyboardButton, "Keyboard");
    addAndMakeVisible(m_hasKeyboardButton);

    const juce::StringArray functions { "Sine", "Sawtooth", "Square", "Triangle" };
    m_waveformAComboBox.addItemList(functions, 1);
    m_waveformBComboBox.addItemList(functions, 1);
    addAndMakeVisible(m_waveformAComboBox);
    addAndMakeVisible(m_waveformBComboBox);

    UiHelpers::configureHorizonalSlider(m_waveformBlendSlider);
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

    UiHelpers::configureRotarySlider(m_lfoFreqModDepthSlider);
    addAndMakeVisible(m_lfoFreqModDepthSlider);

    UiHelpers::configureLabel(m_lfoFreqModLabel);
    addAndMakeVisible(m_lfoFreqModLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_hasKeyboardAttachment = state.addButtonAttachment(parameterPrefix + Synth0nmsState::ParameterIds::hasKeyboard, m_hasKeyboardButton);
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
    --------------------------------
    | WAVEFORM A <----> WAVEFORM B |
    |    []   |    []    |   []    |
    |    ()   |    ()    |   ()    |
    |   FREQ  |  DETUNE  |  LFO    |
    --------------------------------
    */

    const auto bounds = getLocalBounds().reduced(UiHelpers::Layout::defaultPadding);
    const auto columnWidth = bounds.getWidth() / 3;
    const auto comboBoxWidth = columnWidth;
    const auto blendSliderWidth = bounds.getWidth() - (comboBoxWidth * 2) - (UiHelpers::Layout::defaultPadding * 2);
    const auto labelY = bounds.getHeight() - UiHelpers::Layout::defaultFooterHeight;
    const auto frequencyCenterX = bounds.getX() + (columnWidth / 2);
    const auto detuneCenterX = frequencyCenterX + columnWidth;
    const auto lfoCenterX = detuneCenterX + columnWidth;

    m_waveformAComboBox.setBounds(bounds.getX(), bounds.getY(), comboBoxWidth, UiHelpers::Controls::defaultComboBoxHeight);
    m_waveformBlendSlider.setBounds(m_waveformAComboBox.getRight() + UiHelpers::Layout::defaultPadding, bounds.getY(), blendSliderWidth, UiHelpers::Controls::defaultLinearSliderThickness);
    m_waveformBComboBox.setBounds(m_waveformBlendSlider.getRight() + UiHelpers::Layout::defaultPadding, bounds.getY(), comboBoxWidth, UiHelpers::Controls::defaultComboBoxHeight);

    m_hasKeyboardButton.setBounds(comboBoxWidth * 4, bounds.getY(), columnWidth, UiHelpers::Layout::defaultHeaderHeight);

    m_frequencySlider.setBounds(frequencyCenterX - UiHelpers::Controls::defaultRotarySliderOffsetX, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultRotarySliderWidth, UiHelpers::Controls::defaultRotarySliderHeight);
    m_detuneSlider.setBounds(detuneCenterX - UiHelpers::Controls::defaultRotarySliderOffsetX, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultRotarySliderWidth, UiHelpers::Controls::defaultRotarySliderHeight);
    m_lfoFreqModDepthSlider.setBounds(lfoCenterX - UiHelpers::Controls::defaultRotarySliderOffsetX, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultRotarySliderWidth, UiHelpers::Controls::defaultRotarySliderHeight);

    m_frequencyLabel.setBounds(0, labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
    m_detuneLabel.setBounds(columnWidth, labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
    m_lfoFreqModLabel.setBounds(columnWidth * 2, labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
}
