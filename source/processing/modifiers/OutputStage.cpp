#include "OutputStage.h"

#include <algorithm>
#include <cmath>

void OutputStage::initialise(const juce::dsp::ProcessSpec& processSpec)
{
    m_gain.initialise(processSpec);
    m_gain.setVelocity(1.0f);
    m_limiterGain = 1.0f;
    m_releaseCoefficient = static_cast<float>(std::exp(-1.0 / (0.1 * processSpec.sampleRate)));
}

void OutputStage::process(juce::AudioBuffer<float>& buffer, const float masterGain)
{
    m_gain.setGainLinear(2.0f * masterGain);
    m_gain.modifyBlock(buffer, buffer.getNumSamples());

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        float peak = 0.0f;
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        {
            const float value = buffer.getSample(channel, sample);
            if (std::isfinite(value))
                peak = std::max(peak, std::abs(value));
            else
                buffer.setSample(channel, sample, 0.0f);
        }

        const float targetGain = peak > peakCeiling ? peakCeiling / peak : 1.0f;
        if (targetGain < m_limiterGain)
            m_limiterGain = targetGain;
        else
            m_limiterGain = 1.0f - (1.0f - m_limiterGain) * m_releaseCoefficient;
        m_limiterGain = std::min(m_limiterGain, targetGain);

        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            buffer.setSample(channel, sample, std::clamp(buffer.getSample(channel, sample) * m_limiterGain,
                                                         -peakCeiling, peakCeiling));
    }
}
