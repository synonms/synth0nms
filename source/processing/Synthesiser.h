#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

#include <array>
#include <tuple>

#include "Synth0nmsState.h"
#include "modifiers/OutputStage.h"

class Synthesiser : public juce::Synthesiser
{
public:
    Synthesiser(Synth0nmsState& state);

    void initialise (double sampleRate, int samplesPerBlock, int numOutputChannels);
    void processBlock (juce::AudioBuffer<float>& audioBuffer, const juce::MidiBuffer& midiBuffer);

private:
    struct ChannelParameters
    {
        bool isEnabled;
        std::tuple<int, float> lfo;
        std::tuple<bool, int, int, float, float, float, float, float> oscillator;
        std::tuple<int, float, float, float, float> filter;
        std::tuple<float, float, float, float> adsr;
        float gain;
        float pan;
    };

    Synth0nmsState& m_state;
    OutputStage m_outputStage;
    std::array<ChannelParameters, 3> m_previousParameters {};
    bool m_parametersInitialised = false;
};
