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
        const std::array<float, 3> channelSamples {
            channel1.getNextSample(),
            channel2.getNextSample(),
            channel3.getNextSample()
        };

        float leftSample = 0.0f;
        float rightSample = 0.0f;

        for (size_t channelIndex = 0; channelIndex < channelSamples.size(); ++channelIndex)
        {
            auto& pan = m_channelPans[channelIndex];
            if (pan.isSmoothing())
                m_channelPanGains[channelIndex] = calculatePanGains(pan.getNextValue());

            leftSample += channelSamples[channelIndex] * m_channelPanGains[channelIndex].left;
            rightSample += channelSamples[channelIndex] * m_channelPanGains[channelIndex].right;
        }

        // Bounds check output (sanity clamp)
        // Prevents a filter explosion from blowing speakers
        if (std::abs(leftSample) > 10.0f || std::abs(rightSample) > 10.0f)
        {
            leftSample = 0.0f;
            rightSample = 0.0f;
        }

        // Accumulate to output
        // CRITICAL: Use += (add) not = (assign)
        // Multiple voices write to the same buffer - assigning overwrites others
        leftOut[sample] += leftSample * 0.1f;
        rightOut[sample] += rightSample * 0.1f;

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

    for (size_t channelIndex = 0; channelIndex < m_channelPans.size(); ++channelIndex)
    {
        m_channelPans[channelIndex].reset(processSpec.sampleRate, 0.05);
        m_channelPanGains[channelIndex] = calculatePanGains(m_channelPans[channelIndex].getTargetValue());
        m_channelPansInitialised[channelIndex] = false;
    }
}

void SynthVoice::updatePanParameters(const size_t channelIndex, const float pan)
{
    jassert(channelIndex < m_channelPans.size());

    const float clampedPan = juce::jlimit(-1.0f, 1.0f, pan);
    auto& smoothedPan = m_channelPans[channelIndex];

    if (!m_channelPansInitialised[channelIndex])
    {
        // Snap on first update to avoid an audible sweep from centre
        smoothedPan.setCurrentAndTargetValue(clampedPan);
        m_channelPanGains[channelIndex] = calculatePanGains(clampedPan);
        m_channelPansInitialised[channelIndex] = true;
    }
    else
    {
        smoothedPan.setTargetValue(clampedPan);
    }
}

SynthVoice::PanGains SynthVoice::calculatePanGains(const float pan)
{
    // Constant-power pan law, normalised so centre is unity gain (preserves un-panned level)
    const float angle = (pan + 1.0f) * juce::MathConstants<float>::pi * 0.25f;
    const float scale = juce::MathConstants<float>::sqrt2;
    return { std::cos(angle) * scale, std::sin(angle) * scale };
}
