#include "Synth0nmsEditor.h"

#include "../processing/Synth0nmsAudioProcessor.h"

//==============================================================================
Synth0nmsAudioProcessorEditor::Synth0nmsAudioProcessorEditor (Synth0nmsAudioProcessor& audioProcessor)
    : AudioProcessorEditor (&audioProcessor)
    , m_audioProcessor (audioProcessor)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (2048, 1024);
    setResizable(true, true);
    setResizeLimits(1024, 512, 4096, 2048);
    getConstrainer()->setFixedAspectRatio(2.0f);
    setLookAndFeel(&lookAndFeel);

    addAndMakeVisible(m_synthesiserComponent);

    startTimerHz(60);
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
    // Define a 2x4 grid
    juce::Grid grid;
    grid.rowGap = juce::Grid::Px(10);
    grid.columnGap = juce::Grid::Px(10);

    // Define rows and columns
    using Track = juce::Grid::TrackInfo;
    using Fr = juce::Grid::Fr;

    // Two rows of equal height (1 fraction unit each)
    grid.templateRows = {Track(Fr(1)), Track(Fr(1))};
    // Four columns of equal width
    grid.templateColumns = {Track(Fr(1)), Track(Fr(1)), Track(Fr(1)), Track(Fr(1))};

    // Add items to the grid
    // We assume we have a std::vector<juce::Slider*> sliders
    for (auto* slider : sliders)
    {
        grid.items.add(juce::GridItem(slider));
    }

    // Apply the grid to the current bounds, with a 20px margin
    grid.performLayout(getLocalBounds().reduced(20));

    // This is generally where you'll want to lay out the positions of any subcomponents in your editor.
    m_synthesiserComponent.setBounds(0, 0, getWidth(), getHeight());
}

void Synth0nmsAudioProcessorEditor::timerCallback()
{
    const MasterModule& masterModule = m_audioProcessor.getSynthesiser().getMasterModule();
    const float rmsLevelLeft = masterModule.getRmsValue(0);
    const float rmsLevelRight = masterModule.getRmsValue(1);
    MasterComponent& masterComponent = m_synthesiserComponent.getMasterComponent();
    masterComponent.setRmsLevelsInDecibels(rmsLevelLeft, rmsLevelRight);
    masterComponent.repaint();
}

