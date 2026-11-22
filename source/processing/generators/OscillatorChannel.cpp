#include "OscillatorChannel.h"

void OscillatorChannel::initialise(const juce::dsp::ProcessSpec& processSpec)
{
    m_sampleRate = processSpec.sampleRate;

    m_lfo.initialise(processSpec);
    m_oscillatorA.initialise(processSpec);
    m_oscillatorB.initialise(processSpec);
    m_modulationEnvelope.initialise(processSpec);
    m_filter.initialise(processSpec);
    m_amplitudeEnvelope.initialise(processSpec);
    m_gainStage.initialise(processSpec);
}

float OscillatorChannel::getNextSample()
{
    if (!isEnabled) return 0;

    // Oscillator (Generates the raw polyphonic sound)
    // oscSample is -1..1
    float oscillatorSample = m_oscillatorA.getNextSample();
    if (m_waveformBlend > 0)
    {
        const float oscillatorBSample = m_oscillatorB.getNextSample();
        oscillatorSample = (oscillatorSample * (1.0f - m_waveformBlend)) + (oscillatorBSample * m_waveformBlend);
    }

    float modulatedOscSample = oscillatorSample;

    // Modulation
    // LFO sample is [-1..1]
    if (m_lfoModDepth > 0)
    {
        const float lfoSample = m_lfo.getNextSample();
        modulatedOscSample = (modulatedOscSample * (1.0f - m_lfoModDepth)) + (lfoSample * m_lfoModDepth);
    }

    // ADSR sample is [0..1]
    if (m_adsrModDepth > 0)
    {
        const float adsrSample = m_modulationEnvelope.getNextSample();
        float adsrGain  = 1.0f - m_adsrModDepth  + m_adsrModDepth  * adsrSample;
        modulatedOscSample = modulatedOscSample * adsrGain;
    }

    // Filter (Shapes the tone per note)
    const float filteredOscSample = isFiltered ? m_filter.modifySample(modulatedOscSample) : modulatedOscSample;
    // Amplitude Envelope (ADSR) (Shapes the volume per note)
    const float ampSample = isAmpModulated ? m_amplitudeEnvelope.getNextSample() : 1.0f;
    const float ampedOscSample = filteredOscSample * ampSample;
    const float gainStagedOscSample = m_gainStage.modifySample(ampedOscSample);

    return gainStagedOscSample;
}

void OscillatorChannel::startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound* /*sound*/, int /*currentPitchWheelPosition*/)
{
    const double frequencyHz = juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber);
    // TODO: Apply detune
    m_oscillatorA.setFrequency(frequencyHz);
    m_oscillatorB.setFrequency(frequencyHz);

    m_modulationEnvelope.noteOn();

    m_amplitudeEnvelope.noteOn();

    m_gainStage.setVelocity(velocity);
}

void OscillatorChannel::stopNote(const float velocity, const bool allowTailOff)
{
    if (allowTailOff)
    {
        // Enter release phase. The voice stays active until ADSR finishes.
        m_modulationEnvelope.noteOff();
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
