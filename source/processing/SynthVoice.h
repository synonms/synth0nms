#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

#include "utilities/GainStage.h"
#include "utilities/ModEnvelope.h"
#include "utilities/PolyBlepOscillator.h"
#include "utilities/TptFilter.h"

class SynthVoice : public juce::SynthesiserVoice
{
public:
    bool canPlaySound (juce::SynthesiserSound* sound) override;
    void startNote (int midiNoteNumber, float velocity, juce::SynthesiserSound* sound, int currentPitchWheelPosition) override;
    void stopNote (float velocity, bool allowTailOff) override;
    void renderNextBlock (juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples) override;

    void pitchWheelMoved (int newPitchWheelValue) override;
    void controllerMoved (int controllerNumber, int newControllerValue) override;

private:
    PolyBlepOscillator oscillator;
    GainStage gainStage;
    TptFilter tptFilter;
    ModEnvelope filterEnvelope;
    float filterEnvAmount = 0.0f;
};
