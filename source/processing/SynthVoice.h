#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>

#include "modifiers/GainStage.h"
#include "generators/ModEnvelope.h"
#include "generators/PolyBlepOscillator.h"
#include "modifiers/TptFilter.h"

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

private:
    PolyBlepOscillator m_oscillator1;
    PolyBlepOscillator m_oscillator2;
    PolyBlepOscillator m_oscillator3;
    ModEnvelope m_modulationEnvelope1;
    ModEnvelope m_modulationEnvelope2;
    ModEnvelope m_modulationEnvelope3;
    TptFilter m_filter;
    ModEnvelope m_amplitudeEnvelope;
    GainStage m_gainStage;

    float filterEnvAmount = 0.0f;
};
