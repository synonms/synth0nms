#include "PolyBlepOscillator.h"

#include <algorithm>
#include <cmath>
#include <numbers>

void PolyBlepOscillator::initialise(const juce::dsp::ProcessSpec& processSpec)
{
    m_sampleRate = processSpec.sampleRate;
    updateIncrement();
}

float PolyBlepOscillator::getNextSample()
{
    return getNextSample(1.0);
}

float PolyBlepOscillator::getNextSample(const double frequencyMultiplier)
{
    if (std::abs(m_targetIncrement - m_phaseIncrement) > 0.0000001)
    {
        m_phaseIncrement += (m_targetIncrement - m_phaseIncrement) * m_smoothingFactor;
    }
    else
    {
        m_phaseIncrement = m_targetIncrement;
    }

    const double t = m_phase;
    const double dt = std::clamp(m_phaseIncrement * frequencyMultiplier, 0.0, 0.5);
    float output = 0;

    switch (m_currentWaveform)
    {
        case WaveForm::Sine:
            output = (float)std::sin(t * 2.0 * std::numbers::pi);
            break;
        case WaveForm::Sawtooth:
            // Naive sawtooth: range [-1, 1]
            output = (float)((2.0 * t) - 1.0);
            // PolyBlep correction: subtract the aliasing residue
            output -= (float)polyBlep(t, dt);
            break;
        case WaveForm::Square:
            // Naive square: +1 if t < 0.5, else - 1
            output = t < 0.5 ? 1.0f : -1.0f;
            // PolyBlep correction for square involves two discontinuities:
            // One at t=0 (rising edge) and one at t=0.5 (falling edge)
            output += (float)polyBlep(t, dt);
            // We shift the phase by 0.5 for the second edge and subtract
            output -= (float)polyBlep(std::fmod(t * 0.5, 1.0), dt);
            break;
        case WaveForm::Triangle:
            // Triangle is the integral of a square wave
            output = (float)(4.0 * std::abs(t - 0.5) - 1.0);
            break;
    }

    // Advance phase
    m_phase += dt;
    if (m_phase >= 1.0)
    {
        m_phase -= 1.0;
    }

    return output;
}


void PolyBlepOscillator::setSampleRate(const double sampleRate)
{
    if (std::abs(sampleRate - m_sampleRate) < 1) return;

    m_sampleRate = sampleRate;
    updateIncrement();
}

void PolyBlepOscillator::setFrequency(const double frequencyHz)
{
    if (std::abs(frequencyHz - m_frequency) < 1e-6) return;

    m_frequency = frequencyHz;
    updateIncrement();
}

void PolyBlepOscillator::setWaveForm(const WaveForm waveform)
{
    m_currentWaveform = waveform;
}


void PolyBlepOscillator::updateIncrement()
{
    double nextInc = m_frequency / m_sampleRate;

    // Clamp to prevent Nyquist explosion if frequency is too high
    // Usually capped at sampleRate / 2, or slightly lower
    if (nextInc > 0.5)
    {
        nextInc = 0.5;
    }

    m_targetIncrement = nextInc;
}

double PolyBlepOscillator::polyBlep(double t, const double dt)
{
    // 0.0 to dt (beginning of cycle)
    if (t < dt)
    {
        t /= dt;
        // Polynomial: 2t - t^2 - 1
        return t + t - t * t - 1.0;
    }

    // 1.0 - dt to 1.0 (End of cycle)
    else if (t > 1.0 - dt)
    {
        t = (t - 1.0) / dt;
        // Polynomial: t^2 + 2t + 1
        return t * t + t + t + 1.0;
    }

    // Rest of the cycle - no correction
    return 0;
}
