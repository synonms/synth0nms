#include "Distortion.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr float kMinDrive = 1.0f;
constexpr float kMaxDrive = 20.0f;
constexpr float kMinEnvelopeTimeMs = 1.0f;
constexpr float kMaxEnvelopeTimeMs = 60.0f;
}

float Distortion::sanitizeSample(const float sample)
{
    return std::isfinite(sample) ? sample : 0.0f;
}

void Distortion::initialise(const juce::dsp::ProcessSpec& processSpec)
{
    m_sampleRate = processSpec.sampleRate > 0.0 ? processSpec.sampleRate : 44100.0;
    m_parametersInitialised = false;

    m_enabledMix.reset(m_sampleRate, 0.01);
    m_drive.reset(m_sampleRate, 0.02);
    m_inertia.reset(m_sampleRate, 0.02);
    m_dryWet.reset(m_sampleRate, 0.01);

    reset();
}

void Distortion::reset()
{
    m_envelopeL = 0.0f;
    m_envelopeR = 0.0f;
}

void Distortion::updateParameters(const bool isEnabled, const float drive,
                                   const float inertia, const float dryWet)
{
    const float clampedDrive = std::clamp(drive, kMinDrive, kMaxDrive);
    const float clampedInertia = std::clamp(inertia, 0.0f, 1.0f);
    const float clampedDryWet = std::clamp(dryWet, 0.0f, 1.0f);
    const float targetEnabledMix = isEnabled ? 1.0f : 0.0f;

    if (!m_parametersInitialised)
    {
        m_isEnabled = isEnabled;
        m_enabledMix.setCurrentAndTargetValue(targetEnabledMix);
        m_drive.setCurrentAndTargetValue(clampedDrive);
        m_inertia.setCurrentAndTargetValue(clampedInertia);
        m_dryWet.setCurrentAndTargetValue(clampedDryWet);
        m_parametersInitialised = true;
        return;
    }

    if (isEnabled && !m_isEnabled)
        reset();

    m_isEnabled = isEnabled;
    m_enabledMix.setTargetValue(targetEnabledMix);
    m_drive.setTargetValue(clampedDrive);
    m_inertia.setTargetValue(clampedInertia);
    m_dryWet.setTargetValue(clampedDryWet);
}

void Distortion::modifyBlock(juce::AudioBuffer<float>& buffer, const int numSamples)
{
    const int numChannels = buffer.getNumChannels();
    if (numChannels <= 0 || numSamples <= 0)
        return;

    if (!m_isEnabled && !m_enabledMix.isSmoothing() && m_enabledMix.getCurrentValue() <= 0.0f)
    {
        m_drive.skip(numSamples);
        m_inertia.skip(numSamples);
        m_dryWet.skip(numSamples);
        return;
    }

    for (int sample = 0; sample < numSamples; ++sample)
    {
        const float enabledGain = m_enabledMix.getNextValue();
        const float drive = m_drive.getNextValue();
        const float inertia = m_inertia.getNextValue();
        const float dryWet = m_dryWet.getNextValue();
        const float envelopeTimeMs = kMinEnvelopeTimeMs
                                   + inertia * inertia * (kMaxEnvelopeTimeMs - kMinEnvelopeTimeMs);
        const float envelopeCoefficient = std::exp(
            -1000.0f / (static_cast<float>(m_sampleRate) * envelopeTimeMs));
        const float effectiveMix = dryWet * enabledGain;
        const float dryGain = std::cos(effectiveMix * juce::MathConstants<float>::halfPi);
        const float wetGain = std::sin(effectiveMix * juce::MathConstants<float>::halfPi);

        for (int channel = 0; channel < numChannels; ++channel)
        {
            float* samples = buffer.getWritePointer(channel);
            float& envelope = channel % 2 == 0 ? m_envelopeL : m_envelopeR;
            const float dry = sanitizeSample(samples[sample]);
            envelope = envelopeCoefficient * envelope
                     + (1.0f - envelopeCoefficient) * std::abs(dry);

            const float inertiaSag = 1.0f - 0.65f * inertia * std::min(envelope, 1.0f);
            const float effectiveDrive = std::max(1.0f, drive * inertiaSag);
            const float wet = std::tanh(dry * effectiveDrive) / std::tanh(effectiveDrive);

            samples[sample] = dry * dryGain + wet * wetGain;
        }
    }

    if (!m_isEnabled && !m_enabledMix.isSmoothing() && m_enabledMix.getCurrentValue() <= 0.0f)
        reset();
}
