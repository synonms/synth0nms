#pragma once

#include "IBlockModifier.h"
#include "../utilities/CircularBuffer.h"

class Delay : public IBlockModifier
{
public:
    virtual ~Delay() = default;

    void initialise(const juce::dsp::ProcessSpec& processSpec) override;
    void modifyBlock(juce::AudioBuffer<float>& buffer, int numSamples) override;

    void updateParameters(bool isEnabled, float dryWet, float delayTimeMs, float feedback, float rate);
    void reset();

private:
    static float sanitizeSample(float sample);
    void clearBuffers();

    double m_sampleRate = 44100.0;
    bool m_isEnabled = false;
    bool m_parametersInitialised = false;
    bool m_buffersCleared = true;

    juce::LinearSmoothedValue<float> m_enabledMix { 0.0f };
    juce::LinearSmoothedValue<float> m_dryWet { 0.35f };
    juce::LinearSmoothedValue<float> m_delayTimeMs { 375.0f };
    juce::LinearSmoothedValue<float> m_feedback { 0.35f };
    juce::LinearSmoothedValue<float> m_rate { 0.5f };

    CircularBuffer m_bufferL;
    CircularBuffer m_bufferR;

    float m_dampingStateL = 0.0f;
    float m_dampingStateR = 0.0f;
    float m_modulationPhase = 0.0f;
};
