#pragma once

class PolyBlepOscillator
{
public:
    enum class WaveForm
    {
        Sine,
        Sawtooth,
        Square,
        Triangle
    };

    void setSampleRate(double sampleRate);
    void setFrequency(double frequencyHz);
    void setWaveForm(WaveForm waveform);
    // Main processing function called per sample
    float getNextSample();

private:
    double sampleRate = 44100;
    double frequency = 440;
    double phase = 0;
    double phaseIncrement = 0;
    double targetIncrement = 0;
    double smoothingFactor = 0.005; // Tuned for responsiveness v smoothness
    WaveForm currentWaveform = WaveForm::Sine;

    void updateIncrement();
    // The PolyBlep residual function
    // Calculates the "softening" curve for the discontinuity
    // t: currentPhase (0..1)
    // dt: phase increment per sample
    double polyBlep(double t, double dt);
};
