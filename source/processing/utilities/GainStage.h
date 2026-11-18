#pragma once

#include "juce_audio_basics/buffers/juce_AudioSampleBuffer.h"

class GainStage
{
public:
    void setVelocity(float velocity0to1);
    void setMasterGain(float gainDecibels);
    float process(float input);
    void processBlock(juce::AudioBuffer<float>& buffer, int numSamples);

private:
    float currentVelocityGain = 0;
    float masterGain = 1; // Default unity gain (0dB)
};
