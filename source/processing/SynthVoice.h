#pragma once

#include <array>

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>

#include "generators/OscillatorChannel.h"

class SynthVoice : public juce::SynthesiserVoice
{
public:
    bool canPlaySound (juce::SynthesiserSound* sound) override;
    void startNote (int midiNoteNumber, float velocity, juce::SynthesiserSound* sound, int currentPitchWheelPosition) override;
    void stopNote (float velocity, bool allowTailOff) override;
    void renderNextBlock (juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples) override;

    void pitchWheelMoved (int newPitchWheelValue) override;
    void controllerMoved (int controllerNumber, int newControllerValue) override;

    void initialise(const juce::dsp::ProcessSpec& processSpec);
    void updatePanParameters(size_t channelIndex, float pan);

    OscillatorChannel channel1;
    OscillatorChannel channel2;
    OscillatorChannel channel3;

private:
    struct PanGains
    {
        float left = 1.0f;
        float right = 1.0f;
    };

    static PanGains calculatePanGains(float pan);

    // -1.0 = fully left, 0.0 = centre, 1.0 = fully right
    std::array<juce::LinearSmoothedValue<float>, 3> m_channelPans {};
    std::array<PanGains, 3> m_channelPanGains {};
    std::array<bool, 3> m_channelPansInitialised {};
};
