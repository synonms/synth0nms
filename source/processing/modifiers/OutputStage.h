#pragma once

#include "GainStage.h"

class OutputStage
{
public:
    static constexpr float peakCeiling = 0.8912509f; // -1 dBFS

    void initialise(const juce::dsp::ProcessSpec& processSpec);
    void process(juce::AudioBuffer<float>& buffer, float masterGain);

private:
    GainStage m_gain;
    float m_limiterGain = 1.0f;
    float m_releaseCoefficient = 0.0f;
};
