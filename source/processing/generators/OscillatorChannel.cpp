#include "OscillatorChannel.h"

#include <algorithm>
#include <cmath>

namespace
{
void setSmootherTarget(juce::LinearSmoothedValue<float>& smoother, const float value, const bool initialised)
{
    if (initialised)
        smoother.setTargetValue(value);
    else
        smoother.setCurrentAndTargetValue(value);
}
}

void OscillatorChannel::initialise(const juce::dsp::ProcessSpec& processSpec)
{
    m_sampleRate = processSpec.sampleRate;

    for (auto* smoother : { &m_waveformBlend, &m_detuneCents, &m_lfoFreqModDepth, &m_lfoAmpModDepth,
                            &m_lfoCutoffModDepth, &m_lfoResonanceModDepth, &m_filterCutoff, &m_filterResonance })
        smoother->reset(processSpec.sampleRate, 0.01);
    m_oscillatorParametersInitialised = false;
    m_filterParametersInitialised = false;

    m_lfo.initialise(processSpec);
    m_oscillatorA.initialise(processSpec);
    m_oscillatorB.initialise(processSpec);
    m_filter.initialise(processSpec);
    m_amplitudeEnvelope.initialise(processSpec);
    m_gainStage.initialise(processSpec);
}

float OscillatorChannel::getNextSample()
{
    if (!isEnabled) return 0;

    // LFO modulation source: bipolar [-1..1]
    const float lfoSample = m_lfo.getNextSample();
    const float waveformBlend = m_waveformBlend.getNextValue();
    const float lfoFreqModDepth = m_lfoFreqModDepth.getNextValue();
    const float lfoAmpModDepth = m_lfoAmpModDepth.getNextValue();
    const float lfoCutoffModDepth = m_lfoCutoffModDepth.getNextValue();
    const float lfoResonanceModDepth = m_lfoResonanceModDepth.getNextValue();
    if (m_detuneCents.isSmoothing())
        m_detuneMultiplier = std::exp2(static_cast<double>(m_detuneCents.getNextValue()) / 1200.0);
    if (m_filterCutoff.isSmoothing() || m_filterResonance.isSmoothing())
        m_filter.setParameters(m_filterCutoff.getNextValue(), m_filterResonance.getNextValue());

    // Frequency modulation (Detune + bipolar LFO Vibrato, +/- kMaxPitchModSemitones at full depth)
    double freqMultiplier = m_detuneMultiplier;
    if (lfoFreqModDepth > 0.0f)
    {
        const double depth = static_cast<double>(std::clamp(lfoFreqModDepth, 0.0f, 1.0f));
        const double semitoneOffset = static_cast<double>(lfoSample) * depth * kMaxPitchModSemitones;
        freqMultiplier *= std::exp2(semitoneOffset / 12.0);
    }

    // Oscillator (Generates the raw polyphonic sound)
    // oscSample is [-1..1]
    float oscillatorSample = m_oscillatorA.getNextSample(freqMultiplier);
    if (waveformBlend > 0.0f)
    {
        const float oscillatorBSample = m_oscillatorB.getNextSample(freqMultiplier);
        oscillatorSample = (oscillatorSample * (1.0f - waveformBlend)) + (oscillatorBSample * waveformBlend);
    }

    // Amplitude modulation (Tremolo - unipolar, scales between [1 - depth .. 1])
    float modulatedOscSample = oscillatorSample;
    if (lfoAmpModDepth > 0.0f)
    {
        const float depth = std::clamp(lfoAmpModDepth, 0.0f, 1.0f);
        const float lfoUnipolar = std::clamp((lfoSample + 1.0f) * 0.5f, 0.0f, 1.0f);
        const float ampMod = (1.0f - depth) + (depth * lfoUnipolar);
        modulatedOscSample *= ampMod;
    }

    // Filter (Shapes the tone per note)
    const float filteredOscSample = m_filter.modifySample(modulatedOscSample, lfoSample, lfoCutoffModDepth, lfoResonanceModDepth);
    // Amplitude Envelope (ADSR) (Shapes the volume per note)
    const float ampSample = m_amplitudeEnvelope.getNextSample();
    const float ampedOscSample = filteredOscSample * ampSample;
    const float gainStagedOscSample = m_gainStage.modifySample(ampedOscSample);

    return gainStagedOscSample;
}

