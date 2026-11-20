#pragma once

#include "ISampleGenerator.h"

class ModEnvelope : public ISampleGenerator
{
public:
    enum class State
    {
        Idle,
        Attack,
        Decay,
        Sustain,
        Release
    };

    virtual ~ModEnvelope() = default;

    // ISampleGenerator
    void initialise(const juce::dsp::ProcessSpec& processSpec) override;
    float getNextSample() override;

    void setSampleRate(double sampleRate);
    // Parameters (in seconds, except Sustain which is 0..1)
    void setParameters(float attackSec, float decaySec, float sustainLevel, float releaseSec);
    void noteOn();
    void noteOff();
    [[nodiscard]] bool isActive() const;

private:
    // External parameters
    double m_sampleRate = 44100;
    float m_attackSec = 0.5;
    float m_decaySec = 0.5;
    float m_sustainLevel = 1.0f;
    float m_releaseSec = 0.5;

    // Internal parameters
    State m_state = State::Idle;
    float m_attackCoeff = 0.1f;
    float m_decayCoeff = 0.1f;
    float m_releaseCoeff = 0.1f;
    float m_currentValue = 0.0f;
    float m_targetValue = 0.0f;

    // Overshoot allows the exponential curve to hit 1.0 in finite time
    // Analog circuits do this by driving the capacitor with higher voltage
    const float m_overshoot = 0.01f;

    // Helper to calculate one-pole coefficient
    [[nodiscard]] float calculateCoeff(float timeSecs) const;
};
