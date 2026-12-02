#include "Delay.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr float kMinDelayMs = 10.0f;
constexpr float kMaxDelayMs = 2000.0f;
constexpr float kMaxFeedback = 0.90f;
constexpr float kMaxModulationMs = 1.5f;
constexpr float kFeedbackDampingHz = 6500.0f;
}

float Delay::sanitizeSample(const float sample)
{
    return std::isfinite(sample) ? sample : 0.0f;
}

void Delay::initialise(const juce::dsp::ProcessSpec& processSpec)
{
    m_sampleRate = processSpec.sampleRate > 0.0 ? processSpec.sampleRate : 44100.0;
    m_parametersInitialised = false;

    m_enabledMix.reset(m_sampleRate, 0.01);
    m_dryWet.reset(m_sampleRate, 0.01);
    m_delayTimeMs.reset(m_sampleRate, 0.04);
    m_feedback.reset(m_sampleRate, 0.02);
    m_rate.reset(m_sampleRate, 0.02);

    const int maxDelaySamples = static_cast<int>(std::ceil(
        (kMaxDelayMs + kMaxModulationMs) * 0.001 * m_sampleRate)) + 8;
    m_bufferL.setMinimumSize(maxDelaySamples);
    m_bufferR.setMinimumSize(maxDelaySamples);

    reset();
}

void Delay::reset()
{
    clearBuffers();
    m_modulationPhase = 0.0f;
}

void Delay::clearBuffers()
{
    m_bufferL.clear();
    m_bufferR.clear();
    m_dampingStateL = 0.0f;
    m_dampingStateR = 0.0f;
    m_buffersCleared = true;
}

void Delay::updateParameters(const bool isEnabled, const float dryWet, const float delayTimeMs,
                              const float feedback, const float rate)
{
    const float clampedDryWet = std::clamp(dryWet, 0.0f, 1.0f);
    const float clampedDelayTimeMs = std::clamp(delayTimeMs, kMinDelayMs, kMaxDelayMs);
    const float clampedFeedback = std::clamp(feedback, 0.0f, kMaxFeedback);
    const float clampedRate = std::max(0.0f, rate);
    const float targetEnabledMix = isEnabled ? 1.0f : 0.0f;

    if (!m_parametersInitialised)
    {
        m_isEnabled = isEnabled;
        m_enabledMix.setCurrentAndTargetValue(targetEnabledMix);
        m_dryWet.setCurrentAndTargetValue(clampedDryWet);
        m_delayTimeMs.setCurrentAndTargetValue(clampedDelayTimeMs);
        m_feedback.setCurrentAndTargetValue(clampedFeedback);
        m_rate.setCurrentAndTargetValue(clampedRate);
        m_parametersInitialised = true;
        return;
    }

    if (isEnabled && !m_isEnabled && !m_enabledMix.isSmoothing()
        && m_enabledMix.getCurrentValue() <= 0.0f && !m_buffersCleared)
    {
        clearBuffers();
    }

    m_isEnabled = isEnabled;
    m_enabledMix.setTargetValue(targetEnabledMix);
    m_dryWet.setTargetValue(clampedDryWet);
    m_delayTimeMs.setTargetValue(clampedDelayTimeMs);
    m_feedback.setTargetValue(clampedFeedback);
    m_rate.setTargetValue(clampedRate);
}

void Delay::modifyBlock(juce::AudioBuffer<float>& buffer, const int numSamples)
{
    const int numChannels = buffer.getNumChannels();
    if (numChannels <= 0 || numSamples <= 0)
        return;

    if (!m_isEnabled && !m_enabledMix.isSmoothing() && m_enabledMix.getCurrentValue() <= 0.0f)
    {
        if (!m_buffersCleared)
            clearBuffers();

        m_dryWet.skip(numSamples);
        m_delayTimeMs.skip(numSamples);
        m_feedback.skip(numSamples);
        m_rate.skip(numSamples);
        return;
    }

    m_buffersCleared = false;

    const float sampleRate = static_cast<float>(m_sampleRate);
    const float dampingCoefficient = std::exp(
        -juce::MathConstants<float>::twoPi * kFeedbackDampingHz / sampleRate);
    const float phaseIncrementScale = juce::MathConstants<float>::twoPi / sampleRate;

    float* leftChannel = buffer.getWritePointer(0);
    float* rightChannel = numChannels > 1 ? buffer.getWritePointer(1) : nullptr;

    for (int sample = 0; sample < numSamples; ++sample)
    {
        const float enabledGain = m_enabledMix.getNextValue();
        const float dryWet = m_dryWet.getNextValue();
        const float delayTimeMs = m_delayTimeMs.getNextValue();
        const float feedback = m_feedback.getNextValue();
        const float rate = m_rate.getNextValue();

        const float dryL = sanitizeSample(leftChannel[sample]);
        const float dryR = rightChannel != nullptr ? sanitizeSample(rightChannel[sample]) : dryL;

        m_modulationPhase += phaseIncrementScale * rate;
        if (m_modulationPhase >= juce::MathConstants<float>::twoPi)
            m_modulationPhase -= juce::MathConstants<float>::twoPi;

        const float modulationSamples = std::sin(m_modulationPhase) * kMaxModulationMs * 0.001f * sampleRate;
        const float delaySamples = std::max(1.0f, delayTimeMs * 0.001f * sampleRate);
        float delayedL = sanitizeSample(m_bufferL.readSampleInterpolated(delaySamples + modulationSamples));
        float delayedR = sanitizeSample(m_bufferR.readSampleInterpolated(delaySamples - modulationSamples));

        m_dampingStateL = (1.0f - dampingCoefficient) * delayedL + dampingCoefficient * m_dampingStateL;
        m_dampingStateR = (1.0f - dampingCoefficient) * delayedR + dampingCoefficient * m_dampingStateR;

        m_bufferL.pushSample(sanitizeSample(dryL + m_dampingStateR * feedback));
        m_bufferR.pushSample(sanitizeSample(dryR + m_dampingStateL * feedback));

        const float effectiveMix = dryWet * enabledGain;
        const float dryGain = std::cos(effectiveMix * juce::MathConstants<float>::halfPi);
        const float wetGain = std::sin(effectiveMix * juce::MathConstants<float>::halfPi);
        const float outL = dryL * dryGain + delayedL * wetGain;
        const float outR = dryR * dryGain + delayedR * wetGain;

        if (rightChannel != nullptr)
        {
            leftChannel[sample] = outL;
            rightChannel[sample] = outR;
        }
        else
        {
            leftChannel[sample] = 0.5f * (outL + outR);
        }
    }

    if (!m_isEnabled && !m_enabledMix.isSmoothing() && m_enabledMix.getCurrentValue() <= 0.0f)
        clearBuffers();
}
