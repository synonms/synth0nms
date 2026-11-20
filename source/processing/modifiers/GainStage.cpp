#include "GainStage.h"

#include <cmath>

void GainStage::initialise(const juce::dsp::ProcessSpec& processSpec)
{
}

float GainStage::modifySample(const float inputSample)
{
    return inputSample * m_currentVelocityGain * m_masterGain;
}

void GainStage::modifyBlock(juce::AudioBuffer<float>& buffer, const int numSamples) const
{
    const float totalGain = m_currentVelocityGain * m_masterGain;
    buffer.applyGain(0, numSamples, totalGain);
}

void GainStage::setVelocity(const float velocity0to1)
{
    m_velocity0to1 = velocity0to1;

    // Map linear velocity (0..1) to a more natural curve
    // x^2 is a cheap and effective approximation of log-like response
    m_currentVelocityGain = velocity0to1 * velocity0to1;
}

void GainStage::setMasterGain(const float gainDecibels)
{
    m_gainDecibels = gainDecibels;

    // Convert dB to linear scalar
    // -6dB ~= 0.5
    m_masterGain = std::pow(10.0f, gainDecibels / 20.0f);
}

