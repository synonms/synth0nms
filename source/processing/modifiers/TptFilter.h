#pragma once

#include "ISampleModifier.h"

class TptFilter : public ISampleModifier
{
public:
    enum class Mode
    {
        None,
        LowPass,
        HighPass,
        BandPass,
        Notch
    };

    virtual ~TptFilter() = default;

    // ISampleModifier
    void initialise(const juce::dsp::ProcessSpec& processSpec) override;
    float modifySample(float inputSample) override;
    // Bipolar LFO: cutoff +/- 4 octaves and resonance +/- 1 at full depth.
    float modifySample(float inputSample, float lfoSample, float cutoffModDepth, float resonanceModDepth);

    void setSampleRate(double sampleRate);
    void setMode(Mode mode);
    // Call this at Control Rate (i.e. once per block) or Audio Rate
    void setParameters(float cutoffHz, float resonance);
    void reset();

private:
    [[nodiscard]] double frequencyCoefficient(float cutoffHz) const;

    // External parameters
    double m_sampleRate = 44100;
    float m_cutoffHz = 0;
    float m_resonance = 0;
    Mode m_mode = Mode::None;

    // Internal parameters
    double m_frequencyCoefficient = 0; // Frequency coefficient
    float m_dampingCoefficient = 1.0f; // Damping coefficient
    double m_state1 = 0; // State 1 (capacitor A)
    double m_state2 = 0; // State 2 (capacitor B)
};
