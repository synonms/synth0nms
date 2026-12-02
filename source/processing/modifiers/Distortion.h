#pragma once

#include "IBlockModifier.h"

class Distortion : public IBlockModifier
{
public:
    virtual ~Distortion() = default;

    void initialise(const juce::dsp::ProcessSpec& processSpec) override;
    void modifyBlock(juce::AudioBuffer<float>& buffer, int numSamples) override;

    void updateParameters(bool isEnabled, float drive, float inertia, float dryWet);
    void reset();

private:
    static float sanitizeSample(float sample);

    double m_sampleRate = 44100.0;
    bool m_isEnabled = false;
    bool m_parametersInitialised = false;

    juce::LinearSmoothedValue<float> m_enabledMix { 0.0f };
    juce::LinearSmoothedValue<float> m_drive { 3.0f };
    juce::LinearSmoothedValue<float> m_inertia { 0.5f };
    juce::LinearSmoothedValue<float> m_dryWet { 0.5f };

    float m_envelopeL = 0.0f;
    float m_envelopeR = 0.0f;
};
