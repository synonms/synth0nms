#include "Synth0nmsEditor.h"

#include "../processing/Synth0nmsAudioProcessor.h"

Synth0nmsAudioProcessorEditor::Synth0nmsAudioProcessorEditor (Synth0nmsAudioProcessor& audioProcessor)
    : AudioProcessorEditor (&audioProcessor)
    , m_audioProcessor (audioProcessor)
    , m_synthesiserComponent (audioProcessor)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (2048, 1024);
    setResizable(true, true);
    setResizeLimits(1024, 512, 4096, 2048);
    getConstrainer()->setFixedAspectRatio(2.0f);
//    setLookAndFeel(&m_lookAndFeel);

    addAndMakeVisible(m_synthesiserComponent);
}

Synth0nmsAudioProcessorEditor::~Synth0nmsAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

//==============================================================================
void Synth0nmsAudioProcessorEditor::paint (juce::Graphics& graphics)
{
    // Our component is opaque, so we must completely fill the background with a solid colour
    graphics.fillAll (juce::Colours::ivory);
}

void Synth0nmsAudioProcessorEditor::resized()
{
    m_synthesiserComponent.setBounds(getBounds());
}

