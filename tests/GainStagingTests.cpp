#include "processing/Synth0nmsAudioProcessor.h"
#include "processing/modifiers/OutputStage.h"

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

bool close(const float actual, const float expected, const float tolerance = 0.0001f)
{
    return std::abs(actual - expected) < tolerance;
}

void checkOutputStage()
{
    OutputStage stage;
    stage.initialise({ 48000.0, 512, 2 });
    juce::AudioBuffer<float> buffer(2, 512);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 512; ++sample)
            buffer.setSample(channel, sample, 0.1f);
    stage.process(buffer, 0.5f);
    require(close(buffer.getSample(0, 0), 0.1f), "Master midpoint must be unity");

    stage.process(buffer, 1.0f);
    require(close(buffer.getSample(0, 0), 0.1f * (1.0f + 1.0f / 480.0f)), "Master gain must ramp");
    require(close(buffer.getSample(0, 479), 0.2f), "Master maximum must boost by 2x");
    for (int sample = 0; sample < 512; ++sample)
        require(buffer.getSample(0, sample) == buffer.getSample(1, sample), "Master ramp must be stereo linked");

    stage.initialise({ 48000.0, 512, 2 });
    buffer.clear();
    buffer.setSample(0, 0, 4.0f);
    buffer.setSample(1, 0, 2.0f);
    buffer.setSample(0, 1, std::numeric_limits<float>::quiet_NaN());
    buffer.setSample(1, 1, std::numeric_limits<float>::infinity());
    stage.process(buffer, 0.5f);
    require(close(buffer.getSample(0, 0), OutputStage::peakCeiling), "Limiter must enforce -1 dBFS");
    require(close(buffer.getSample(1, 0), OutputStage::peakCeiling / 2.0f), "Limiter must preserve stereo balance");
    require(buffer.getSample(0, 1) == 0.0f && buffer.getSample(1, 1) == 0.0f,
            "Non-finite samples must not reach the output");

    stage.initialise({ 48000.0, 512, 2 });
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 512; ++sample)
            buffer.setSample(channel, sample, 0.5f);
    stage.process(buffer, 0.0f);
    require(buffer.getMagnitude(0, 0, 512) == 0.0f, "Master minimum must mute");

    stage.initialise({ 48000.0, 512, 2 });
    buffer.clear();
    buffer.setSample(0, 0, 4.0f);
    buffer.setSample(0, 1, 0.5f);
    buffer.setSample(0, 511, 0.5f);
    stage.process(buffer, 0.5f);
    require(buffer.getSample(0, 1) < buffer.getSample(0, 511)
                && buffer.getSample(0, 511) < 0.5f,
            "Limiter gain must recover smoothly across samples");
}

void checkBlockIndependence()
{
    OutputStage whole;
    OutputStage split;
    whole.initialise({ 48000.0, 512, 2 });
    split.initialise({ 48000.0, 512, 2 });
    juce::AudioBuffer<float> input(2, 512);
    juce::AudioBuffer<float> part(2, 128);
    for (int channel = 0; channel < 2; ++channel)
        for (int sample = 0; sample < 512; ++sample)
            input.setSample(channel, sample, sample % 97 == 0 ? 2.0f : 0.2f);

    whole.process(input, 0.5f);
    for (int offset = 0; offset < 512; offset += 128)
    {
        for (int channel = 0; channel < 2; ++channel)
            for (int sample = 0; sample < 128; ++sample)
                part.setSample(channel, sample, (sample + offset) % 97 == 0 ? 2.0f : 0.2f);
        split.process(part, 0.5f);
        for (int channel = 0; channel < 2; ++channel)
            for (int sample = 0; sample < 128; ++sample)
                require(close(part.getSample(channel, sample), input.getSample(channel, sample + offset)),
                        "Limiter state must be independent of block boundaries");
    }
}

