#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

#include <array>
#include <tuple>

#include "Synth0nmsState.h"
#include "modifiers/Delay.h"
#include "modifiers/Distortion.h"
#include "modifiers/OutputStage.h"
#include "modifiers/Reverb.h"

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
        std::tuple<int, int, float, float, float> oscillator;
        std::tuple<int, float, float, float, float> filter;
        std::tuple<float, float, float, float> adsr;
        float gain;
        float pan;
    };

    struct ReverbParameters
    {
        bool isEnabled = false;
        float dryWet = 0.35f;
        float size = 0.5f;
        float density = 0.5f;
        float colour = 0.5f;

        bool operator==(const ReverbParameters&) const = default;
    };

    struct DistortionParameters
    {
        bool isEnabled = false;
        float drive = 3.0f;
        float inertia = 0.5f;
        float dryWet = 0.5f;

        bool operator==(const DistortionParameters&) const = default;
    };

    struct DelayParameters
    {
        bool isEnabled = false;
        float dryWet = 0.35f;
        float delayTimeMs = 375.0f;
        float feedback = 0.35f;
        float rate = 0.5f;

        bool operator==(const DelayParameters&) const = default;
    };

    Synth0nmsState& m_state;
    Distortion m_distortion;
    Delay m_delay;
    Reverb m_reverb;
    OutputStage m_outputStage;
    std::array<ChannelParameters, 3> m_previousParameters {};
    DistortionParameters m_previousDistortionParameters {};
    DelayParameters m_previousDelayParameters {};
    ReverbParameters m_previousReverbParameters {};
    bool m_parametersInitialised = false;
};
