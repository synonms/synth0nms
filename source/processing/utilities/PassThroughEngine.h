#pragma once

#include <juce_audio_devices/juce_audio_devices.h>

class PassThroughEngine : public juce::AudioIODeviceCallback
{
public:
    void audioDeviceIOCallbackWithContext(const float * const *inputChannelData, int numInputChannels, float * const *outputChannelData, int numOutputChannels, int numSamples, const juce::AudioIODeviceCallbackContext &context) override;
    void audioDeviceAboutToStart(juce::AudioIODevice *device) override;
    void audioDeviceStopped() override;

private:
    double currentSampleRate = 0;
};
