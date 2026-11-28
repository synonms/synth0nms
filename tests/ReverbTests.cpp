#include "processing/Synth0nmsAudioProcessor.h"
#include "processing/modifiers/OutputStage.h"
#include "processing/modifiers/Reverb.h"
#include "processing/utilities/CircularBuffer.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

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

bool close(const float actual, const float expected, const float tolerance = 0.0005f)
{
    return std::abs(actual - expected) < tolerance;
}

void checkCircularBuffer()
{
    CircularBuffer buffer;
    buffer.setSize(10);
    require(buffer.getSize() == 1024, "CircularBuffer::setSize(10) must allocate 1024 samples");

    for (int i = 1; i <= 2500; ++i)
        buffer.pushSample(static_cast<float>(i));

    require(close(buffer.readSample(1), 2500.0f), "Delay of 1 must return most recently pushed sample");
    require(close(buffer.readSample(2), 2499.0f), "Delay of 2 must return previous sample");
    require(close(buffer.readSample(500), 2001.0f), "Delay of 500 must survive wrap-around");
    require(close(buffer.readSample(1023), 1478.0f), "Maximum delay must return oldest retained sample");

    require(close(buffer.readSampleInterpolated(1.25f), 2499.75f), "Interpolated read must blend adjacent samples");
    require(close(buffer.readSampleInterpolated(10.5f), 2490.5f), "Interpolated read at midpoint must average neighbours");

    buffer.clear();
    require(buffer.readSample(1) == 0.0f && buffer.readSample(500) == 0.0f, "CircularBuffer::clear must zero all samples");

    buffer.setMinimumSize(1000);
    require(buffer.getSize() == 1024, "setMinimumSize(1000) must round up to 1024");
}

juce::AudioBuffer<float> renderImpulse(const double sampleRate, const int totalSamples,
                                       const float dryWet, const float size,
                                       const float density, const float colour)
{
    Reverb reverb;
    reverb.initialise({ sampleRate, 512, 2 });
    reverb.updateParameters(true, dryWet, size, density, colour);

    juce::AudioBuffer<float> result(2, totalSamples);
    result.clear();

    constexpr int blockSize = 512;
    juce::AudioBuffer<float> block(2, blockSize);
    for (int offset = 0; offset < totalSamples; offset += blockSize)
    {
        const int numSamples = std::min(blockSize, totalSamples - offset);
        block.clear();
        if (offset == 0)
        {
            block.setSample(0, 0, 1.0f);
            block.setSample(1, 0, 1.0f);
        }
        reverb.modifyBlock(block, numSamples);

        for (int ch = 0; ch < 2; ++ch)
            result.copyFrom(ch, offset, block, ch, 0, numSamples);
    }

    return result;
}

float computeEnergy(const juce::AudioBuffer<float>& buffer, const int startSample, const int numSamples)
{
    double energy = 0.0;
    const int endSample = std::min(buffer.getNumSamples(), startSample + numSamples);
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        const float* data = buffer.getReadPointer(ch);
        for (int i = startSample; i < endSample; ++i)
            energy += static_cast<double>(data[i]) * static_cast<double>(data[i]);
    }
    return static_cast<float>(energy);
}

float computeHighFreqRatio(const juce::AudioBuffer<float>& buffer, const int startSample, const int numSamples)
{
    double totalEnergy = 0.0;
    double diffEnergy = 0.0;
    const int endSample = std::min(buffer.getNumSamples(), startSample + numSamples);
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        const float* data = buffer.getReadPointer(ch);
        for (int i = std::max(1, startSample); i < endSample; ++i)
        {
            const double sample = data[i];
            const double diff = sample - data[i - 1];
            totalEnergy += sample * sample;
            diffEnergy += diff * diff;
        }
    }
    return totalEnergy > 0.0 ? static_cast<float>(diffEnergy / totalEnergy) : 0.0f;
}

