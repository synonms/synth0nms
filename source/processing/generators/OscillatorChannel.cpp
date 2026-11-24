#include "OscillatorChannel.h"

#include <algorithm>
#include <cmath>

void OscillatorChannel::initialise(const juce::dsp::ProcessSpec& processSpec)
{
    m_sampleRate = processSpec.sampleRate;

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

    // Frequency modulation (Detune + bipolar LFO Vibrato, +/- kMaxPitchModSemitones at full depth)
    double freqMultiplier = m_detuneMultiplier;
    if (m_lfoFreqModDepth > 0.0f)
    {
        const double depth = static_cast<double>(std::clamp(m_lfoFreqModDepth, 0.0f, 1.0f));
        const double semitoneOffset = static_cast<double>(lfoSample) * depth * kMaxPitchModSemitones;
        freqMultiplier *= std::exp2(semitoneOffset / 12.0);
    }

    // Oscillator (Generates the raw polyphonic sound)
    // oscSample is [-1..1]
    float oscillatorSample = m_oscillatorA.getNextSample(freqMultiplier);
    if (m_waveformBlend > 0.0f)
    {
        const float oscillatorBSample = m_oscillatorB.getNextSample(freqMultiplier);
        oscillatorSample = (oscillatorSample * (1.0f - m_waveformBlend)) + (oscillatorBSample * m_waveformBlend);
    }

    // Amplitude modulation (Tremolo - unipolar, scales between [1 - depth .. 1])
    float modulatedOscSample = oscillatorSample;
    if (m_lfoAmpModDepth > 0.0f)
    {
        const float depth = std::clamp(m_lfoAmpModDepth, 0.0f, 1.0f);
        const float lfoUnipolar = std::clamp((lfoSample + 1.0f) * 0.5f, 0.0f, 1.0f);
        const float ampMod = (1.0f - depth) + (depth * lfoUnipolar);
        modulatedOscSample *= ampMod;
    }

    // Filter (Shapes the tone per note)
    const float filteredOscSample = m_filter.modifySample(modulatedOscSample, lfoSample, m_lfoCutoffModDepth, m_lfoResonanceModDepth);
    // Amplitude Envelope (ADSR) (Shapes the volume per note)
    const float ampSample = m_amplitudeEnvelope.getNextSample();
    const float ampedOscSample = filteredOscSample * ampSample;
    const float gainStagedOscSample = m_gainStage.modifySample(ampedOscSample);

    return gainStagedOscSample;
}

void OscillatorChannel::startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound* /*sound*/, int /*currentPitchWheelPosition*/)
{
    const double frequencyHz = juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber);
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
    m_filter.setParameters(cutoffHz, resonance);
    m_lfoCutoffModDepth = lfoCutoffModDepth;
    m_lfoResonanceModDepth = lfoResonanceModDepth;
}

void OscillatorChannel::updateAdsrParameters(const float attackSec, const float decaySec, const float sustainLevel, const float releaseSec)
{
    m_amplitudeEnvelope.setParameters(attackSec, decaySec, sustainLevel, releaseSec);
}

void OscillatorChannel::updateGainParameters(const float gain)
{
    m_gainStage.setMasterGain(gain);
}
