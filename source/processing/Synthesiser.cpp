#include "Synthesiser.h"

#include "SynthSound.h"
#include "SynthVoice.h"

Synthesiser::Synthesiser(StateParameters& stateParameters)
    : m_stateParameters(stateParameters)
    , m_delayModule(m_circularBuffer)
{
    addSound(new SynthSound());
    addVoice(new SynthVoice());
}

void Synthesiser::initialise (const double sampleRate, const int samplesPerBlock, int numOutputChannels)
{
}

void Synthesiser::processBlock (juce::AudioBuffer<float>& audioBuffer, const juce::MidiBuffer& midiBuffer)
{
    renderNextBlock(audioBuffer, midiBuffer, 0, audioBuffer.getNumSamples());
}