void checkReverbBypassAndToggle()
{
    Reverb reverb;
    reverb.initialise({ 48000.0, 512, 2 });
    reverb.updateParameters(false, 0.8f, 0.8f, 0.8f, 0.8f);

    juce::AudioBuffer<float> buffer(2, 512);
    for (int i = 0; i < 512; ++i)
    {
        buffer.setSample(0, i, std::sin(static_cast<float>(i) * 0.1f) * 0.5f);
        buffer.setSample(1, i, std::cos(static_cast<float>(i) * 0.1f) * 0.5f);
    }
    juce::AudioBuffer<float> original;
    original.makeCopyOf(buffer);

    reverb.modifyBlock(buffer, 512);
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 0; i < 512; ++i)
            require(buffer.getSample(ch, i) == original.getSample(ch, i),
                    "Disabled reverb must be an exact pass-through");

    // Enabled with 0% wet must match dry input
    reverb.initialise({ 48000.0, 512, 2 });
    reverb.updateParameters(true, 0.0f, 0.7f, 0.7f, 0.5f);
    buffer.makeCopyOf(original);
    reverb.modifyBlock(buffer, 512);
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 0; i < 512; ++i)
            require(close(buffer.getSample(ch, i), original.getSample(ch, i)),
                    "Dry/Wet at 0.0 must output dry signal only");

    // Enabled with 100% wet: dry impulse at sample 0 must be suppressed and wet tail must follow
    const auto fullWet = renderImpulse(48000.0, 48000, 1.0f, 0.6f, 0.6f, 0.5f);
    require(std::abs(fullWet.getSample(0, 0)) < 0.001f && std::abs(fullWet.getSample(1, 0)) < 0.001f,
            "Dry/Wet at 1.0 must suppress the dry impulse at sample 0");
    require(computeEnergy(fullWet, 2000, 40000) > 0.01f,
            "Dry/Wet at 1.0 must produce wet reverb tail energy");

    // Disabling must fade out cleanly and clear stale reverb tails before re-enabling
    reverb.initialise({ 48000.0, 512, 2 });
    reverb.updateParameters(true, 1.0f, 0.9f, 0.7f, 0.5f);
    juce::AudioBuffer<float> excite(2, 512);
    excite.clear();
    excite.setSample(0, 0, 1.0f);
    excite.setSample(1, 0, 1.0f);
    reverb.modifyBlock(excite, 512);
    for (int b = 0; b < 20; ++b)
    {
        excite.clear();
        reverb.modifyBlock(excite, 512);
    }
    require(excite.getMagnitude(0, 0, 512) > 0.001f, "Reverb must have active tail before disable");

    reverb.updateParameters(false, 1.0f, 0.9f, 0.7f, 0.5f);
    for (int b = 0; b < 4; ++b)
    {
        excite.clear();
        reverb.modifyBlock(excite, 512);
    }
    require(excite.getMagnitude(0, 0, 512) == 0.0f && excite.getMagnitude(1, 0, 512) == 0.0f,
            "Disabled reverb must settle to silence on silent input");

    reverb.updateParameters(true, 1.0f, 0.9f, 0.7f, 0.5f);
    excite.clear();
    reverb.modifyBlock(excite, 512);
    require(excite.getMagnitude(0, 0, 512) == 0.0f && excite.getMagnitude(1, 0, 512) == 0.0f,
            "Re-enabling reverb after bypass must not emit stale tail audio");
}

