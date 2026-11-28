#include "Reverb.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr float kMinRoomScale = 0.35f;
constexpr float kMaxRoomScale = 1.25f;
constexpr float kMaxPreDelayMs = 18.0f;
constexpr float kTankModDepthMs = 0.45f;
constexpr float kTankModRateAHertz = 0.53f;
constexpr float kTankModRateBHertz = 0.71f;

// Mutually prime-proportioned base delay lengths in milliseconds
constexpr float kInputDiffA1Ms = 4.77f;
constexpr float kInputDiffA2Ms = 12.73f;
constexpr float kInputDiffB1Ms = 3.60f;
constexpr float kInputDiffB2Ms = 9.31f;

constexpr float kTankModApAMs = 22.58f;
constexpr float kTankDelayA1Ms = 149.63f;
constexpr float kTankApA2Ms = 60.48f;
constexpr float kTankDelayA2Ms = 125.00f;

constexpr float kTankModApBMs = 30.51f;
constexpr float kTankDelayB1Ms = 141.70f;
constexpr float kTankApB2Ms = 89.24f;
constexpr float kTankDelayB2Ms = 106.28f;

constexpr float kWetOutputScale = 0.35f;
}

void Reverb::AllpassDiffuser::initialise(const double sampleRate, const float delayMs, const float maxScale, const float maxModMs)
{
    baseDelayMs = delayMs;
    const int maxSamples = static_cast<int>(std::ceil((delayMs * maxScale + maxModMs) * 0.001 * sampleRate)) + 8;
    buffer.setMinimumSize(std::max(16, maxSamples));
}

void Reverb::AllpassDiffuser::clear()
{
    buffer.clear();
}

float Reverb::AllpassDiffuser::process(const float input, const float diffusion, const float delaySamples)
{
    const float delayed = buffer.readSampleInterpolated(delaySamples);
    const float v = input - diffusion * delayed;
    buffer.pushSample(v);
    return delayed + diffusion * v;
}

float Reverb::sanitizeSample(const float sample)
{
    return std::isfinite(sample) ? sample : 0.0f;
}

float Reverb::processDamping(const float input, float& lpState, float& hpState, const float lpCoeff, const float hpCoeff)
{
    // Passive one-pole low-pass for high-frequency absorption
    lpState = (1.0f - lpCoeff) * input + lpCoeff * lpState;

    // Passive one-pole high-pass (DC blocking + brightness tilt)
    hpState = (1.0f - hpCoeff) * lpState + hpCoeff * hpState;
    return lpState - hpState;
}

float Reverb::msToSamples(const float ms) const
{
    return std::max(1.0f, static_cast<float>(ms * 0.001 * m_sampleRate));
}

void Reverb::initialise(const juce::dsp::ProcessSpec& processSpec)
{
    m_sampleRate = processSpec.sampleRate > 0.0 ? processSpec.sampleRate : 44100.0;
    m_parametersInitialised = false;

    m_enabledMix.reset(m_sampleRate, 0.01);
    m_dryWet.reset(m_sampleRate, 0.01);
    m_size.reset(m_sampleRate, 0.04);
    m_density.reset(m_sampleRate, 0.01);
    m_colour.reset(m_sampleRate, 0.01);

    const auto makeDelaySize = [this](const float delayMs, const float scale = 1.0f)
    {
        const int maxSamples = static_cast<int>(std::ceil(delayMs * scale * 0.001 * m_sampleRate)) + 8;
        return std::max(16, maxSamples);
    };

    m_preDelayL.setMinimumSize(makeDelaySize(kMaxPreDelayMs));
    m_preDelayR.setMinimumSize(makeDelaySize(kMaxPreDelayMs));

    m_inputDiffA1.initialise(m_sampleRate, kInputDiffA1Ms);
    m_inputDiffA2.initialise(m_sampleRate, kInputDiffA2Ms);
    m_inputDiffB1.initialise(m_sampleRate, kInputDiffB1Ms);
    m_inputDiffB2.initialise(m_sampleRate, kInputDiffB2Ms);

    m_tankModApA.initialise(m_sampleRate, kTankModApAMs, kMaxRoomScale, kTankModDepthMs);
    m_tankDelayA1.setMinimumSize(makeDelaySize(kTankDelayA1Ms, kMaxRoomScale));
    m_tankApA2.initialise(m_sampleRate, kTankApA2Ms, kMaxRoomScale);
    m_tankDelayA2.setMinimumSize(makeDelaySize(kTankDelayA2Ms, kMaxRoomScale));

    m_tankModApB.initialise(m_sampleRate, kTankModApBMs, kMaxRoomScale, kTankModDepthMs);
    m_tankDelayB1.setMinimumSize(makeDelaySize(kTankDelayB1Ms, kMaxRoomScale));
    m_tankApB2.initialise(m_sampleRate, kTankApB2Ms, kMaxRoomScale);
    m_tankDelayB2.setMinimumSize(makeDelaySize(kTankDelayB2Ms, kMaxRoomScale));

    const float twoPiOverSr = static_cast<float>(juce::MathConstants<double>::twoPi / m_sampleRate);
    m_lfoIncA = kTankModRateAHertz * twoPiOverSr;
    m_lfoIncB = kTankModRateBHertz * twoPiOverSr;

    reset();
}

