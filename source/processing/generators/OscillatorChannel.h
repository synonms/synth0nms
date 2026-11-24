#pragma once

#include <cmath>

#include "ISampleGenerator.h"

#include "ModEnvelope.h"
#include "PolyBlepOscillator.h"
#include "../modifiers/GainStage.h"
#include "../modifiers/TptFilter.h"

class OscillatorChannel : public ISampleGenerator
{
public:
    virtual ~OscillatorChannel() = default;

    // ISampleGenerator
    void initialise(const juce::dsp::ProcessSpec& processSpec) override;
    float getNextSample() override;

    void startNote (int midiNoteNumber, float velocity, juce::SynthesiserSound* sound, int currentPitchWheelPosition);
    void stopNote (float velocity, bool allowTailOff);

    void updateLfoParameters(int lfoWaveformIndex, float lfoFrequencyHz);
    void updateOscillatorParameters(bool hasKeyboard, int waveformAIndex, int waveformBIndex, float waveformBlend, double frequencyHz, float detuneCents, float lfoFreqModDepth, float lfoAmpModDepth);
    void updateFilterParameters(int filterTypeIndex, float cutoffHz, float resonance, float lfoCutoffModDepth, float lfoResonanceModDepth);
    void updateAdsrParameters(float attackSec, float decaySec, float sustainLevel, float releaseSec);
    void updateGainParameters(float gain);

    [[nodiscard]] bool isActive() const { return m_amplitudeEnvelope.isActive(); }
    bool isEnabled = true;

private:
    static constexpr double kMaxPitchModSemitones = 2.0; // +/- 2 semitones at full depth

    double m_sampleRate = 44100;
    bool m_hasKeyboard = true;
    double m_fixedFrequency = 440.0;
    juce::LinearSmoothedValue<float> m_waveformBlend { 0.0f };
    juce::LinearSmoothedValue<float> m_detuneCents { 0.0f };
    double m_detuneMultiplier = 1.0;
    juce::LinearSmoothedValue<float> m_lfoFreqModDepth { 0.0f };
    juce::LinearSmoothedValue<float> m_lfoAmpModDepth { 0.0f };
    juce::LinearSmoothedValue<float> m_lfoCutoffModDepth { 0.0f };
    juce::LinearSmoothedValue<float> m_lfoResonanceModDepth { 0.0f };
    juce::LinearSmoothedValue<float> m_filterCutoff { 0.0f };
    juce::LinearSmoothedValue<float> m_filterResonance { 0.0f };
    bool m_oscillatorParametersInitialised = false;
    bool m_filterParametersInitialised = false;

    // 1 Channel = OSC + LFO MOD + FILTER + ADSR AMP + GAIN
    PolyBlepOscillator m_lfo;
    PolyBlepOscillator m_oscillatorA;
    PolyBlepOscillator m_oscillatorB;
    TptFilter m_filter;
    ModEnvelope m_amplitudeEnvelope;
    GainStage m_gainStage;
};
