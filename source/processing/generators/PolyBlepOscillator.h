#pragma once

#include "ISampleGenerator.h"

class PolyBlepOscillator : public ISampleGenerator
{
public:
    enum class WaveForm
    {
        Sine,
        Sawtooth,
        Square,
        Triangle
    };

    virtual ~PolyBlepOscillator() = default;

    // ISampleGenerator
    void initialise(const juce::dsp::ProcessSpec& processSpec) override;
    float getNextSample() override;
    float getNextSample(double frequencyMultiplier);

    void setSampleRate(double sampleRate);
    void setFrequency(double frequencyHz);
    void setWaveForm(WaveForm waveform);

private:
    // External parameters
    double m_sampleRate = 44100;
    double m_frequency = 440;
    WaveForm m_currentWaveform = WaveForm::Sine;

    // Internal parameters
    double m_phase = 0;
    double m_phaseIncrement = 0;
    double m_targetIncrement = 0;
    double m_smoothingFactor = 0.005; // Tuned for responsiveness v smoothness

    void updateIncrement();
    // The PolyBlep residual function
    // Calculates the "softening" curve for the discontinuity
    // t: currentPhase (0..1)
    // dt: phase increment per sample
    static double polyBlep(double t, double dt);
};
