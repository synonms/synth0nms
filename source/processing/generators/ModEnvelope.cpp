#include "ModEnvelope.h"

#include <algorithm>

void ModEnvelope::initialise(const juce::dsp::ProcessSpec& processSpec)
{
    m_sampleRate = processSpec.sampleRate;
}

float ModEnvelope::getNextSample()
{
    if (!m_isEnabled) return 0.0f;

    switch (m_state)
    {
        case State::Idle:
            m_currentValue = 0.0f;
            break;
        case State::Attack:
            // Move towards target (overshoot > 1.0)
            m_currentValue += (m_targetValue - m_currentValue) * m_attackCoeff;
            // If we passed 1.0, clamp and switch to decay
            if (m_currentValue >= 1.0f)
            {
                m_currentValue = 1.0f;
                m_targetValue = m_sustainLevel;
                m_state = State::Decay;
            }
            break;
        case State::Decay:
            // Move towards sustain level
            m_currentValue += (m_targetValue - m_currentValue) * m_decayCoeff;
            // Check if we are "close enough" (within 0.001)
            if (std::abs(m_currentValue - m_sustainLevel < 0.001f))
            {
                m_currentValue = m_sustainLevel;
                m_state = State::Sustain;
            }
            break;
        case State::Sustain:
            // Hold value (allow it to drift if sustain moves
            m_currentValue = m_sustainLevel;
            break;
        case State::Release:
            // Move towards 0
            m_currentValue += (m_targetValue - m_currentValue) * m_releaseCoeff;
            // If effectively zero, switch to idle to save CPU
            if (m_currentValue < 0.001f)
            {
                m_currentValue = 0.0f;
                m_state = State::Idle;
            }
            break;
    }

    return m_currentValue;
}

void ModEnvelope::setSampleRate(const double sampleRate)
{
    m_sampleRate = sampleRate;
}

void ModEnvelope::setParameters(const float attackSec, const float decaySec, const float sustainLevel, const float releaseSec)
{
    m_attackSec = attackSec;
    m_decaySec = decaySec;
    m_releaseSec = releaseSec;

    m_sustainLevel = std::ranges::clamp(sustainLevel, 0.0f, 1.0f);

    // Calculate coefficients (coefficient = exp(-1 / (time * rate))
    // We use a simplified approximation for real-time tuning
    // Smaller coefficient = faster change
    m_attackCoeff = calculateCoeff(attackSec);
    m_decayCoeff = calculateCoeff(decaySec);
    m_releaseCoeff = calculateCoeff(releaseSec);
}

void ModEnvelope::noteOn()
{
    m_targetValue = 1.0f + m_overshoot; // Overshoot to make attack reach 1.0 faster
    m_state = State::Attack;
}

void ModEnvelope::noteOff()
{
    m_targetValue = 0.0f;
    m_state = State::Release;
}

bool ModEnvelope::isActive() const
{
    return m_state != State::Idle;
}

float ModEnvelope::calculateCoeff(const float timeSecs) const
{
    if (timeSecs <= 0.001f) return 1.0f;

    // Formula: 1 - exp(-1 / (time * sampleRate))
    // Approximation: 1 / (time * sampleRate) * scaling
    return static_cast<float>(1.0 / (timeSecs * m_sampleRate * 0.3));
}