void Reverb::reset()
{
    clearBuffers();
    m_lfoPhaseA = 0.0f;
    m_lfoPhaseB = juce::MathConstants<float>::halfPi;
}

void Reverb::clearBuffers()
{
    m_preDelayL.clear();
    m_preDelayR.clear();

    m_inputLpStateL = 0.0f;
    m_inputLpStateR = 0.0f;

    m_inputDiffA1.clear();
    m_inputDiffA2.clear();
    m_inputDiffB1.clear();
    m_inputDiffB2.clear();

    m_tankModApA.clear();
    m_tankDelayA1.clear();
    m_tankApA2.clear();
    m_tankDelayA2.clear();

    m_tankModApB.clear();
    m_tankDelayB1.clear();
    m_tankApB2.clear();
    m_tankDelayB2.clear();

    m_tankOutA = 0.0f;
    m_tankOutB = 0.0f;
    m_lpStateA = 0.0f;
    m_hpStateA = 0.0f;
    m_lpStateB = 0.0f;
    m_hpStateB = 0.0f;

    m_buffersCleared = true;
}

void Reverb::updateParameters(const bool isEnabled, const float dryWet, const float size, const float density, const float colour)
{
    const float clampedDryWet = std::clamp(dryWet, 0.0f, 1.0f);
    const float clampedSize = std::clamp(size, 0.0f, 1.0f);
    const float clampedDensity = std::clamp(density, 0.0f, 1.0f);
    const float clampedColour = std::clamp(colour, 0.0f, 1.0f);
    const float targetEnabledMix = isEnabled ? 1.0f : 0.0f;

    if (!m_parametersInitialised)
    {
        m_isEnabled = isEnabled;
        m_enabledMix.setCurrentAndTargetValue(targetEnabledMix);
        m_dryWet.setCurrentAndTargetValue(clampedDryWet);
        m_size.setCurrentAndTargetValue(clampedSize);
        m_density.setCurrentAndTargetValue(clampedDensity);
        m_colour.setCurrentAndTargetValue(clampedColour);
        m_parametersInitialised = true;
        return;
    }

    // If re-enabling after being completely bypassed, ensure buffers are clean
    if (isEnabled && !m_isEnabled && !m_enabledMix.isSmoothing() && m_enabledMix.getCurrentValue() <= 0.0f && !m_buffersCleared)
    {
        clearBuffers();
    }

    m_isEnabled = isEnabled;
    m_enabledMix.setTargetValue(targetEnabledMix);
    m_dryWet.setTargetValue(clampedDryWet);
    m_size.setTargetValue(clampedSize);
    m_density.setTargetValue(clampedDensity);
    m_colour.setTargetValue(clampedColour);
}

