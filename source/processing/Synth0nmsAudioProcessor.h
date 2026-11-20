#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_core/juce_core.h>

#include "Synthesiser.h"

class Synth0nmsAudioProcessor : public juce::AudioProcessor
{
public:
    Synth0nmsAudioProcessor();
    ~Synth0nmsAudioProcessor() override;

    // Primary lifecycle methods
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void releaseResources() override;

    bool hasEditor() const override;
    juce::AudioProcessorEditor* createEditor() override;
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    const juce::String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    juce::AudioProcessorValueTreeState& getValueTreeState()
    {
        return m_apValueTreeState;
    }

    juce::MidiKeyboardState& getKeyboardState()
    {
        return m_keyboardState;
    }

    std::atomic<float> currentRmsLevelLeft {0.0f};
    std::atomic<float> currentRmsLevelRight {0.0f};

protected:
#ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
#endif

private:
    // Never access this in processBlock()!!
    juce::AudioProcessorValueTreeState m_apValueTreeState;
    juce::MidiKeyboardState m_keyboardState;

    Synthesiser m_synthesiser;
    double m_currentSampleRate = 44100;

    // Smoother to prevent zipper noise
    // Generally use 10-20ms for knobs
    // Don't use smoothing for instant changes like waveform selector or bypass toggle
    // TODO: Add smoothing to all knobs
    juce::LinearSmoothedValue<float> m_cutoffSmoother;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Synth0nmsAudioProcessor)
};