void checkReverbParameters()
{
    constexpr double sampleRate = 48000.0;
    constexpr int twoSeconds = 96000;

    // Size: larger size must produce significantly longer late tail energy
    const auto smallRoom = renderImpulse(sampleRate, twoSeconds, 1.0f, 0.1f, 0.5f, 0.5f);
    const auto largeRoom = renderImpulse(sampleRate, twoSeconds, 1.0f, 0.9f, 0.5f, 0.5f);
    const float smallLateEnergy = computeEnergy(smallRoom, 24000, 72000);
    const float largeLateEnergy = computeEnergy(largeRoom, 24000, 72000);
    require(largeLateEnergy > smallLateEnergy * 5.0f,
            "Larger Size must produce a significantly longer reverb tail");

    // Stability at maximum settings: tail must stay finite, bounded, and decay over time
    const auto maxSettings = renderImpulse(sampleRate, 48000 * 6, 1.0f, 1.0f, 1.0f, 1.0f);
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 0; i < maxSettings.getNumSamples(); ++i)
        {
            const float value = maxSettings.getSample(ch, i);
            require(std::isfinite(value) && std::abs(value) < 4.0f,
                    "Reverb at max settings must remain finite and bounded");
        }
    const float earlyMaxEnergy = computeEnergy(maxSettings, 0, 48000);
    const float lateMaxEnergy = computeEnergy(maxSettings, 48000 * 5, 48000);
    require(lateMaxEnergy < earlyMaxEnergy,
            "Reverb at max settings must strictly decay rather than self-oscillate");

    // Colour: brighter colour must retain substantially more high-frequency content
    const auto darkTail = renderImpulse(sampleRate, 48000, 1.0f, 0.6f, 0.6f, 0.0f);
    const auto brightTail = renderImpulse(sampleRate, 48000, 1.0f, 0.6f, 0.6f, 1.0f);
    const float darkHfRatio = computeHighFreqRatio(darkTail, 4000, 40000);
    const float brightHfRatio = computeHighFreqRatio(brightTail, 4000, 40000);
    require(brightHfRatio > darkHfRatio * 2.0f,
            "Higher Colour must produce a measurably brighter reverb tail");

    // Density: high density must smooth early reflections (lower crest factor than low density)
    const auto sparseTail = renderImpulse(sampleRate, 24000, 1.0f, 0.5f, 0.0f, 0.5f);
    const auto denseTail = renderImpulse(sampleRate, 24000, 1.0f, 0.5f, 1.0f, 0.5f);
    const float sparsePeak = sparseTail.getMagnitude(0, 0, 12000);
    const float sparseRms = sparseTail.getRMSLevel(0, 0, 12000);
    const float densePeak = denseTail.getMagnitude(0, 0, 12000);
    const float denseRms = denseTail.getRMSLevel(0, 0, 12000);
    require(sparseRms > 0.0f && denseRms > 0.0f, "Both low and high density must produce audible tails");
    const float sparseCrest = sparsePeak / sparseRms;
    const float denseCrest = densePeak / denseRms;
    require(denseCrest < sparseCrest,
            "Higher Density must produce smoother, more diffuse reflections (lower crest factor)");

    // Stereo decorrelation: mono impulse should yield distinct, balanced L and R stereo channels
    double stereoDiffEnergy = 0.0;
    for (int i = 0; i < denseTail.getNumSamples(); ++i)
    {
        const double diff = denseTail.getSample(0, i) - denseTail.getSample(1, i);
        stereoDiffEnergy += diff * diff;
    }
    const float leftRms = denseTail.getRMSLevel(0, 0, 24000);
    const float rightRms = denseTail.getRMSLevel(1, 0, 24000);
    require(stereoDiffEnergy > 0.01, "Mono input must produce decorrelated stereo reverb output");
    require(leftRms > 0.001f && rightRms > 0.001f, "Both stereo channels must carry reverb energy");
    require(std::abs(leftRms - rightRms) < std::max(leftRms, rightRms) * 0.4f,
            "Mono input must produce balanced stereo reverb levels");

    // Steady-state wet loudness calibration on a musical 440 Hz tone
    Reverb toneReverb;
    toneReverb.initialise({ sampleRate, 512, 2 });
    toneReverb.updateParameters(true, 1.0f, 0.5f, 0.5f, 0.5f);
    juce::AudioBuffer<float> toneBlock(2, 512);
    double phase = 0.0;
    const double phaseInc = juce::MathConstants<double>::twoPi * 440.0 / sampleRate;
    float dryToneRms = 0.0f;
    for (int b = 0; b < 60; ++b)
    {
        for (int i = 0; i < 512; ++i)
        {
            const float s = static_cast<float>(std::sin(phase)) * 0.5f;
            phase += phaseInc;
            toneBlock.setSample(0, i, s);
            toneBlock.setSample(1, i, s);
        }
        dryToneRms = toneBlock.getRMSLevel(0, 0, 512);
        toneReverb.modifyBlock(toneBlock, 512);
    }
    const float wetToneRmsL = toneBlock.getRMSLevel(0, 0, 512);
    const float wetToneRmsR = toneBlock.getRMSLevel(1, 0, 512);
    require(wetToneRmsL > dryToneRms * 0.4f && wetToneRmsL < dryToneRms * 2.0f,
            "100% wet musical tone level on L must be well-calibrated relative to dry");
    require(wetToneRmsR > dryToneRms * 0.4f && wetToneRmsR < dryToneRms * 2.0f,
            "100% wet musical tone level on R must be well-calibrated relative to dry");
}

