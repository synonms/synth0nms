#include "SynthVoice.h"

bool SynthVoice::canPlaySound (juce::SynthesiserSound* sound)
{
    return sound != nullptr;
}

void SynthVoice::startNote (const int midiNoteNumber, const float velocity, juce::SynthesiserSound* sound, const int currentPitchWheelPosition)
{
    const double frequencyHz = juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber);
    m_oscillator1.setFrequency(frequencyHz);
    m_oscillator2.setFrequency(frequencyHz);
    m_oscillator3.setFrequency(frequencyHz);

    m_gainStage.setVelocity(velocity);

    m_modulationEnvelope1.noteOn();
    m_modulationEnvelope2.noteOn();
    m_modulationEnvelope3.noteOn();
    m_amplitudeEnvelope.noteOn();
}

void SynthVoice::stopNote (const float velocity, const bool allowTailOff)
{
    if (allowTailOff)
    {
        // Enter release phase. The voice stays active until ADSR finishes.
        m_modulationEnvelope1.noteOn();
        m_modulationEnvelope2.noteOn();
        m_modulationEnvelope3.noteOn();
        m_amplitudeEnvelope.noteOn();

//        m_gainStage.setVelocity(velocity);
    }
    else
    {
        // Hard cut (panic button or voice stealing)
        clearCurrentNote();
        m_filter.reset();
    }
}

void SynthVoice::renderNextBlock (juce::AudioBuffer<float>& outputBuffer, const int startSample, const int numSamples)
{
    if (!isVoiceActive()) return;

    // Get direct pointers to the output channels for speed
    // Assuming stereo output
    auto* leftOut = outputBuffer.getWritePointer(0, startSample);
    auto* rightOut = outputBuffer.getWritePointer(1, startSample);

    // Iterate through every sample in the block
    for (int sample = 0; sample < numSamples; ++sample)
    {
        // Oscillator (Generates the raw polyphonic sound)
        float oscillator1Output = m_oscillator1.getNextSample();
        float oscillator2Output = m_oscillator2.getNextSample();
        float oscillator3Output = m_oscillator3.getNextSample();

        // Modulation Envelope (Modulates pitch or filter cutoff per note)
        float modulation1Output = m_modulationEnvelope1.getNextSample();
        float modulation2Output = m_modulationEnvelope2.getNextSample();
        float modulation3Output = m_modulationEnvelope3.getNextSample();

        float modulatedOsc1Sample = oscillator1Output * modulation1Output;
        float modulatedOsc2Sample = oscillator2Output * modulation2Output;
        float modulatedOsc3Sample = oscillator3Output * modulation3Output;

        // Filter (Shapes the tone per note)
        float filteredOsc1Sample = m_filter.modifySample(modulatedOsc1Sample);
        float filteredOsc2Sample = m_filter.modifySample(modulatedOsc2Sample);
        float filteredOsc3Sample = m_filter.modifySample(modulatedOsc3Sample);

        // Amplitude Envelope (ADSR) (Shapes the volume per note)
        float ampOutput = m_amplitudeEnvelope.getNextSample();
        float ampedOsc1Sample = filteredOsc1Sample * ampOutput;
        float ampedOsc2Sample = filteredOsc2Sample * ampOutput;
        float ampedOsc3Sample = filteredOsc3Sample * ampOutput;

        // Voice Gain (Scales individual voice volume to prevent summing distortion)
        float gainStagedOsc1Sample = m_gainStage.modifySample(ampedOsc1Sample);
        float gainStagedOsc2Sample = m_gainStage.modifySample(ampedOsc2Sample);
        float gainStagedOsc3Sample = m_gainStage.modifySample(ampedOsc3Sample);

        float outSample = gainStagedOsc1Sample + gainStagedOsc2Sample + gainStagedOsc3Sample;

        // Bounds check output (sanity clamp)
        // Prevents a filter explosion from blowing speakers
        if (std::abs(outSample) > 10.0f)
        {
            outSample = 0.0f;
        }

        // Accumulate to output
        // CRITICAL: Use += (add) not = (assign)
        // Multiple voices write to the same buffer - assigning overwrites others
        leftOut[sample] += outSample;
        rightOut[sample] += outSample;

        // Check for end of lifecycle
        if (!m_amplitudeEnvelope.isActive())
        {
            clearCurrentNote();
            // Optimisation: If note died mid-block, stop processing immediately
            break;
        }
    }
}

void SynthVoice::pitchWheelMoved (int newPitchWheelValue)
{
}

void SynthVoice::controllerMoved (int controllerNumber, int newControllerValue)
{
}

void SynthVoice::initialise(const juce::dsp::ProcessSpec &processSpec)
{
    m_oscillator1.initialise(processSpec);
    m_oscillator1.setIsEnabled(true);
    m_oscillator2.initialise(processSpec);
    m_oscillator2.setIsEnabled(false);
    m_oscillator3.initialise(processSpec);
    m_oscillator3.setIsEnabled(false);

    m_modulationEnvelope1.initialise(processSpec);
    m_modulationEnvelope1.setIsEnabled(true);
    m_modulationEnvelope2.initialise(processSpec);
    m_modulationEnvelope2.setIsEnabled(true);
    m_modulationEnvelope3.initialise(processSpec);
    m_modulationEnvelope3.setIsEnabled(true);

    m_filter.initialise(processSpec);
    m_filter.setIsEnabled(false);

    m_amplitudeEnvelope.initialise(processSpec);
    m_amplitudeEnvelope.setIsEnabled(true);
}

