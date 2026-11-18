#include "AudioEngine.h"

AudioEngine::AudioEngine()
{
    // Initialise Device Manager.
    // We request 2 input and 2 output channels.
    // The last 'true' argument enables saving to an XML file automatically.
    deviceManager.initialiseWithDefaultDevices(2, 2);

    // Register for change messages (e.g. device unplugged)
    deviceManager.addChangeListener(this);

    // Connect the player to the manager.
    // The manager will now send audio callbacks to the player.
    deviceManager.addAudioCallback(&audioSourcePlayer);

    // Connect our signal source to the player.
    //This effectively starts the audio stream.
    audioSourcePlayer.setSource(&mainMixerSource);

    // Example: Add a simple tone generator to the mixer
    toneGenerator.setFrequency(440);
    toneGenerator.setAmplitude(0.5f);
    mainMixerSource.addInputSource(&toneGenerator, false);
}

AudioEngine::~AudioEngine()
{
    deviceManager.removeAudioCallback(&audioSourcePlayer);

    // Disconnect source to prevent dangling pointer
    audioSourcePlayer.setSource(nullptr);

    // Remove listener
    deviceManager.removeChangeListener(this);
}

void AudioEngine::changeListenerCallback(juce::ChangeBroadcaster* changeBroadcaster)
{
    auto* device = deviceManager.getCurrentAudioDevice();

    if(device)
    {
        juce::String name = device->getName();
        double sampleRate = device->getCurrentSampleRate();
        int bufferSize = device->getCurrentBufferSizeSamples();

        // Log or update GUI with new settings
        DBG("Device changed: " << name << " SR: " << sampleRate << " Buffer size: " << bufferSize);
    }
    else
    {
        DBG("No Audio Device selected!");
    }
}
