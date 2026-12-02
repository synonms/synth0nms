#include "processing/Synth0nmsAudioProcessor.h"
#include "processing/modifiers/Distortion.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace
{
void require(const bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

float processDifference(const float inertia)
{
    Distortion distortion;
    distortion.initialise({ 48000.0, 512, 1 });
    distortion.updateParameters(true, 16.0f, inertia, 1.0f);

    juce::AudioBuffer<float> buffer(1, 2048);
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        buffer.setSample(0, sample, 0.1f);

    distortion.modifyBlock(buffer, buffer.getNumSamples());

    float difference = 0.0f;
    for (int sample = 0; sample < 2048; ++sample)
        difference += std::abs(buffer.getSample(0, sample));

    return difference;
}

void checkBypassAndMix()
{
    Distortion distortion;
    distortion.initialise({ 48000.0, 512, 2 });
    distortion.updateParameters(false, 20.0f, 1.0f, 1.0f);

    juce::AudioBuffer<float> input(2, 512);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 512; ++sample)
            input.setSample(channel, sample, std::sin(sample * 0.07f + channel) * 0.5f);

    juce::AudioBuffer<float> processed;
    processed.makeCopyOf(input);
    distortion.modifyBlock(processed, 512);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 512; ++sample)
            require(processed.getSample(channel, sample) == input.getSample(channel, sample),
                    "Disabled distortion must be an exact pass-through");

    distortion.initialise({ 48000.0, 512, 2 });
    distortion.updateParameters(true, 20.0f, 1.0f, 0.0f);
    processed.makeCopyOf(input);
    distortion.modifyBlock(processed, 512);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 512; ++sample)
            require(std::abs(processed.getSample(channel, sample) - input.getSample(channel, sample)) < 1e-6f,
                    "Distortion Mix at zero must output only the dry signal");
}

void checkControlsAndSafety()
{
    require(std::abs(processDifference(0.0f) - processDifference(1.0f)) > 1.0f,
            "Inertia must create audible drive sag on sustained material");

    Distortion distortion;
    distortion.initialise({ 48000.0, 128, 2 });
    distortion.updateParameters(true, 20.0f, 1.0f, 1.0f);

    juce::AudioBuffer<float> buffer(2, 128);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 128; ++sample)
            buffer.setSample(channel, sample, sample == 0
                ? (channel == 0 ? std::numeric_limits<float>::infinity()
                                : std::numeric_limits<float>::quiet_NaN())
                : static_cast<float>(sample) / 32.0f - 2.0f);

    distortion.modifyBlock(buffer, 128);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 128; ++sample)
        {
            const float value = buffer.getSample(channel, sample);
            require(std::isfinite(value) && std::abs(value) <= 2.01f,
                    "Distortion must remain finite and bounded at maximum settings");
        }
}

void checkProcessorIntegration()
{
    Synth0nmsAudioProcessor processor;
    auto& state = processor.getState();
    require(!state.distortionEnabled->get(), "Distortion must default to disabled");

    *state.distortionEnabled = true;
    *state.distortionDrive = 12.5f;
    *state.distortionInertia = 0.72f;
    *state.distortionDryWet = 0.64f;

    juce::MemoryBlock savedState;
    processor.getStateInformation(savedState);

    Synth0nmsAudioProcessor restoredProcessor;
    restoredProcessor.setStateInformation(
        savedState.getData(), static_cast<int>(savedState.getSize()));
    auto& restored = restoredProcessor.getState();
    require(restored.distortionEnabled->get(), "Restored state must preserve distortionEnabled");
    require(std::abs(restored.distortionDrive->get() - 12.5f) < 0.01f,
            "Restored state must preserve distortionDrive");
    require(std::abs(restored.distortionInertia->get() - 0.72f) < 0.01f,
            "Restored state must preserve distortionInertia");
    require(std::abs(restored.distortionDryWet->get() - 0.64f) < 0.01f,
            "Restored state must preserve distortionDryWet");
}
}

int main()
{
    checkBypassAndMix();
    checkControlsAndSafety();
    checkProcessorIntegration();
    return EXIT_SUCCESS;
}
