#pragma once

#include "IBlockModifier.h"
#include "ISampleModifier.h"

class GainStage : public ISampleModifier, public IBlockModifier
{
public:
    virtual ~GainStage() = default;

    // ISampleModifier
    void initialise(const juce::dsp::ProcessSpec& processSpec) override;
    float modifySample(float inputSample) override;

    // IBlockModifier
    void modifyBlock(juce::AudioBuffer<float>& buffer, int numSamples) const override;

    void setVelocity(float velocity0to1);
    void setMasterGain(float gainDecibels);

private:
    // External parameters
    float m_velocity0to1 = 0;
    float m_gainDecibels = 0;

    // Internal parameters
    float m_currentVelocityGain = 0;
    float m_masterGain = 1; // Default unity gain (0dB)
};