void checkBlockIndependenceAndSafety()
{
    // Block size independence
    Reverb whole;
    Reverb split;
    whole.initialise({ 48000.0, 512, 2 });
    split.initialise({ 48000.0, 512, 2 });
    whole.updateParameters(true, 0.5f, 0.6f, 0.7f, 0.4f);
    split.updateParameters(true, 0.5f, 0.6f, 0.7f, 0.4f);

    juce::AudioBuffer<float> input(2, 512);
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 0; i < 512; ++i)
            input.setSample(ch, i, i % 64 == 0 ? 0.8f : 0.0f);

    juce::AudioBuffer<float> wholeOut;
    wholeOut.makeCopyOf(input);
    whole.modifyBlock(wholeOut, 512);

    juce::AudioBuffer<float> chunk(2, 128);
    for (int offset = 0; offset < 512; offset += 128)
    {
        for (int ch = 0; ch < 2; ++ch)
            chunk.copyFrom(ch, 0, input, ch, offset, 128);
        split.modifyBlock(chunk, 128);
        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; i < 128; ++i)
                require(close(chunk.getSample(ch, i), wholeOut.getSample(ch, offset + i), 1e-5f),
                        "Reverb output must be independent of block size");
    }

    // NaN / Inf sanitization
    Reverb nanSafe;
    nanSafe.initialise({ 48000.0, 256, 2 });
    nanSafe.updateParameters(true, 0.7f, 0.8f, 0.8f, 0.8f);
    juce::AudioBuffer<float> poisoned(2, 256);
    poisoned.clear();
    poisoned.setSample(0, 0, std::numeric_limits<float>::quiet_NaN());
    poisoned.setSample(1, 1, std::numeric_limits<float>::infinity());
    poisoned.setSample(0, 10, 0.5f);
    nanSafe.modifyBlock(poisoned, 256);
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 0; i < 256; ++i)
            require(std::isfinite(poisoned.getSample(ch, i)),
                    "Non-finite inputs must not poison reverb output");

    // Multi sample-rate operation
    for (const double sr : { 44100.0, 48000.0, 96000.0 })
    {
        const auto ir = renderImpulse(sr, static_cast<int>(sr * 0.5), 1.0f, 0.5f, 0.5f, 0.5f);
        require(computeEnergy(ir, 0, ir.getNumSamples()) > 0.01f,
                "Reverb must produce audible output across standard sample rates");
    }
}

