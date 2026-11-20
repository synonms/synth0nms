#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>

class Synthesiser : public juce::Synthesiser
{
public:
    Synthesiser(juce::AudioProcessorValueTreeState& apValueTreeState);

    void initialise (double sampleRate, int samplesPerBlock, int numOutputChannels);
    void processBlock (juce::AudioBuffer<float>& audioBuffer, const juce::MidiBuffer& midiBuffer);

private:
    juce::AudioProcessorValueTreeState& m_apValueTreeState;

    double m_sampleRate = 44100;

    // Cached pointers for fast access
    std::atomic<float>* m_cutoffPtr = nullptr;
    std::atomic<float>* m_resPtr = nullptr;
};

