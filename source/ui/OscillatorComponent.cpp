#include "OscillatorComponent.h"

#include "UiHelpers.h"

OscillatorComponent::OscillatorComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    const juce::StringArray functions { "Sine", "Sawtooth", "Square", "Triangle" };
    m_waveformAComboBox.addItemList(functions, 1);
    m_waveformBComboBox.addItemList(functions, 1);
    addAndMakeVisible(m_waveformAComboBox);
    addAndMakeVisible(m_waveformBComboBox);

    UiHelpers::configureHorizonalSlider(m_waveformBlendSlider);
    addAndMakeVisible(m_waveformBlendSlider);

    UiHelpers::configureToggleButton(m_hasKeyboardButton, "Keyboard");
    addAndMakeVisible(m_hasKeyboardButton);

    UiHelpers::configureVerticalSlider(m_frequencySlider);
    addAndMakeVisible(m_frequencySlider);

    UiHelpers::configureVerticalSlider(m_detuneSlider);
    addAndMakeVisible(m_detuneSlider);

    UiHelpers::configureVerticalSlider(m_lfoModDepthSlider);
    addAndMakeVisible(m_lfoModDepthSlider);

    UiHelpers::configureVerticalSlider(m_adsrModDepthSlider);
    addAndMakeVisible(m_adsrModDepthSlider);

    Synth0nmsState& state = audioProcessor.getState();

    m_hasKeyboardAttachment = state.addButtonAttachment(parameterPrefix + Synth0nmsState::ParameterIds::hasKeyboard, m_hasKeyboardButton);
    m_waveformAAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscAWaveform, m_waveformAComboBox);
    m_waveformBAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscBWaveform, m_waveformBComboBox);
    m_waveformBlendAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscWaveformBlend, m_waveformBlendSlider);
    m_frequencyAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscFrequency, m_frequencySlider);
    m_detuneAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscDetuneCents, m_detuneSlider);
    m_lfoModDepthAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscLfoModDepth, m_lfoModDepthSlider);
    m_adsrModDepthAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::oscAdsrModDepth, m_adsrModDepthSlider);
}

void OscillatorComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colours::darkblue);
    graphics.setColour(juce::Colours::black);
    graphics.drawRect(getLocalBounds());
}

void OscillatorComponent::resized()
{
    /*
    -------------------------------------------------------------------
    | [KEY]                        | FREQ | DETUNE | LFOAMT | ADSRAMT |
    | WAVEFORM A       WAVEFORM B  |  ^   |    ^   |    ^   |    ^    |
    | <---        BLEND      --->  |  v   |    v   |    v   |    v    |
    -------------------------------------------------------------------
    */

    auto padding = 10;
    auto bounds = getLocalBounds().reduced(padding);
    auto headerHeight = bounds.getHeight() / 4;
    auto bodyHeight = bounds.getHeight() - headerHeight;
    auto columnWidth = bounds.getWidth() / 8;
    auto comboBoxWidth = columnWidth * 2 - padding - padding;
    auto comboBoxHeight = 40;

    m_hasKeyboardButton.setBounds(bounds.getX(), bounds.getY(), comboBoxWidth / 2, headerHeight);

    m_waveformAComboBox.setBounds(bounds.getX(), bounds.getY() + headerHeight, comboBoxWidth, comboBoxHeight);
    m_waveformBComboBox.setBounds(m_waveformAComboBox.getRight() + padding, bounds.getY() + headerHeight, comboBoxWidth, comboBoxHeight);
    m_waveformBlendSlider.setBounds(bounds.getX(), m_waveformAComboBox.getBottom() + padding, comboBoxWidth * 2 + padding, comboBoxHeight);

    m_frequencySlider.setBounds(bounds.getX() + columnWidth * 4, bounds.getY() + headerHeight, columnWidth, bodyHeight);
    m_detuneSlider.setBounds(bounds.getX() + columnWidth * 5, bounds.getY() + headerHeight, columnWidth, bodyHeight);
    m_lfoModDepthSlider.setBounds(bounds.getX() + columnWidth * 6, bounds.getY() + headerHeight, columnWidth, bodyHeight);
    m_adsrModDepthSlider.setBounds(bounds.getX() + columnWidth * 7, bounds.getY() + headerHeight, columnWidth, bodyHeight);
}
