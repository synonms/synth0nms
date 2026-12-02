#include "SynthesiserComponent.h"

SynthesiserComponent::SynthesiserComponent(Synth0nmsAudioProcessor& audioProcessor)
    : m_channel1Component (audioProcessor, "ch1", true)
    , m_channel2Component (audioProcessor, "ch2", false)
    , m_channel3Component (audioProcessor, "ch3", false)
    , m_masterComponent (audioProcessor)
    , m_distortionComponent (audioProcessor)
    , m_delayComponent (audioProcessor)
    , m_reverbComponent (audioProcessor)
    , m_keyboardComponent (audioProcessor.getKeyboardState(), juce::MidiKeyboardComponent::horizontalKeyboard)
{
    addAndMakeVisible(m_channel1Component);
    addAndMakeVisible(m_channel2Component);
    addAndMakeVisible(m_channel3Component);

    addAndMakeVisible(m_masterComponent);
    addAndMakeVisible(m_distortionComponent);
    addAndMakeVisible(m_delayComponent);
    addAndMakeVisible(m_reverbComponent);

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
    CHANNEL 1     | MASTER
    --------------| DISTORTION
    CHANNEL 2     | DELAY
    --------------| REVERB
    CHANNEL 3     |
    ---------------
    KEYBOARD      |
    --------------------------
    */
    const auto bounds = getLocalBounds();
    const auto columnWidth = bounds.getWidth() / 4;
    const auto channelWidth = columnWidth * 3;
    const auto rowHeight = bounds.getHeight() / 7;
    const auto channelHeight = rowHeight * 2;
    const auto effectsHeight = (rowHeight * 4) / 3;

    m_channel1Component.setBounds(0, 0, channelWidth, channelHeight);
    m_channel2Component.setBounds(0, m_channel1Component.getBottom(), channelWidth, channelHeight);
    m_channel3Component.setBounds(0, m_channel2Component.getBottom(), channelWidth, channelHeight);

    m_masterComponent.setBounds(channelWidth, 0, columnWidth, channelHeight);
    m_distortionComponent.setBounds(channelWidth, m_masterComponent.getBottom(), columnWidth, effectsHeight);
    m_delayComponent.setBounds(channelWidth, m_distortionComponent.getBottom(), columnWidth, effectsHeight);
    m_reverbComponent.setBounds(channelWidth, m_delayComponent.getBottom(), columnWidth, effectsHeight);

    m_keyboardComponent.setBounds(0, rowHeight * 6, channelWidth, rowHeight);
}
