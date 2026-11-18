#include "Synth0nmsAudioProcessor.h"

#include "../ui/Synth0nmsEditor.h"

//==============================================================================
Synth0nmsAudioProcessor::Synth0nmsAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
    , apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    currentGain = 1.0f;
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
    auto state = apvts.copyState();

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
        if (xmlState->hasTagName(apvts.state.getType()))
        {
            // Replace the current APVTS state with the loaded state
            apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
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
    currentSampleRate = sampleRate;

    // Cache pointers to atomics (Do this ONCE, not per block)
    cutoffPtr = apvts.getRawParameterValue("cutoff");
    resPtr = apvts.getRawParameterValue("resonance");

    // Initialise smoothing
    // We want the filter to glide over 20ms to prevent zipper noise
    cutoffSmoother.reset(sampleRate, 0.02);



    // Resize buffers to the maximum block size
    // Add a safety margin (e.g. +16 samples) if using SIMD
    intermediateBuffer.resize(samplesPerBlock + 16);

    // Reset DSP states (clear filters, delay lines)
    // This prevents tail noise when sample rate changes
    std::fill(intermediateBuffer.begin(), intermediateBuffer.end(), 0);
    smoothingFilter.reset(sampleRate);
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
    if (shouldResetState())
    {
        resetDeepState();
    }

    // 6. Processing loop
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = audioBuffer.getWritePointer(channel);

        if (channelData == nullptr) continue;

//        float smoothedCutoff = cutoffSmoother.getNextValue();

        // tptFilter.setParameters(smoothedCutoff, resonance);

        // Access pre-allocated buffer safely
        // Note: We use numSamples, not buffer size
        for (int sample = 0; sample < numSamples; ++sample)
        {
            float in = channelData[sample];

            // DSP logic...

            float out = tptFilter.process(in);

            // Bounds check output (sanity clamp)
            // Prevents a filter explosion from blowing speakers
            if (std::abs(out) > 10.0f)
            {
                out = 0.0f;
            }

            // Simple processing: Gain
            channelData[sample] = out;
        }
    }



    // Calculate RMS of current block (assume stereo)
    const float rmsLevelLeft = audioBuffer.getRMSLevel(0, 0, numSamples);
    const float rmsLevelRight = audioBuffer.getRMSLevel(1, 0, numSamples);

    // Store in atomic.  This is wait free.
    currentRmsLevelLeft.store(rmsLevelLeft);
    currentRmsLevelRight.store(rmsLevelRight);

    // ...DSP processing...

    // Read state
    float targetCutoff = cutoffPtr->load();
    float resonance = resPtr->load();

    // Update smoother target
    cutoffSmoother.setTargetValue(targetCutoff);

    // Inject virtual keyboard events into the MIDI buffer
    m_keyboardState.processNextMidiBuffer (midiBuffer, 0, audioBuffer.getNumSamples(), true);

    // Process audio
}

void Synth0nmsAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any spare memory, etc.
}

juce::AudioProcessorValueTreeState::ParameterLayout Synth0nmsAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // Filter cutoff
    // Range: 20Hz to 20kHz. Skew factor 0.3 provides logarithmic feel
    auto cutoffRange = juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.3f);
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("cutoff", 1), "Cutoff Frequency", cutoffRange, 1000.0f));

    // Waveform selector
    // Maps 0, 1, 2 to Sine, Saw, Square
    juce::StringArray waves {"Sine", "Saw", "Square"};
    layout.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("waveType", 1), "Oscillator Waveform", waves, 1));

    // Bypass switch
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("bypass", 1), "Bypass", false));

    return layout;
}
