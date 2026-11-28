#include "processing/generators/OscillatorChannel.h"
#include "processing/modifiers/GainStage.h"

#include <cmath>
#include <cstdlib>
#include <iostream>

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

bool close(const float actual, const float expected)
{
    return std::abs(actual - expected) < 0.0001f;
}

void checkGainSmoothing()
{
    GainStage gain;
    gain.initialise({ 48000.0, 512, 2 });
    gain.setVelocity(1.0f);
    gain.setMasterGain(0.0f);
    require(close(gain.modifySample(1.0f), 1.0f), "Initial gain must be applied immediately");
    gain.setMasterGain(20.0f);
    for (int i = 1; i <= 480; ++i)
    {
        if (i % 64 == 0)
            gain.setMasterGain(20.0f);
        require(close(gain.modifySample(1.0f), 1.0f + 9.0f * i / 480.0f),
                "Gain must reach its target in 10 ms without restarting the ramp");
    }

    gain.setMasterGain(0.0f);
    juce::AudioBuffer<float> buffer(2, 480);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 480; ++sample)
            buffer.setSample(channel, sample, 1.0f);
    gain.modifyBlock(buffer, 480);
    require(close(buffer.getSample(0, 0), 10.0f - 9.0f / 480.0f), "Block gain must ramp");
    require(close(buffer.getSample(0, 479), 1.0f), "Block gain must reach its target");
    for (int sample = 0; sample < 480; ++sample)
        require(buffer.getSample(0, sample) == buffer.getSample(1, sample),
                "Gain must advance once per frame, not once per channel");

    gain.initialise({ 44100.0, 512, 2 });
    gain.setMasterGain(20.0f);
    require(close(gain.modifySample(1.0f), 10.0f), "Reinitialisation must apply the current gain immediately");
}

void configureChannel(OscillatorChannel& channel, const float blend)
{
    channel.initialise({ 48000.0, 512, 1 });
    channel.updateLfoParameters(0, 1.0f);
    channel.updateOscillatorParameters(0, 2, blend, 0.0f, 0.0f);
    channel.updateFilterParameters(0, 1000.0f, 0.0f, 0.0f, 0.0f);
    channel.updateAdsrParameters(0.0f, 0.0f, 1.0f, 0.1f);
    channel.updateGainParameters(0.5f);
}

void checkIdleTargets()
{
    OscillatorChannel changed;
    OscillatorChannel initial;
    configureChannel(changed, 0.0f);
    configureChannel(initial, 1.0f);
    changed.updateOscillatorParameters(0, 2, 1.0f, 0.0f, 0.0f);
    changed.updateGainParameters(1.0f);
    initial.updateGainParameters(1.0f);
    changed.startNote(69, 1.0f, nullptr, 0);
    initial.startNote(69, 1.0f, nullptr, 0);
    for (int i = 0; i < 512; ++i)
        require(changed.getNextSample() == initial.getNextSample(), "Idle voices must start with current targets");
}

void checkBlendSmoothing()
{
    OscillatorChannel ramp;
    OscillatorChannel low;
    OscillatorChannel high;
    configureChannel(ramp, 0.0001f);
    configureChannel(low, 0.0001f);
    configureChannel(high, 1.0f);
    for (auto* channel : { &ramp, &low, &high })
        channel->startNote(69, 1.0f, nullptr, 0);

    for (int i = 0; i < 500; ++i)
    {
        ramp.getNextSample();
        low.getNextSample();
        high.getNextSample();
    }

    for (int i = 1; i <= 480; ++i)
    {
        if (i == 1 || i % 64 == 0)
            ramp.updateOscillatorParameters(0, 2, 1.0f, 0.0f, 0.0f);
        const float actual = ramp.getNextSample();
        const float lower = low.getNextSample();
        const float upper = high.getNextSample();
        require(close(actual, lower + (upper - lower) * i / 480.0f),
                "Blend must ramp smoothly and reach its target without restarting");
    }
}

void checkFilterSmoothing()
{
    OscillatorChannel filtered;
    OscillatorChannel unfiltered;
    configureChannel(filtered, 0.0f);
    configureChannel(unfiltered, 0.0f);
    filtered.updateFilterParameters(1, 1000.0f, 0.0f, 0.0f, 0.0f);
    filtered.startNote(69, 1.0f, nullptr, 0);
    unfiltered.startNote(69, 1.0f, nullptr, 0);
    TptFilter reference;
    reference.initialise({ 48000.0, 512, 1 });
    reference.setMode(TptFilter::Mode::LowPass);
    reference.setParameters(1000.0f, 0.0f);

    for (int i = 0; i < 500; ++i)
        require(close(filtered.getNextSample(), reference.modifySample(unfiltered.getNextSample())),
                "Initial filter settings must be applied immediately");
    for (int i = 1; i <= 480; ++i)
    {
        if (i == 1 || i % 64 == 0)
            filtered.updateFilterParameters(1, 9000.0f, 0.8f, 0.0f, 0.0f);
        reference.setParameters(1000.0f + 8000.0f * i / 480.0f, 0.8f * i / 480.0f);
        require(close(filtered.getNextSample(), reference.modifySample(unfiltered.getNextSample())),
                "Filter cutoff and resonance must ramp over 10 ms");
    }
}
}

int main()
{
    checkGainSmoothing();
    checkIdleTargets();
    checkBlendSmoothing();
    checkFilterSmoothing();
}
