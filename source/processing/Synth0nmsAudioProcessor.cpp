#include "Synth0nmsAudioProcessor.h"

#include "../ui/Synth0nmsEditor.h"

//==============================================================================
Synth0nmsAudioProcessor::Synth0nmsAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
    , m_state(*this)
    , m_synthesiser(m_state)
{
}

Synth0nmsAudioProcessor::~Synth0nmsAudioProcessor() = default;

//==============================================================================
bool Synth0nmsAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* Synth0nmsAudioProcessor::createEditor()
{
    juce::AudioProcessorEditor* editor = new Synth0nmsAudioProcessorEditor (*this);

    return editor;
}

void Synth0nmsAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // Snapshot the state
    const juce::ValueTree state = m_state.getValueTreeState().copyState();

    // Convert value tree to XML
    const std::unique_ptr<juce::XmlElement> xml(state.createXml());

    // Write XML to binary
    copyXmlToBinary(*xml, destData);
}

void Synth0nmsAudioProcessor::setStateInformation (const void* data, const int sizeInBytes)
{
    // Convert binary back to XML
    const std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState != nullptr)
    {
        // Use the version to handle any version changes, default values etc.
        int version = xmlState->getIntAttribute("version", 1);
        auto& valueTreeState = m_state.getValueTreeState();

        // Verify the XML matches our expected layout
        if (xmlState->hasTagName(valueTreeState.state.getType()))
        {
            // Replace the current APVTS state with the loaded state
            valueTreeState.replaceState(juce::ValueTree::fromXml(*xmlState));
        }
    }
}
//==============================================================================

const juce::String Synth0nmsAudioProcessor::getName() const
{
    return "synth0nms";
}

bool Synth0nmsAudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool Synth0nmsAudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool Synth0nmsAudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double Synth0nmsAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int Synth0nmsAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't call the getNumPrograms() method, so this should be a supported fallback
}

int Synth0nmsAudioProcessor::getCurrentProgram()
{
    return 0;
}

void Synth0nmsAudioProcessor::setCurrentProgram (int /*index*/)
{
}

const juce::String Synth0nmsAudioProcessor::getProgramName (int /*index*/)
{
    return {};
}

void Synth0nmsAudioProcessor::changeProgramName (int /*index*/, const juce::String& /*newName*/)
{
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool Synth0nmsAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
#if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
#else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts do not support stereo layouts, so when a plugin has to support stereo,
    // it might be necessary to change this implementation to handle that.

    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This means that we support the channel layout with 1 input and 2 outputs (stereo)
    if (layouts.getMainInputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainInputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return true;
#endif
}
#endif

//==============================================================================

// Global function required by the JUCE build
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter ()
{
    return new Synth0nmsAudioProcessor();
}

//==============================================================================

void Synth0nmsAudioProcessor::prepareToPlay (const double sampleRate, const int samplesPerBlock)
{
    m_currentSampleRate = sampleRate;

    m_synthesiser.initialise(sampleRate, samplesPerBlock, 2); // TODO: Do we need to provide output channels?
}

void Synth0nmsAudioProcessor::processBlock (juce::AudioBuffer<float>& audioBuffer, juce::MidiBuffer& midiBuffer)
{
    // Number of samples in buffer may vary but will not exceed samplesPerBlock in prepareToPlay

    // 1. Safety check: Protect against denormals
    juce::ScopedNoDenormals noDenormals;

    // 2. Safety check: Input/Output channel counts
    // Host might send fewer channels than we expect (e.g. mono track)
    int totalNumInputChannels = getTotalNumInputChannels();
    int totalNumOutputChannels = getTotalNumOutputChannels();

    // 3. Safety check: Buffer size
    // Never assume buffer.getNumSamples() == prepareToPlay's expected size
    int numSamples = audioBuffer.getNumSamples();
    if (numSamples == 0) return; // Nothing to do

    // 4. Clear unused output channels (e.g. input is mono but output is stereo)
    // VST3 requires us to clear output channels that don't have matching inputs
    // e.g. Stereo output on a Mono input track might have garbage in Right channel
    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i) {
        audioBuffer.clear(i, 0, numSamples);
    }

    // 5. Detect playback discontinuity
//    if (shouldResetState())
//    {
//        resetDeepState();
//    }

    // Inject virtual keyboard events into the MIDI buffer
    m_keyboardState.processNextMidiBuffer (midiBuffer, 0, audioBuffer.getNumSamples(), true);

    m_synthesiser.processBlock(audioBuffer, midiBuffer);


    // Calculate RMS of current block (assume stereo)
    const float rmsLevelLeft = audioBuffer.getRMSLevel(0, 0, numSamples);
    const float rmsLevelRight = audioBuffer.getRMSLevel(1, 0, numSamples);

    // Store in atomic.  This is wait free.
    currentRmsLevelLeft.store(rmsLevelLeft);
    currentRmsLevelRight.store(rmsLevelRight);
}

void Synth0nmsAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any spare memory, etc.
}


