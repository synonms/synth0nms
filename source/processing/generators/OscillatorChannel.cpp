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
    const float filteredOscSample = isFiltered ? m_filter.modifySample(modulatedOscSample) : modulatedOscSample;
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

        m_gainStage.setVelocity(velocity);
    }
    else
    {
        // Hard cut (panic button or voice stealing)
        m_filter.reset();
        m_gainStage.setVelocity(0);
    }
}
