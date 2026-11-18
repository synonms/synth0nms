#pragma once

class ModEnvelope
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

    void setSampleRate(double sr);
    // Parameters (in seconds, except Sustain which is 0..1)
    void setParameters(float attackSec, float decaySec, float sustainLevel, float releaseSec);
    void noteOn();
    void noteOff();
    float getNextSample();
    bool isActive() const;

private:
    State state = State::Idle;
    float currentValue = 0.0f;
    float targetValue = 0.0f;
    float sustainLevel = 1.0f;

    // Coefficients determine speed
    float attackCoeff = 0.1f;
    float decayCoeff = 0.1f;
    float releaseCoeff = 0.1f;

    // Overshoot allows the exponential curve to hit 1.0 in finite time
    // Analog circuits do this by driving the capacitor with higher voltage
    const float overshoot = 0.01f;
    double sampleRate = 44100;

    // Helper to calculate one-pole coefficient
    float calculateCoeff(float timeSecs);
};