void Reverb::modifyBlock(juce::AudioBuffer<float>& buffer, const int numSamples)
{
    const int numChannels = buffer.getNumChannels();
    if (numChannels <= 0 || numSamples <= 0)
        return;

    // Fast bit-exact bypass when disabled and fade-out has finished
    if (!m_isEnabled && !m_enabledMix.isSmoothing() && m_enabledMix.getCurrentValue() <= 0.0f)
    {
        if (!m_buffersCleared)
            clearBuffers();

        m_dryWet.skip(numSamples);
        m_size.skip(numSamples);
        m_density.skip(numSamples);
        m_colour.skip(numSamples);
        return;
    }

    m_buffersCleared = false;

    const float inputDiffA1Samples = msToSamples(kInputDiffA1Ms);
    const float inputDiffA2Samples = msToSamples(kInputDiffA2Ms);
    const float inputDiffB1Samples = msToSamples(kInputDiffB1Ms);
    const float inputDiffB2Samples = msToSamples(kInputDiffB2Ms);

    const float tankModDepthSamples = static_cast<float>(kTankModDepthMs * 0.001 * m_sampleRate);
    const float maxCutoffHz = static_cast<float>(0.45 * m_sampleRate);
    const float twoPiOverSr = static_cast<float>(juce::MathConstants<double>::twoPi / m_sampleRate);

    float* leftChannel = buffer.getWritePointer(0);
    float* rightChannel = numChannels > 1 ? buffer.getWritePointer(1) : nullptr;

    for (int sample = 0; sample < numSamples; ++sample)
    {
        const float enabledGain = m_enabledMix.getNextValue();
        const float dryWet = m_dryWet.getNextValue();
        const float size = m_size.getNextValue();
        const float density = m_density.getNextValue();
        const float colour = m_colour.getNextValue();

        const float dryL = sanitizeSample(leftChannel[sample]);
        const float dryR = rightChannel != nullptr ? sanitizeSample(rightChannel[sample]) : dryL;

        // Size controls both virtual room scale (delay lengths) and decay feedback
        const float roomScale = kMinRoomScale + (kMaxRoomScale - kMinRoomScale) * size;
        const float decay = 0.18f + 0.64f * std::pow(size, 0.75f);
        const float preDelaySamples = msToSamples(2.0f + 14.0f * size);

        // Density controls input and tank allpass diffusion coefficients
        const float inDiff1 = 0.25f + 0.50f * density;
        const float inDiff2 = 0.20f + 0.425f * density;
        const float tankDiff1 = 0.25f + 0.45f * density;
        const float tankDiff2 = 0.15f + 0.35f * density;

        // Colour controls tone damping: dark/warm (0.0) <-> bright/airy (1.0)
        const float lpCutoffHz = std::min(maxCutoffHz, 900.0f * std::pow(20.0f, colour));
        const float hpCutoffHz = std::min(maxCutoffHz * 0.25f, 30.0f * std::pow(12.0f, colour));
        const float inputLpCutoffHz = std::min(maxCutoffHz, 2200.0f * std::pow(8.5f, colour));

        const float lpCoeff = std::exp(-twoPiOverSr * lpCutoffHz);
        const float hpCoeff = std::exp(-twoPiOverSr * hpCutoffHz);
        const float inputLpCoeff = std::exp(-twoPiOverSr * inputLpCutoffHz);

        // Pre-delay
        m_preDelayL.pushSample(dryL);
        m_preDelayR.pushSample(dryR);
        float preL = m_preDelayL.readSampleInterpolated(preDelaySamples);
        float preR = m_preDelayR.readSampleInterpolated(preDelaySamples);

        // Input tone shaping
        m_inputLpStateL = (1.0f - inputLpCoeff) * preL + inputLpCoeff * m_inputLpStateL;
        m_inputLpStateR = (1.0f - inputLpCoeff) * preR + inputLpCoeff * m_inputLpStateR;

        // Stereo input allpass diffusion
        float diffL = m_inputDiffA1.process(m_inputLpStateL, inDiff1, inputDiffA1Samples);
        diffL = m_inputDiffA2.process(diffL, inDiff2, inputDiffA2Samples);

        float diffR = m_inputDiffB1.process(m_inputLpStateR, inDiff1, inputDiffB1Samples);
        diffR = m_inputDiffB2.process(diffR, inDiff2, inputDiffB2Samples);

        // Feed diffused stereo signals into cross-coupled figure-8 tank
        const float tankInA = 0.7f * diffL + 0.3f * diffR;
        const float tankInB = 0.7f * diffR + 0.3f * diffL;

        // Advance tank LFOs for shimmer/anti-metallic modulation
        m_lfoPhaseA += m_lfoIncA;
        if (m_lfoPhaseA >= juce::MathConstants<float>::twoPi)
            m_lfoPhaseA -= juce::MathConstants<float>::twoPi;

        m_lfoPhaseB += m_lfoIncB;
        if (m_lfoPhaseB >= juce::MathConstants<float>::twoPi)
            m_lfoPhaseB -= juce::MathConstants<float>::twoPi;

        const float modA = std::sin(m_lfoPhaseA) * tankModDepthSamples;
        const float modB = std::sin(m_lfoPhaseB) * tankModDepthSamples;

        const float modApALen = std::max(1.0f, msToSamples(kTankModApAMs * roomScale) + modA);
        const float delayA1Len = msToSamples(kTankDelayA1Ms * roomScale);
        const float apA2Len = msToSamples(kTankApA2Ms * roomScale);
        const float delayA2Len = msToSamples(kTankDelayA2Ms * roomScale);

        const float modApBLen = std::max(1.0f, msToSamples(kTankModApBMs * roomScale) + modB);
        const float delayB1Len = msToSamples(kTankDelayB1Ms * roomScale);
        const float apB2Len = msToSamples(kTankApB2Ms * roomScale);
        const float delayB2Len = msToSamples(kTankDelayB2Ms * roomScale);

        // Tank Branch A
        float a = tankInA + m_tankOutB;
        a = m_tankModApA.process(a, -tankDiff1, modApALen);
        m_tankDelayA1.pushSample(a);
        a = m_tankDelayA1.readSampleInterpolated(delayA1Len);
        a = processDamping(a, m_lpStateA, m_hpStateA, lpCoeff, hpCoeff);
        a *= decay;
        a = m_tankApA2.process(a, tankDiff2, apA2Len);
        m_tankDelayA2.pushSample(a);
        const float nextTankOutA = m_tankDelayA2.readSampleInterpolated(delayA2Len);

        // Tank Branch B
        float b = tankInB + m_tankOutA;
        b = m_tankModApB.process(b, -tankDiff1, modApBLen);
        m_tankDelayB1.pushSample(b);
        b = m_tankDelayB1.readSampleInterpolated(delayB1Len);
        b = processDamping(b, m_lpStateB, m_hpStateB, lpCoeff, hpCoeff);
        b *= decay;
        b = m_tankApB2.process(b, tankDiff2, apB2Len);
        m_tankDelayB2.pushSample(b);
        const float nextTankOutB = m_tankDelayB2.readSampleInterpolated(delayB2Len);

        m_tankOutA = nextTankOutA;
        m_tankOutB = nextTankOutB;

        // Multi-tap decorrelated stereo readout (Dattorro-style)
        float wetL = 0.0f;
        wetL += m_tankDelayB1.readSampleInterpolated(delayB1Len * 0.063f);
        wetL += m_tankDelayB1.readSampleInterpolated(delayB1Len * 0.705f);
        wetL -= m_tankApB2.buffer.readSampleInterpolated(apB2Len * 0.720f);
        wetL += m_tankDelayB2.readSampleInterpolated(delayB2Len * 0.631f);
        wetL -= m_tankDelayA1.readSampleInterpolated(delayA1Len * 0.447f);
        wetL -= m_tankApA2.buffer.readSampleInterpolated(apA2Len * 0.104f);
        wetL -= m_tankDelayA2.readSampleInterpolated(delayA2Len * 0.505f);
        wetL *= kWetOutputScale;

        float wetR = 0.0f;
        wetR += m_tankDelayA1.readSampleInterpolated(delayA1Len * 0.080f);
        wetR += m_tankDelayA1.readSampleInterpolated(delayA1Len * 0.815f);
        wetR -= m_tankApA2.buffer.readSampleInterpolated(apA2Len * 0.682f);
        wetR += m_tankDelayA2.readSampleInterpolated(delayA2Len * 0.719f);
        wetR -= m_tankDelayB1.readSampleInterpolated(delayB1Len * 0.501f);
        wetR -= m_tankApB2.buffer.readSampleInterpolated(apB2Len * 0.126f);
        wetR -= m_tankDelayB2.readSampleInterpolated(delayB2Len * 0.438f);
        wetR *= kWetOutputScale;

        // Equal-power dry/wet mix gated smoothly by the on/off toggle
        const float effectiveMix = dryWet * enabledGain;
        const float dryGain = std::cos(effectiveMix * juce::MathConstants<float>::halfPi);
        const float wetGain = std::sin(effectiveMix * juce::MathConstants<float>::halfPi);

        const float outL = dryL * dryGain + wetL * wetGain;
        const float outR = dryR * dryGain + wetR * wetGain;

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
    {
        clearBuffers();
    }
}
