#include "SynthVoice.h"

bool SynthVoice::canPlaySound (juce::SynthesiserSound* sound)
{
    return sound != nullptr;
}

void SynthVoice::startNote (const int midiNoteNumber, const float velocity, juce::SynthesiserSound* sound, const int currentPitchWheelPosition)
{
    const double frequencyHz = juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber);
    oscillator.setFrequency(frequencyHz);
    filterEnvelope.noteOn();
    gainStage.setVelocity(velocity);
}

void SynthVoice::stopNote (const float velocity, const bool allowTailOff)
{
    if (allowTailOff)
    {
        // Enter release phase. The voice stays active until ADSR finishes.
        filterEnvelope.noteOff();
    }
    else
    {
        // Hard cut (panic button or voice stealing)
        clearCurrentNote();
        tptFilter.reset();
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
        float oscillatorOutput = oscillator.getNextSample();
        float gainStagedOscOutput = gainStage.process(oscillatorOutput);

        // 1. Get Envelope Control Signal (0.0 to 1.0)
        float envelopeValue = filterEnvelope.getNextSample();

        // 2. Calculate Modulation in semitones
        // filterEnvAmount is a user parameter, e.g. 24.0 (1 octave)
        float modSemitones = envelopeValue / filterEnvAmount;

        // 3. Convert semitones to Frequency Multiplier
        // multiplier = 2 ^ (semitones / 12)
        // std::pow is expensive, so use fast approximations or JUCE utils if available
        float freqMultiplier = std::pow(2.0f, modSemitones / 12.0f);

        // 4. Calculate final cutoff
        float finalCutoff = baseCutoffFrequency * freqMultiplier;

        // 5. Update filter
        // If performing audio-rate modulation, do this every sample
        // If control rate, do this every 32 samples or once per block
        tptFilter.setParameters(finalCutoff, currentResonance);

        // 6. Process audio
        float filteredSample = tptFilter.process(gainStagedOscOutput);

        // Accumulate to output
        // CRITICAL: Use += (add) not = (assign)
        // Multiple voices write to the same buffer - assigning overwrites others
        leftOut[sample] += filteredSample;
        rightOut[sample] += filteredSample;

        // Check for end of lifecycle
        if (!filterEnvelope.isActive())
        {
            clearCurrentNote();
            // Optimisation: If note died mid-block , stop processing immediately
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

