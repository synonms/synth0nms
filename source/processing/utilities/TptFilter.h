#pragma once

class TptFilter
{
public:
    enum class Mode
    {
        LowPass,
        HighPass,
        BandPass,
        Notch
    };

    void setSampleRate(double sr);
    void setMode(Mode newMode);
    // Call this at Control Rate (i.e. once per block) or Audio Rate
    void setParameters(float cutoffHz, float resonance);
    void reset();
    float process(float input);

private:
    double sampleRate = 44100;
    double g = 0; // Frequency coefficient
    float R = 1.0f; // Damping coefficient
    double s1 = 0; // State 1 (capacitor A)
    double s2 = 0; // State 2 (capacitor B)
    Mode mode = Mode::LowPass;
};
