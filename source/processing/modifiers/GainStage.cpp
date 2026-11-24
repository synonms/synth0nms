#include "GainStage.h"

#include <cmath>

void GainStage::initialise(const juce::dsp::ProcessSpec& processSpec)
{
    m_masterGain.reset(processSpec.sampleRate, 0.01);
    m_gainInitialised = false;
}

float GainStage::modifySample(const float inputSample)
{
    return inputSample * m_currentVelocityGain * m_masterGain.getNextValue();
}

void GainStage::modifyBlock(juce::AudioBuffer<float>& buffer, const int numSamples)
{
    for (int sample = 0; sample < numSamples; ++sample)
    {
        const float totalGain = m_currentVelocityGain * m_masterGain.getNextValue();
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            buffer.setSample(channel, sample, buffer.getSample(channel, sample) * totalGain);
    }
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
    const float gain = std::pow(10.0f, gainDecibels / 20.0f);
    if (!m_gainInitialised)
    {
        m_masterGain.setCurrentAndTargetValue(gain);
        m_gainInitialised = true;
    }
    else
        m_masterGain.setTargetValue(gain);
}

void GainStage::snapGainToTarget()
{
    m_masterGain.setCurrentAndTargetValue(m_masterGain.getTargetValue());
}
