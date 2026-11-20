#include "Synth0nmsAudioProcessor.h"

#include "../ui/Synth0nmsEditor.h"

//==============================================================================
Synth0nmsAudioProcessor::Synth0nmsAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
    , m_apValueTreeState(*this, nullptr, "PARAMETERS", createParameterLayout())
    , m_synthesiser(m_apValueTreeState)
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
    auto state = m_apValueTreeState.copyState();

    // Convert value tree to XML
    std::unique_ptr<juce::XmlElement> xml(state.createXml());

    // Write XML to binary
    copyXmlToBinary(*xml, destData);
}

void Synth0nmsAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // Convert binary back to XML
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState != nullptr)
    {
        // Use the version to handle any version changes, default values etc.
        int version = xmlState->getIntAttribute("version", 1);

        // Verify the XML matches our expected layout
        if (xmlState->hasTagName(m_apValueTreeState.state.getType()))
        {
            // Replace the current APVTS state with the loaded state
            m_apValueTreeState.replaceState(juce::ValueTree::fromXml(*xmlState));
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

void Synth0nmsAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String Synth0nmsAudioProcessor::getProgramName (int index)
{
    return {};
}

void Synth0nmsAudioProcessor::changeProgramName (int index, const juce::String& newName)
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

juce::AudioProcessorValueTreeState::ParameterLayout Synth0nmsAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // OSC params

    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch1IsOscEnabled", 1), "Osc enabled", true));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch2IsOscEnabled", 1), "Osc enabled", true));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch3IsOscEnabled", 1), "Osc enabled", true));

    // Waveform selector
    // Maps 0, 1, 2 to Sine, Saw, Square
    juce::StringArray waves {"Sine", "Sawtooth", "Square", "Triangle"};
    layout.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch1OscWaveForm", 1), "Osc Waveform", waves, 1));
    layout.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch2OscWaveForm", 1), "Osc Waveform", waves, 1));
    layout.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch3OscWaveForm", 1), "Osc Waveform", waves, 1));
    // Frequency Hz
    auto oscFrequencyRange = juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.3f);
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch1OscFrequency", 1), "Osc Frequency", oscFrequencyRange, 440.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch2OscFrequency", 1), "Osc Frequency", oscFrequencyRange, 440.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch3OscFrequency", 1), "Osc Frequency", oscFrequencyRange, 440.0f));
    // Is frequency driven by input (keyboard) - NOTE: This should disable FREQ slider
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch1OscHasKeyboard", 1), "Osc has Keyboard", true));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch2OscHasKeyboard", 1), "Osc has Keyboard", true));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch3OscHasKeyboard", 1), "Osc has Keyboard", true));
    // Detune Cents
    // 1 cent: 1/100th of a semitone (a tiny pitch shift)
    // 100 cents: 1 semitone (e.g., C to C♯)
    // 200 cents: 1 whole tone (2 semitones)
    // 1,200 cents: 1 octave (12 semitones)
    auto oscDetuneRange = juce::NormalisableRange<float>(-1200.0f, 1200.0f, 10.0f, 0.3f);
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch1DetuneCents", 1), "Osc Detune", oscDetuneRange, 0));
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch2DetuneCents", 1), "Osc Detune", oscDetuneRange, 0));
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch3DetuneCents", 1), "Osc Detune", oscDetuneRange, 0));
    // Modulation
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch1IsOscFreqLfo", 1), "Osc Freq Mod LFO", false));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch2IsOscFreqLfo", 1), "Osc Freq Mod LFO", false));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch3IsOscFreqLfo", 1), "Osc Freq Mod LFO", false));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch1IsOscFreqAdsr", 1), "Osc Freq Mod ADSR", false));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch2IsOscFreqAdsr", 1), "Osc Freq Mod ADSR", false));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch3IsOscFreqAdsr", 1), "Osc Freq Mod ADSR", false));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch1IsOscDetuneLfo", 1), "Osc Detune Mod LFO", false));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch2IsOscDetuneLfo", 1), "Osc Detune Mod LFO", false));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch3IsOscDetuneLfo", 1), "Osc Detune Mod LFO", false));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch1IsOscDetuneAdsr", 1), "Osc Detune Mod ADSR", false));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch2IsOscDetuneAdsr", 1), "Osc Detune Mod ADSR", false));
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch3IsOscDetuneAdsr", 1), "Osc Detune Mod ADSR", false));

    // Filter cutoff
    // Range: 20Hz to 20kHz. Skew factor 0.3 provides logarithmic feel
    auto cutoffRange = juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.3f);
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch1FilterCutoff", 1), "Cutoff Frequency", cutoffRange, 1000.0f));


    // Bypass switch
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("bypass", 1), "Bypass", false));

    return layout;
}
