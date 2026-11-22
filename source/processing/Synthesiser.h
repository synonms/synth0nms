#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

#include "Synth0nmsState.h"

class Synthesiser : public juce::Synthesiser
{
public:
    Synthesiser(Synth0nmsState& state);

    void initialise (double sampleRate, int samplesPerBlock, int numOutputChannels);
    void processBlock (juce::AudioBuffer<float>& audioBuffer, const juce::MidiBuffer& midiBuffer);

private:
    Synth0nmsState& m_state;

    double m_sampleRate = 44100;
};

