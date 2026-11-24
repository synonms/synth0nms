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
    float m_waveformBlend = 0;
    float m_detuneCents = 0;
    double m_detuneMultiplier = 1.0;
    float m_lfoFreqModDepth = 0;
    float m_lfoAmpModDepth = 0;
    float m_lfoCutoffModDepth = 0;
    float m_lfoResonanceModDepth = 0;

    // 1 Channel = OSC + LFO MOD + FILTER + ADSR AMP + GAIN
    PolyBlepOscillator m_lfo;
    PolyBlepOscillator m_oscillatorA;
    PolyBlepOscillator m_oscillatorB;
    TptFilter m_filter;
    ModEnvelope m_amplitudeEnvelope;
    GainStage m_gainStage;
};
