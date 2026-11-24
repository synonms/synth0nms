#include "SynthesiserComponent.h"

SynthesiserComponent::SynthesiserComponent(Synth0nmsAudioProcessor& audioProcessor)
    : m_channel1Component (audioProcessor, "ch1", true)
    , m_channel2Component (audioProcessor, "ch2", false)
    , m_channel3Component (audioProcessor, "ch3", false)
    , m_masterComponent (audioProcessor)
    , m_keyboardComponent (audioProcessor.getKeyboardState(), juce::MidiKeyboardComponent::horizontalKeyboard)
{
    addAndMakeVisible(m_channel1Component);
    addAndMakeVisible(m_channel2Component);
    addAndMakeVisible(m_channel3Component);

    addAndMakeVisible(m_masterComponent);

    addAndMakeVisible(m_keyboardComponent);
}

void SynthesiserComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colours::darkgrey);
}

void SynthesiserComponent::resized()
{
    /*
    --------------------------
    CHANNEL 1     | TODO: FX
    --------------|
    CHANNEL 2     | MASTER
    --------------| FADER
    CHANNEL 3     |
    --------------------------
    KEYBOARD
    --------------------------
    */
    const auto bounds = getLocalBounds();
    const auto columnWidth = bounds.getWidth() / 3;
    const auto channelWidth = columnWidth * 2;
    const auto rowHeight = bounds.getHeight() / 7;
    const auto channelHeight = rowHeight * 2;

    m_channel1Component.setBounds(0, 0, channelWidth, channelHeight);
    m_channel2Component.setBounds(0, m_channel1Component.getBottom(), channelWidth, channelHeight);
    m_channel3Component.setBounds(0, m_channel2Component.getBottom(), channelWidth, channelHeight);

    m_masterComponent.setBounds(channelWidth, 0, columnWidth, channelHeight * 3);

    m_keyboardComponent.setBounds(getLocalBounds().removeFromBottom(rowHeight));
}
