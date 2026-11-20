#include "Synthesiser.h"

#include "SynthSound.h"
#include "SynthVoice.h"

#include <juce_dsp/juce_dsp.h>

Synthesiser::Synthesiser(juce::AudioProcessorValueTreeState& apValueTreeState)
    : m_apValueTreeState(apValueTreeState)
{
    addSound(new SynthSound());
    addVoice(new SynthVoice());
    addVoice(new SynthVoice());
    addVoice(new SynthVoice());
}

void Synthesiser::initialise (const double sampleRate, const int samplesPerBlock, const int numOutputChannels)
{
    m_sampleRate = sampleRate;

    setCurrentPlaybackSampleRate(sampleRate);

    juce::dsp::ProcessSpec processSpec {};
    processSpec.maximumBlockSize = samplesPerBlock;
    processSpec.sampleRate = sampleRate;
    processSpec.numChannels = numOutputChannels;

    for (int i = 0; i < getNumVoices(); ++i) {
        if (auto* voice = dynamic_cast<SynthVoice*>(getVoice(i))) {
            voice->initialise(processSpec);
        }
    }

    // TODO: Cache pointers to atomics (Do this ONCE, not per block)
//    m_cutoffPtr = m_apValueTreeState.getRawParameterValue("cutoff");
//    m_resPtr = m_apValueTreeState.getRawParameterValue("resonance");
}

void Synthesiser::processBlock (juce::AudioBuffer<float>& audioBuffer, const juce::MidiBuffer& midiBuffer)
{
    // TODO: Resolve apvts parameter values

    for (int i = 0; i < getNumVoices(); ++i) {
        if (auto* voice = dynamic_cast<SynthVoice*>(getVoice(i)))
        {
            // TODO: Update voice parameters
        }
    }

    renderNextBlock(audioBuffer, midiBuffer, 0, audioBuffer.getNumSamples());
}