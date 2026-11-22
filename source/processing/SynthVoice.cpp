#include "SynthVoice.h"

bool SynthVoice::canPlaySound (juce::SynthesiserSound* sound)
{
    return sound != nullptr;
}

void SynthVoice::startNote (const int midiNoteNumber, const float velocity, juce::SynthesiserSound* sound, const int currentPitchWheelPosition)
{
    channel1.startNote(midiNoteNumber, velocity, sound, currentPitchWheelPosition);
    channel2.startNote(midiNoteNumber, velocity, sound, currentPitchWheelPosition);
    channel3.startNote(midiNoteNumber, velocity, sound, currentPitchWheelPosition);
}

void SynthVoice::stopNote (const float velocity, const bool allowTailOff)
{
    channel1.stopNote(velocity, allowTailOff);
    channel2.stopNote(velocity, allowTailOff);
    channel3.stopNote(velocity, allowTailOff);

    if (!allowTailOff)
    {
        // Hard cut (panic button or voice stealing)
        clearCurrentNote();
    }
}

void SynthVoice::renderNextBlock (juce::AudioBuffer<float>& outputBuffer, const int startSample, const int numSamples)
{
    if (!isVoiceActive()) return;
    if (!channel1.isEnabled && !channel2.isEnabled && !channel3.isEnabled) return;

    // Get direct pointers to the output channels for speed
    // Assuming stereo output
    auto* leftOut = outputBuffer.getWritePointer(0, startSample);
    auto* rightOut = outputBuffer.getWritePointer(1, startSample);

    // Iterate through every sample in the block
    for (int sample = 0; sample < numSamples; ++sample)
    {
        const float channel1Sample = channel1.getNextSample();
        const float channel2Sample = channel2.getNextSample();
        const float channel3Sample = channel3.getNextSample();

        float outSample = channel1Sample + channel2Sample + channel3Sample;

        // Bounds check output (sanity clamp)
        // Prevents a filter explosion from blowing speakers
        if (std::abs(outSample) > 10.0f)
        {
            outSample = 0.0f;
        }

        // Accumulate to output
        // CRITICAL: Use += (add) not = (assign)
        // Multiple voices write to the same buffer - assigning overwrites others
        leftOut[sample] += outSample * 0.1f;
        rightOut[sample] += outSample * 0.1f;

        // Check for end of lifecycle
        if (!channel1.isActive() && !channel2.isActive() && !channel3.isActive())
        {
            clearCurrentNote();
            // Optimisation: If note died mid-block, stop processing immediately
            break;
        }
    }
}

void SynthVoice::pitchWheelMoved (int /*newPitchWheelValue*/)
{
}

void SynthVoice::controllerMoved (int /*controllerNumber*/, int /*newControllerValue*/)
{
}

void SynthVoice::initialise(const juce::dsp::ProcessSpec &processSpec)
{
    channel1.initialise(processSpec);
    channel2.initialise(processSpec);
    channel3.initialise(processSpec);
}
