#include "TptFilter.h"

#include <algorithm>
#include <bits/valarray_after.h>

void TptFilter::setSampleRate(const double sr)
{
    sampleRate = sr;
}

void TptFilter::setMode(Mode newMode)
{
    mode = newMode;
}

void TptFilter::setParameters(const float cutoffHz, const float resonance)
{
    // Clamp cutoff to safe range
    // Limit to roughly 20kHz to maintain stability margin
    float safeCutoff = std::clamp(cutoffHz, 20.0f, (float)(sampleRate * 0.49));

    // Pre-warp cutoff (the "g" coefficient)
    // Uses tan() approximation for frequency mapping
    g = std::tan(safeCutoff * std::numbers::pi / sampleRate);

    // Map resonance (0..1) to Damping (R)
    // R = 1 / 2Q
    // We map res 0..1 to Q 0.5..25 (self oscillation)
    // A simple mapping: higher resonance -> lower R
    // When res approaches 1.0, R approaches 0.0
    R = 1.0f - std::clamp(resonance, 0.0f, 0.99f);
}

void TptFilter::reset()
{
    s1 = 0.0;
    s2 = 0.0;
}

float TptFilter::process(float input)
{
    // TPT Solver:
    // We first solve for the HighPass output (h) using the implicit equation
    // h = (input - s1 * (2*R + g) - s2) / (1 + 2*r*g + g*g)
    float denominator = 1.0f + 2.0f * R * (float)g + (float)(g*g);
    float hp = (input - (float)((2.0 * R + g) * s1) - (float)s2) / denominator;

    // BandPass is the integral of HighPass
    float bp = (float)g * hp + (float)s1;

    // LowPass is the integral of BandPass
    float lp = (float)g * bp + (float)s2;

    // Update state variables for next sample using the Trapezoidal rule optimisation
    s1 = (float)g * hp + bp;
    s2 = (float)g * bp + lp;

    // Select output based on mode
    switch (mode)
    {
        case Mode::LowPass: return lp;
        case Mode::HighPass: return hp;
        case Mode::BandPass: return bp;
        case Mode::Notch: return input - bp; // Notch = Input - BandPass
        default: return lp;
    }
}
