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

    void updateLfoParameters(const int lfoWaveformIndex, const float lfoFrequencyHz)
    {
        m_lfo.setFrequency(lfoFrequencyHz);
        m_lfo.setWaveForm(static_cast<PolyBlepOscillator::WaveForm>(lfoWaveformIndex));
    }

    void updateOscillatorParameters(const bool hasKeyboard, const int waveformAIndex, const int waveformBIndex, const float waveformBlend, const double frequencyHz, const float detuneCents, const float lfoFreqModDepth, const float lfoAmpModDepth)
    {
        m_hasKeyboard = hasKeyboard;
        m_oscillatorA.setWaveForm(static_cast<PolyBlepOscillator::WaveForm>(waveformAIndex));
        m_oscillatorB.setWaveForm(static_cast<PolyBlepOscillator::WaveForm>(waveformBIndex));
        m_waveformBlend = waveformBlend;
        if (std::abs(detuneCents - m_detuneCents) > 1e-6f)
        {
            m_detuneCents = detuneCents;
            m_detuneMultiplier = (std::abs(m_detuneCents) > 1e-6f) ? std::exp2(static_cast<double>(m_detuneCents) / 1200.0) : 1.0;
        }
        m_lfoFreqModDepth = lfoFreqModDepth;
        m_lfoAmpModDepth = lfoAmpModDepth;
        if (!hasKeyboard)
        {
            m_oscillatorA.setFrequency(frequencyHz);
            m_oscillatorB.setFrequency(frequencyHz);
            m_gainStage.setVelocity(1);
        }
    }

    void updateFilterParameters(const int filterTypeIndex, const float cutoffHz, const float resonance)
    {
        m_filter.setMode(static_cast<TptFilter::Mode>(filterTypeIndex));
        m_filter.setParameters(cutoffHz, resonance);
    }

    void updateAdsrParameters(const float attackSec, const float decaySec, const float sustainLevel, const float releaseSec)
    {
        m_amplitudeEnvelope.setParameters(attackSec, decaySec, sustainLevel, releaseSec);
    }

    void updateGainParameters(const float gain)
    {
        m_gainStage.setMasterGain(gain);
    }

    [[nodiscard]] bool isActive() const { return m_amplitudeEnvelope.isActive(); }
    bool isEnabled = true;
    bool isFiltered = false;

private:
    static constexpr double kMaxPitchModSemitones = 2.0; // +/- 2 semitones at full depth

    double m_sampleRate = 44100;
    bool m_hasKeyboard = true;
    float m_waveformBlend = 0;
    float m_detuneCents = 0;
    double m_detuneMultiplier = 1.0;
    float m_lfoFreqModDepth = 0;
    float m_lfoAmpModDepth = 0;

    // 1 Channel = OSC + LFO MOD + FILTER + ADSR AMP + GAIN
    PolyBlepOscillator m_lfo;
    PolyBlepOscillator m_oscillatorA;
    PolyBlepOscillator m_oscillatorB;
    TptFilter m_filter;
    ModEnvelope m_amplitudeEnvelope;
    GainStage m_gainStage;
};