void OscillatorChannel::startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound* /*sound*/, int /*currentPitchWheelPosition*/)
{
    if (!m_amplitudeEnvelope.isActive())
    {
        for (auto* smoother : { &m_waveformBlend, &m_detuneCents, &m_lfoFreqModDepth, &m_lfoAmpModDepth,
                                &m_lfoCutoffModDepth, &m_lfoResonanceModDepth, &m_filterCutoff, &m_filterResonance })
            smoother->setCurrentAndTargetValue(smoother->getTargetValue());
        m_detuneMultiplier = std::exp2(static_cast<double>(m_detuneCents.getCurrentValue()) / 1200.0);
        m_filter.setParameters(m_filterCutoff.getCurrentValue(), m_filterResonance.getCurrentValue());
        m_gainStage.snapGainToTarget();
    }

    const double frequencyHz = m_hasKeyboard ? juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber) : m_fixedFrequency;
    m_oscillatorA.setFrequency(frequencyHz);
    m_oscillatorB.setFrequency(frequencyHz);

    m_amplitudeEnvelope.noteOn();

    m_gainStage.setVelocity(velocity);
}

void OscillatorChannel::stopNote(const float velocity, const bool allowTailOff)
{
    if (allowTailOff)
    {
        // Enter release phase. The voice stays active until ADSR finishes.
        m_amplitudeEnvelope.noteOff();
    }
    else
    {
        // Hard cut (panic button or voice stealing)
        m_filter.reset();
        m_gainStage.setVelocity(0);
    }
}

void OscillatorChannel::updateLfoParameters(const int lfoWaveformIndex, const float lfoFrequencyHz)
{
    m_lfo.setFrequency(lfoFrequencyHz);
    m_lfo.setWaveForm(static_cast<PolyBlepOscillator::WaveForm>(lfoWaveformIndex));
}

void OscillatorChannel::updateOscillatorParameters(const bool hasKeyboard, const int waveformAIndex, const int waveformBIndex, const float waveformBlend, const double frequencyHz,
                                                   const float detuneCents, const float lfoFreqModDepth, const float lfoAmpModDepth)
{
    m_oscillatorA.setWaveForm(static_cast<PolyBlepOscillator::WaveForm>(waveformAIndex));
    m_oscillatorB.setWaveForm(static_cast<PolyBlepOscillator::WaveForm>(waveformBIndex));
    setSmootherTarget(m_waveformBlend, waveformBlend, m_oscillatorParametersInitialised);
    setSmootherTarget(m_detuneCents, detuneCents, m_oscillatorParametersInitialised);
    setSmootherTarget(m_lfoFreqModDepth, lfoFreqModDepth, m_oscillatorParametersInitialised);
    setSmootherTarget(m_lfoAmpModDepth, lfoAmpModDepth, m_oscillatorParametersInitialised);
    if (!m_oscillatorParametersInitialised)
        m_detuneMultiplier = std::exp2(static_cast<double>(detuneCents) / 1200.0);
    m_oscillatorParametersInitialised = true;
    m_fixedFrequency = frequencyHz;
    if (!hasKeyboard)
    {
        m_oscillatorA.setFrequency(frequencyHz);
        m_oscillatorB.setFrequency(frequencyHz);
        if (m_hasKeyboard)
        {
            m_amplitudeEnvelope.noteOn();
        }
    }
    m_hasKeyboard = hasKeyboard;
}

void OscillatorChannel::updateFilterParameters(const int filterTypeIndex, const float cutoffHz, const float resonance, const float lfoCutoffModDepth, const float lfoResonanceModDepth)
{
    m_filter.setMode(static_cast<TptFilter::Mode>(filterTypeIndex));
    setSmootherTarget(m_filterCutoff, cutoffHz, m_filterParametersInitialised);
    setSmootherTarget(m_filterResonance, resonance, m_filterParametersInitialised);
    setSmootherTarget(m_lfoCutoffModDepth, lfoCutoffModDepth, m_filterParametersInitialised);
    setSmootherTarget(m_lfoResonanceModDepth, lfoResonanceModDepth, m_filterParametersInitialised);
    if (!m_filterParametersInitialised)
        m_filter.setParameters(cutoffHz, resonance);
    m_filterParametersInitialised = true;
}

void OscillatorChannel::updateAdsrParameters(const float attackSec, const float decaySec, const float sustainLevel, const float releaseSec)
{
    m_amplitudeEnvelope.setParameters(attackSec, decaySec, sustainLevel, releaseSec);
}

void OscillatorChannel::updateGainParameters(const float gain)
{
    m_gainStage.setGainLinear(2.0f * gain);
}
