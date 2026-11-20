#include "OscillatorComponent.h"

OscillatorComponent::OscillatorComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix, const bool isEnabledByDefault)
{
    m_isEnabledButton.setClickingTogglesState(true);
    m_isEnabledButton.setButtonText("Enabled");
    m_isEnabledButton.setState(isEnabledByDefault ? juce::Button::ButtonState::buttonDown : juce::Button::ButtonState::buttonNormal);
    addAndMakeVisible(m_isEnabledButton);

    const juce::StringArray functions { "Sine", "Sawtooth", "Square", "Triangle" };
    m_waveformComboBox.addItemList(functions, 1);
    addAndMakeVisible(m_waveformComboBox);

    m_frequencySlider.setSliderStyle(juce::Slider::SliderStyle::RotaryVerticalDrag);
    addAndMakeVisible(m_frequencySlider);

    m_detuneSlider.setSliderStyle(juce::Slider::SliderStyle::RotaryVerticalDrag);
    addAndMakeVisible(m_detuneSlider);

    m_hasKeyboardButton.setClickingTogglesState(true);
    m_hasKeyboardButton.setButtonText("Has Keyboard");
    m_hasKeyboardButton.setState(juce::Button::ButtonState::buttonDown);
    addAndMakeVisible(m_hasKeyboardButton);

    m_isFreqLfoModulatedButton.setClickingTogglesState(true);
    m_isFreqLfoModulatedButton.setButtonText("Freq LFO Mod");
    addAndMakeVisible(m_isFreqLfoModulatedButton);

    m_isFreqAdsrModulatedButton.setClickingTogglesState(true);
    m_isFreqAdsrModulatedButton.setButtonText("Freq ADSR Mod");
    addAndMakeVisible(m_isFreqAdsrModulatedButton);

    m_isDetuneLfoModulatedButton.setClickingTogglesState(true);
    m_isDetuneLfoModulatedButton.setButtonText("Detune LFO Mod");
    addAndMakeVisible(m_isDetuneLfoModulatedButton);

    m_isDetuneAdsrModulatedButton.setClickingTogglesState(true);
    m_isDetuneAdsrModulatedButton.setButtonText("Detune ADSR Mod");
    addAndMakeVisible(m_isDetuneAdsrModulatedButton);

    juce::AudioProcessorValueTreeState& apValueTreeState = audioProcessor.getValueTreeState();

    m_isEnabledAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apValueTreeState, parameterPrefix + "IsOscEnabled", m_isEnabledButton);
    m_waveformAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apValueTreeState, parameterPrefix + "OscWaveForm", m_waveformComboBox);
    m_frequencyAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apValueTreeState, parameterPrefix + "OscFrequency", m_frequencySlider);
    m_detuneAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apValueTreeState, parameterPrefix + "DetuneCents", m_detuneSlider);
    m_hasKeyboardAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apValueTreeState, parameterPrefix + "OscHasKeyboard", m_hasKeyboardButton);
    m_isFreqLfoModulatedAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apValueTreeState, parameterPrefix + "IsOscFreqLfo", m_isFreqLfoModulatedButton);
    m_isFreqAdsrModulatedAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apValueTreeState, parameterPrefix + "IsOscFreqAdsr", m_isFreqAdsrModulatedButton);
    m_isDetuneLfoModulatedAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apValueTreeState, parameterPrefix + "IsOscDetuneLfo", m_isDetuneLfoModulatedButton);
    m_isDetuneAdsrModulatedAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(apValueTreeState, parameterPrefix + "IsOscDetuneAdsr", m_isDetuneAdsrModulatedButton);
}

void OscillatorComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colours::ivory);
    graphics.setColour(juce::Colours::black);
    graphics.drawRect(getLocalBounds());
}

void OscillatorComponent::resized()
{
    /*
    ----------------------------------------------
    | ENABLED [x] KEY [x] | FREQUENCY        | DETUNE           |
    | WAVEFORM A     | ^  |                  |                  |
    | WAVEFORM B     | v  | LFO [x] ADSR [x] | LFO [x] ADSR [x] |
    ----------------------------------------------
    */

    auto padding = 20;
    auto bounds = getLocalBounds().reduced(padding);
    auto colWidth = bounds.getWidth() / 4;
    auto col1X = bounds.getX();
    auto col2X = col1X + colWidth;
    auto col3X = col2X + colWidth;
    auto col4X = col3X + colWidth;
    auto rowHeight = bounds.getHeight() / 3;
    auto row1Y = bounds.getY();
    auto row2Y = row1Y + rowHeight;
    auto row3Y = row2Y + rowHeight;

    auto dialSize = bounds.getHeight() / 4;

    // Row 1
    m_isEnabledButton.setBounds(col1X, row1Y, colWidth - padding, rowHeight - padding);
    m_hasKeyboardButton.setBounds(col2X, row1Y, colWidth - padding, rowHeight - padding);
    m_frequencySlider.setBounds(col3X, row1Y, dialSize, dialSize);
    m_detuneSlider.setBounds(col4X, row1Y, dialSize, dialSize);

    // Row 2
    m_waveformComboBox.setBounds(col1X, row2Y, colWidth - padding, rowHeight - padding);
    // BLEND

    // Row 3
    // WAVEFORM 2
    // BLEND
    m_isFreqLfoModulatedButton.setBounds(col3X, row3Y, (colWidth - padding) / 2, rowHeight - padding);
    m_isFreqAdsrModulatedButton.setBounds(m_isFreqLfoModulatedButton.getRight() + padding, row3Y, (colWidth - padding) / 2, rowHeight - padding);
    m_isDetuneLfoModulatedButton.setBounds(col4X, row3Y, (colWidth - padding) / 2, rowHeight - padding);
    m_isDetuneAdsrModulatedButton.setBounds(m_isDetuneLfoModulatedButton.getRight() + padding, row3Y, (colWidth - padding) / 2, rowHeight - padding);
}