#include "TptFilter.h"

#include <algorithm>
#include <numbers>

void TptFilter::initialise(const juce::dsp::ProcessSpec& processSpec)
{
    m_sampleRate = processSpec.sampleRate;
}

float TptFilter::modifySample(const float inputSample)
{
    if (m_mode == Mode::None)
    {
        return inputSample; // No filtering applied
    }

    // TPT Solver:
    // We first solve for the HighPass output (h) using the implicit equation
    // h = (input - s1 * (2*R + g) - s2) / (1 + 2*r*g + g*g)
    float denominator = 1.0f + 2.0f * m_dampingCoefficient * (float)m_frequencyCoefficient + (float)(m_frequencyCoefficient * m_frequencyCoefficient);
    float hp = (inputSample - (float)((2.0 * m_dampingCoefficient + m_frequencyCoefficient) * m_state1) - (float)m_state2) / denominator;

    // BandPass is the integral of HighPass
    float bp = (float)m_frequencyCoefficient * hp + (float)m_state1;

    // LowPass is the integral of BandPass
    float lp = (float)m_frequencyCoefficient * bp + (float)m_state2;

    // Update state variables for next sample using the Trapezoidal rule optimisation
    m_state1 = (float)m_frequencyCoefficient * hp + bp;
    m_state2 = (float)m_frequencyCoefficient * bp + lp;

    // Select output based on mode
    switch (m_mode)
    {
        case Mode::LowPass: return lp;
        case Mode::HighPass: return hp;
        case Mode::BandPass: return bp;
        case Mode::Notch: return inputSample - bp; // Notch = Input - BandPass
        default: return inputSample;
    }
}

void TptFilter::setSampleRate(const double sampleRate)
{
    m_sampleRate = sampleRate;
}

void TptFilter::setMode(const Mode mode)
{
    m_mode = mode;
}

void TptFilter::setParameters(const float cutoffHz, const float resonance)
{
    m_cutoffHz = cutoffHz;
    m_resonance = resonance;

    // Clamp cutoff to safe range
    // Limit to roughly 20kHz to maintain stability margin
    const float safeCutoff = std::clamp(cutoffHz, 20.0f, static_cast<float>(m_sampleRate * 0.49));

    // Pre-warp cutoff (the "g" coefficient)
    // Uses tan() approximation for frequency mapping
    m_frequencyCoefficient = std::tan(safeCutoff * std::numbers::pi / m_sampleRate);

    // Map resonance (0..1) to Damping (R)
    // R = 1 / 2Q
    // We map res 0..1 to Q 0.5..25 (self oscillation)
    // A simple mapping: higher resonance -> lower R
    // When res approaches 1.0, R approaches 0.0
    m_dampingCoefficient = 1.0f - std::clamp(resonance, 0.0f, 0.99f);
}

void TptFilter::reset()
{
    m_state1 = 0.0;
    m_state2 = 0.0;
}
