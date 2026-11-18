#include "PolyBlepOscillator.h"

#include <cmath>
#include <numbers>

void PolyBlepOscillator::setSampleRate(const double sampleRate)
{
    this->sampleRate = sampleRate;
    updateIncrement();
}

void PolyBlepOscillator::setFrequency(const double frequencyHz)
{
    this->frequency = frequencyHz;
    updateIncrement();
}

void PolyBlepOscillator::setWaveForm(const WaveForm waveform)
{
    this->currentWaveform = waveform;
}

float PolyBlepOscillator::getNextSample()
{
    if (std::abs(targetIncrement - phaseIncrement) > 0.0000001)
    {
        phaseIncrement += (targetIncrement - phaseIncrement) * smoothingFactor;
    }

    double t = phase;
    double dt = phaseIncrement;
    float output = 0;

    switch (currentWaveform)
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
    phase += phaseIncrement;
    if (phase >= 1.0)
    {
        phase -= 1.0;
    }

    return output;
}

void PolyBlepOscillator::updateIncrement()
{
    double nextInc = frequency / sampleRate;

    // Clamp to prevent Nyquist explosion if frequency is too high
    // Usually capped at sampleRate / 2, or slightly lower
    if (nextInc > 0.5)
    {
        nextInc = 0.5;
    }

    targetIncrement = nextInc;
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
