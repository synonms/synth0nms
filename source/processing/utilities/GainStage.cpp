#include "GainStage.h"

#include <cmath>

void GainStage::setVelocity(const float velocity0to1)
{
    // Map linear velocity (0..1) to a more natural curve
    // x^2 is a cheap and effective approximation of log-like response
    currentVelocityGain = velocity0to1 * velocity0to1;
}

void GainStage::setMasterGain(const float gainDecibels)
{
    // Convert dB to linear scalar
    // -6dB ~= 0.5
    masterGain = std::pow(10.0f, gainDecibels / 20.0f);
}

float GainStage::process(const float input)
{
    return input * currentVelocityGain * masterGain;
}

void GainStage::processBlock(juce::AudioBuffer<float>& buffer, const int numSamples)
{
    float totalGain = currentVelocityGain * masterGain;
    buffer.applyGain(0, numSamples, totalGain);
}