void checkProcessorIntegration()
{
    // Verify defaults
    Synth0nmsAudioProcessor processor;
    auto& state = processor.getState();
    require(!state.reverbEnabled->get(), "Reverb must default to OFF");
    require(state.reverbDryWet->get() > 0.0f && state.reverbDryWet->get() <= 1.0f,
            "Reverb Dry/Wet must have a valid default");

    // Render short note with reverb OFF vs ON and verify tail continues after note release
    const auto renderPostReleaseRms = [](const bool enableReverb, const float masterGain)
    {
        Synth0nmsAudioProcessor proc;
        auto& st = proc.getState();
        *st.ch1IsEnabled = true;
        *st.ch1Attack = 0.0f;
        *st.ch1Decay = 0.0f;
        *st.ch1Sustain = 1.0f;
        *st.ch1Release = 0.0f;
        *st.ch1Gain = 0.5f;
        *st.masterGain = masterGain;
        *st.reverbEnabled = enableReverb;
        *st.reverbDryWet = 0.5f;
        *st.reverbSize = 0.85f;
        *st.reverbDensity = 0.7f;
        *st.reverbColour = 0.6f;

        proc.prepareToPlay(48000.0, 512);
        juce::AudioBuffer<float> buffer(2, 512);
        juce::MidiBuffer midi;

        // Play note for ~100 ms
        midi.addEvent(juce::MidiMessage::noteOn(1, 69, 1.0f), 0);
        for (int b = 0; b < 10; ++b)
        {
            proc.processBlock(buffer, midi);
            midi.clear();
        }

        // Release note and let ~250 ms pass
        midi.addEvent(juce::MidiMessage::noteOff(1, 69), 0);
        for (int b = 0; b < 24; ++b)
        {
            proc.processBlock(buffer, midi);
            midi.clear();
        }

        return std::max(buffer.getRMSLevel(0, 0, 512), buffer.getRMSLevel(1, 0, 512));
    };

    const float dryPostRelease = renderPostReleaseRms(false, 0.5f);
    const float wetPostRelease = renderPostReleaseRms(true, 0.5f);
    const float mutedWetPostRelease = renderPostReleaseRms(true, 0.0f);

    require(dryPostRelease < 0.0001f, "With reverb OFF and zero release, output must be silent after note-off");
    require(wetPostRelease > 0.002f, "With reverb ON, reverb tail must persist after voice release");
    require(mutedWetPostRelease == 0.0f, "Master Gain at 0 must mute the reverb tail (reverb precedes output stage)");

    // Polyphonic stress test with max reverb settings must stay within -1 dBFS ceiling
    *state.ch1IsEnabled = true;
    *state.ch2IsEnabled = true;
    *state.ch3IsEnabled = true;
    *state.ch1Gain = 1.0f;
    *state.ch2Gain = 1.0f;
    *state.ch3Gain = 1.0f;
    *state.masterGain = 1.0f;
    *state.reverbEnabled = true;
    *state.reverbDryWet = 1.0f;
    *state.reverbSize = 1.0f;
    *state.reverbDensity = 1.0f;
    *state.reverbColour = 1.0f;

    processor.prepareToPlay(48000.0, 512);
    juce::AudioBuffer<float> stressBuffer(2, 512);
    juce::MidiBuffer stressMidi;
    for (int note = 48; note < 64; ++note)
        stressMidi.addEvent(juce::MidiMessage::noteOn(1, note, 1.0f), note - 48);

    for (int block = 0; block < 40; ++block)
    {
        processor.processBlock(stressBuffer, stressMidi);
        stressMidi.clear();
        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; i < 512; ++i)
            {
                const float value = stressBuffer.getSample(ch, i);
                require(std::isfinite(value) && std::abs(value) <= OutputStage::peakCeiling + 1e-6f,
                        "Polyphonic output with max reverb must remain finite and within peak ceiling");
            }
    }

    // State save & restore round-trip
    *state.reverbEnabled = true;
    *state.reverbDryWet = 0.72f;
    *state.reverbSize = 0.83f;
    *state.reverbDensity = 0.41f;
    *state.reverbColour = 0.29f;

    juce::MemoryBlock savedState;
    processor.getStateInformation(savedState);

    Synth0nmsAudioProcessor restoredProcessor;
    restoredProcessor.setStateInformation(savedState.getData(), static_cast<int>(savedState.getSize()));
    auto& restored = restoredProcessor.getState();
    require(restored.reverbEnabled->get(), "Restored state must preserve reverbEnabled");
    require(close(restored.reverbDryWet->get(), 0.72f, 0.01f), "Restored state must preserve reverbDryWet");
    require(close(restored.reverbSize->get(), 0.83f, 0.01f), "Restored state must preserve reverbSize");
    require(close(restored.reverbDensity->get(), 0.41f, 0.01f), "Restored state must preserve reverbDensity");
    require(close(restored.reverbColour->get(), 0.29f, 0.01f), "Restored state must preserve reverbColour");
}
}

int main()
{
    checkCircularBuffer();
    checkReverbBypassAndToggle();
    checkReverbParameters();
    checkBlockIndependenceAndSafety();
    checkProcessorIntegration();
    return EXIT_SUCCESS;
}
