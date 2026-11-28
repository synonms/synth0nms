#pragma once

#include "IBlockModifier.h"
#include "../utilities/CircularBuffer.h"

class Reverb : public IBlockModifier
{
public:
    virtual ~Reverb() = default;

    // IBlockModifier
    void initialise(const juce::dsp::ProcessSpec& processSpec) override;
    void modifyBlock(juce::AudioBuffer<float>& buffer, int numSamples) override;

    void updateParameters(bool isEnabled, float dryWet, float size, float density, float colour);
    void reset();

private:
    struct AllpassDiffuser
    {
        CircularBuffer buffer;
        float baseDelayMs = 0.0f;

        void initialise(double sampleRate, float delayMs, float maxScale = 1.0f, float maxModMs = 0.0f);
        void clear();
        float process(float input, float diffusion, float delaySamples);
    };

    static float sanitizeSample(float sample);
    static float processDamping(float input, float& lpState, float& hpState, float lpCoeff, float hpCoeff);
    float msToSamples(float ms) const;
    void clearBuffers();

    double m_sampleRate = 44100.0;
    bool m_isEnabled = false;
    bool m_parametersInitialised = false;
    bool m_buffersCleared = true;

    // Smoothed parameters
    juce::LinearSmoothedValue<float> m_enabledMix { 0.0f };
    juce::LinearSmoothedValue<float> m_dryWet { 0.35f };
    juce::LinearSmoothedValue<float> m_size { 0.5f };
    juce::LinearSmoothedValue<float> m_density { 0.5f };
    juce::LinearSmoothedValue<float> m_colour { 0.5f };

    // Pre-delay
    CircularBuffer m_preDelayL;
    CircularBuffer m_preDelayR;

    // Input tone conditioning
    float m_inputLpStateL = 0.0f;
    float m_inputLpStateR = 0.0f;

    // Input diffusion (2 cascaded allpasses per channel)
    AllpassDiffuser m_inputDiffA1;
    AllpassDiffuser m_inputDiffA2;
    AllpassDiffuser m_inputDiffB1;
    AllpassDiffuser m_inputDiffB2;

    // Figure-8 stereo reverb tank (Dattorro-inspired)
    AllpassDiffuser m_tankModApA;
    CircularBuffer m_tankDelayA1;
    AllpassDiffuser m_tankApA2;
    CircularBuffer m_tankDelayA2;

    AllpassDiffuser m_tankModApB;
    CircularBuffer m_tankDelayB1;
    AllpassDiffuser m_tankApB2;
    CircularBuffer m_tankDelayB2;

    // Tank feedback and damping states
    float m_tankOutA = 0.0f;
    float m_tankOutB = 0.0f;
    float m_lpStateA = 0.0f;
    float m_hpStateA = 0.0f;
    float m_lpStateB = 0.0f;
    float m_hpStateB = 0.0f;

    // Tank modulation LFO phases (radians)
    float m_lfoPhaseA = 0.0f;
    float m_lfoPhaseB = 1.5707963f; // 90 degree quadrature offset
    float m_lfoIncA = 0.0f;
    float m_lfoIncB = 0.0f;
};