float renderLevel(const int channel, const float channelGain, const float masterGain)
{
    Synth0nmsAudioProcessor processor;
    auto& state = processor.getState();
    *state.ch1IsEnabled = channel == 1;
    *state.ch2IsEnabled = channel == 2;
    *state.ch3IsEnabled = channel == 3;
    *state.ch1Gain = channelGain;
    *state.ch2Gain = channelGain;
    *state.ch3Gain = channelGain;
    *state.masterGain = masterGain;
    processor.prepareToPlay(48000.0, 512);
    juce::AudioBuffer<float> buffer(2, 512);
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOn(1, 69, 1.0f), 0);
    for (int block = 0; block < 10; ++block)
    {
        processor.processBlock(buffer, midi);
        midi.clear();
    }
    const float rms = buffer.getRMSLevel(0, 0, 512);
    require(close(processor.currentRmsLevelLeft.load(), rms), "Meter must read final output");
    require(close(processor.currentRmsLevelRight.load(), buffer.getRMSLevel(1, 0, 512)),
            "Right meter must read final output");
    return rms;
}

void checkGainControls()
{
    for (int channel = 1; channel <= 3; ++channel)
    {
        const float unity = renderLevel(channel, 0.5f, 0.5f);
        require(unity > 0.001f, "Enabled channel must produce sound");
        require(renderLevel(channel, 0.0f, 0.5f) == 0.0f, "Channel minimum must mute");
        require(close(renderLevel(channel, 0.2f, 0.5f), unity * 0.4f), "Channel gain must cut");
        require(close(renderLevel(channel, 1.0f, 0.5f), unity * 2.0f), "Channel gain must boost");
        require(renderLevel(channel, 0.5f, 0.0f) == 0.0f, "Master minimum must mute");
        require(close(renderLevel(channel, 0.5f, 0.2f), unity * 0.4f), "Master gain must cut");
        require(close(renderLevel(channel, 0.5f, 1.0f), unity * 2.0f), "Master gain must boost");
    }
}

void checkPolyphonicSafety()
{
    Synth0nmsAudioProcessor processor;
    auto& state = processor.getState();
    Synthesiser synth(state);
    require(synth.getNumVoices() == 16, "Synth must provide 16 voices");
    auto layout = processor.getBusesLayout();
    require(processor.checkBusesLayoutSupported(layout), "Default stereo layout must be supported");
    layout.outputBuses.getReference(0) = juce::AudioChannelSet::mono();
    require(!processor.checkBusesLayoutSupported(layout), "Unsupported mono layout must be rejected");
    *state.ch1IsEnabled = true;
    *state.ch2IsEnabled = true;
    *state.ch3IsEnabled = true;
    *state.ch1Gain = 1.0f;
    *state.ch2Gain = 1.0f;
    *state.ch3Gain = 1.0f;
    *state.masterGain = 1.0f;
    *state.ch1OscAWaveform = 2;
    *state.ch2OscAWaveform = 2;
    *state.ch3OscAWaveform = 2;
    *state.ch1Pan = -1.0f;
    *state.ch2Pan = 1.0f;
    *state.ch3Pan = -1.0f;
    *state.ch1FilterType = 1;
    *state.ch1FilterResonance = 0.99f;
    *state.ch2FilterType = 2;
    *state.ch2FilterResonance = 0.99f;
    processor.prepareToPlay(48000.0, 512);
    juce::AudioBuffer<float> buffer(2, 512);
    juce::MidiBuffer midi;
    for (int note = 48; note < 80; ++note)
        midi.addEvent(juce::MidiMessage::noteOn(1, note, 1.0f), note - 48);
    float maxPeak = 0.0f;
    for (int block = 0; block < 100; ++block)
    {
        if (block == 50)
            for (int note = 48; note < 80; ++note)
                midi.addEvent(juce::MidiMessage::noteOff(1, note), note - 48);
        processor.processBlock(buffer, midi);
        midi.clear();
        for (int channel = 0; channel < 2; ++channel)
            for (int sample = 0; sample < 512; ++sample)
            {
                const float value = buffer.getSample(channel, sample);
                require(std::isfinite(value) && std::abs(value) <= OutputStage::peakCeiling,
                        "Polyphonic output must remain finite and within the peak ceiling");
                maxPeak = std::max(maxPeak, std::abs(value));
            }
    }
    require(maxPeak > OutputStage::peakCeiling * 0.99f, "Stress test must exercise the limiter");
}
}

int main()
{
    checkOutputStage();
    checkBlockIndependence();
    checkGainControls();
    checkPolyphonicSafety();
}
