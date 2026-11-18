#include "ModEnvelope.h"

#include <algorithm>

void ModEnvelope::setSampleRate(const double sr)
{
    sampleRate = sr;
}

void ModEnvelope::setParameters(const float attackSec, const float decaySec, const float sustainLevel, const float releaseSec)
{
    this->sustainLevel = std::ranges::clamp(sustainLevel, 0.0f, 1.0f);

    // Calculate coefficients (coefficient = exp(-1 / (time * rate))
    // We use a simplified approximation for real-time tuning
    // Smaller coefficient = faster change
    attackCoeff = calculateCoeff(attackSec);
    decayCoeff = calculateCoeff(decaySec);
    releaseCoeff = calculateCoeff(releaseSec);
}

void ModEnvelope::noteOn()
{
    targetValue = 1.0f + overshoot; // Overshoot to make attack reach 1.0 faster
    state = State::Attack;
}

void ModEnvelope::noteOff()
{
    targetValue = 0.0f;
    state = State::Release;
}

float ModEnvelope::getNextSample()
{
    switch (state)
    {
        case State::Idle:
            currentValue = 0.0f;
            break;
        case State::Attack:
            // Move towards target (overshoot > 1.0)
            currentValue += (targetValue - currentValue) * attackCoeff;
            // If we passed 1.0, clamp and switch to decay
            if (currentValue >= 1.0f)
            {
                currentValue = 1.0f;
                targetValue = sustainLevel;
                state = State::Decay;
            }
            break;
        case State::Decay:
            // Move towards sustain level
            currentValue += (targetValue - currentValue) * decayCoeff;
            // Check if we are "close enough" (within 0.001)
            if (std::abs(currentValue - sustainLevel < 0.001f))
            {
                currentValue = sustainLevel;
                state = State::Sustain;
            }
            break;
        case State::Sustain:
            // Hold value (allow it to drift if sustain moves
            currentValue = sustainLevel;
            break;
        case State::Release:
            // Move towards 0
            currentValue += (targetValue - currentValue) * releaseCoeff;
            // If effectively zero, switch to idle to save CPU
            if (currentValue < 0.001f)
            {
                currentValue = 0.0f;
                state = State::Idle;
            }
            break;
    }

    return currentValue;
}

bool ModEnvelope::isActive() const
{
    return state != State::Idle;
}

float ModEnvelope::calculateCoeff(const float timeSecs)
{
    if (timeSecs <= 0.001f) return 1.0f;

    // Formula: 1 - exp(-1 / (time * sampleRate))
    // Approximation: 1 / (time * sampleRate) * scaling
    return (float)(1.0 / (timeSecs * sampleRate * 0.3));
}
