#include "processing/Synth0nmsAudioProcessor.h"
#include "processing/modifiers/Delay.h"

#include <algorithm>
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

float energy(const juce::AudioBuffer<float>& buffer, const int start, const int length)
{
    double total = 0.0;
    const int end = std::min(buffer.getNumSamples(), start + length);
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        for (int sample = start; sample < end; ++sample)
            total += std::pow(static_cast<double>(buffer.getSample(channel, sample)), 2.0);
    return static_cast<float>(total);
}

juce::AudioBuffer<float> renderImpulse(const float dryWet, const float delayTimeMs,
                                       const float feedback, const float rate)
{
    constexpr double sampleRate = 48000.0;
    constexpr int totalSamples = 48000 * 2;
    Delay delay;
    delay.initialise({ sampleRate, 512, 2 });
    delay.updateParameters(true, dryWet, delayTimeMs, feedback, rate);

    juce::AudioBuffer<float> result(2, totalSamples);
    result.clear();
    juce::AudioBuffer<float> block(2, 512);

    for (int offset = 0; offset < totalSamples; offset += 512)
    {
        const int numSamples = std::min(512, totalSamples - offset);
        block.clear();
        if (offset == 0)
        {
            block.setSample(0, 0, 1.0f);
            block.setSample(1, 0, 1.0f);
        }
        delay.modifyBlock(block, numSamples);
        for (int channel = 0; channel < 2; ++channel)
            result.copyFrom(channel, offset, block, channel, 0, numSamples);
    }

    return result;
}

void checkBypassAndDryMix()
{
    Delay delay;
    delay.initialise({ 48000.0, 512, 2 });
    delay.updateParameters(false, 1.0f, 250.0f, 0.8f, 1.0f);

    juce::AudioBuffer<float> input(2, 512);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 512; ++sample)
            input.setSample(channel, sample, std::sin(sample * 0.07f + channel) * 0.5f);

    juce::AudioBuffer<float> processed;
    processed.makeCopyOf(input);
    delay.modifyBlock(processed, 512);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 512; ++sample)
            require(processed.getSample(channel, sample) == input.getSample(channel, sample),
                    "Disabled delay must be an exact pass-through");

    delay.initialise({ 48000.0, 512, 2 });
    delay.updateParameters(true, 0.0f, 250.0f, 0.8f, 1.0f);
    processed.makeCopyOf(input);
    delay.modifyBlock(processed, 512);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 512; ++sample)
            require(std::abs(processed.getSample(channel, sample) - input.getSample(channel, sample)) < 1e-6f,
                    "Delay Dry/Wet at zero must output only the dry signal");
}

void checkDelayTimingAndFeedback()
{
    const auto noFeedback = renderImpulse(1.0f, 250.0f, 0.0f, 0.05f);
    require(energy(noFeedback, 0, 11000) < 1e-6f,
            "Full-wet delay must suppress the direct signal");
    require(energy(noFeedback, 11000, 2000) > 0.5f,
            "Full-wet delay must output the impulse near the selected delay time");
    require(energy(noFeedback, 22000, 10000) == 0.0f,
            "Zero feedback must not produce additional repeats");

    const auto feedback = renderImpulse(1.0f, 100.0f, 0.75f, 0.5f);
    require(energy(feedback, 4300, 1000) > 0.5f,
            "Feedback delay must produce its first repeat");
    require(energy(feedback, 9100, 1000) > 0.2f,
            "Feedback must feed delayed output into later repeats");

    for (int channel = 0; channel < feedback.getNumChannels(); ++channel)
        for (int sample = 0; sample < feedback.getNumSamples(); ++sample)
            require(std::isfinite(feedback.getSample(channel, sample))
                    && std::abs(feedback.getSample(channel, sample)) <= 1.01f,
                    "Delay feedback must remain finite and bounded");
}

void checkBlockIndependenceAndSafety()
{
    constexpr int totalSamples = 2048;
    juce::AudioBuffer<float> input(2, totalSamples);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < totalSamples; ++sample)
            input.setSample(channel, sample, sample % 257 == 0 ? 0.8f : 0.0f);

    Delay whole;
    Delay split;
    whole.initialise({ 48000.0, totalSamples, 2 });
    split.initialise({ 48000.0, totalSamples, 2 });
    whole.updateParameters(true, 0.6f, 20.0f, 0.5f, 2.0f);
    split.updateParameters(true, 0.6f, 20.0f, 0.5f, 2.0f);

    juce::AudioBuffer<float> wholeOutput;
    wholeOutput.makeCopyOf(input);
    whole.modifyBlock(wholeOutput, totalSamples);

    juce::AudioBuffer<float> splitOutput(2, 256);
    for (int offset = 0; offset < totalSamples; offset += 256)
    {
        for (int channel = 0; channel < 2; ++channel)
            splitOutput.copyFrom(channel, 0, input, channel, offset, 256);
        split.modifyBlock(splitOutput, 256);
        for (int channel = 0; channel < 2; ++channel)
            for (int sample = 0; sample < 256; ++sample)
                require(std::abs(splitOutput.getSample(channel, sample)
                                 - wholeOutput.getSample(channel, offset + sample)) < 1e-6f,
                        "Delay output must be independent of block boundaries");
    }

    Delay safeDelay;
    safeDelay.initialise({ 48000.0, 128, 2 });
    safeDelay.updateParameters(true, 1.0f, 50.0f, 0.9f, 5.0f);
    juce::AudioBuffer<float> poisoned(2, 128);
    poisoned.clear();
    poisoned.setSample(0, 0, std::numeric_limits<float>::quiet_NaN());
    poisoned.setSample(1, 0, std::numeric_limits<float>::infinity());
    safeDelay.modifyBlock(poisoned, 128);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 128; ++sample)
            require(std::isfinite(poisoned.getSample(channel, sample)),
                    "Non-finite input must not poison delay output");
}

void checkProcessorIntegration()
{
    Synth0nmsAudioProcessor processor;
    auto& state = processor.getState();
    require(!state.delayEnabled->get(), "Delay must default to disabled");

    *state.delayEnabled = true;
    *state.delayDryWet = 0.62f;
    *state.delayTime = 812.0f;
    *state.delayFeedback = 0.41f;
    *state.delayRate = 1.25f;

    juce::MemoryBlock savedState;
    processor.getStateInformation(savedState);

    Synth0nmsAudioProcessor restoredProcessor;
    restoredProcessor.setStateInformation(savedState.getData(), static_cast<int>(savedState.getSize()));
    auto& restored = restoredProcessor.getState();
    require(restored.delayEnabled->get(), "Restored state must preserve delayEnabled");
    require(std::abs(restored.delayDryWet->get() - 0.62f) < 0.01f,
            "Restored state must preserve delayDryWet");
    require(std::abs(restored.delayTime->get() - 812.0f) < 1.0f,
            "Restored state must preserve delayTime");
    require(std::abs(restored.delayFeedback->get() - 0.41f) < 0.01f,
            "Restored state must preserve delayFeedback");
    require(std::abs(restored.delayRate->get() - 1.25f) < 0.01f,
            "Restored state must preserve delayRate");
}
}

int main()
{
    checkBypassAndDryMix();
    checkDelayTimingAndFeedback();
    checkBlockIndependenceAndSafety();
    checkProcessorIntegration();
    return EXIT_SUCCESS;
}
