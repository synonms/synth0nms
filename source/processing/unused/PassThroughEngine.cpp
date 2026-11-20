#include "PassThroughEngine.h"

void PassThroughEngine::audioDeviceIOCallbackWithContext(const float * const *inputChannelData, int numInputChannels,
                                                         float * const *outputChannelData, int numOutputChannels, int numSamples,
                                                         const juce::AudioIODeviceCallbackContext &context)
{
    // Safety clear: Silence output first to prevent noise if logic fails.
    for (int i = 0; i < numInputChannels; i++)
    {
        juce::FloatVectorOperations::clear(outputChannelData[i], numSamples);
    }

    // Routing logic
    int activeChannels = std::min(numInputChannels, numOutputChannels);

    for (int ch = 0; ch < activeChannels; ++ch)
    {
        if (inputChannelData[ch] != nullptr && outputChannelData[ch] != nullptr)
        {
            // Copy input to output (Monitoring)
            juce::FloatVectorOperations::copy(outputChannelData[ch], inputChannelData[ch], numSamples);

            // Apply a simple gain for safety (prevention of feedback loops).
            juce::FloatVectorOperations::multiply(outputChannelData[ch], 0.9f, numSamples);
        }
    }
}

void PassThroughEngine::audioDeviceAboutToStart(juce::AudioIODevice *device)
{
    // Allocation phase
    currentSampleRate = device->getCurrentSampleRate();
}

void PassThroughEngine::audioDeviceStopped()
{
    // Cleanup phase
}
