#include "processing/Synth0nmsAudioProcessor.h"
#include "processing/generators/OscillatorChannel.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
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

std::vector<float> renderProcessor(Synth0nmsAudioProcessor& processor, const int numBlocks = 12, const int blockSize = 512)
{
    processor.prepareToPlay(48000.0, blockSize);
    juce::AudioBuffer<float> buffer(2, blockSize);
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOn(1, 69, 1.0f), 0);

    std::vector<float> samples;
    samples.reserve(static_cast<size_t>(numBlocks * blockSize));
    for (int block = 0; block < numBlocks; ++block)
    {
        processor.processBlock(buffer, midi);
        midi.clear();
        for (int i = 0; i < blockSize; ++i)
            samples.push_back(buffer.getSample(0, i));
    }
    return samples;
}

float maxDifference(const std::vector<float>& a, const std::vector<float>& b)
{
    require(a.size() == b.size(), "Rendered buffers must have equal length");
    float maxDiff = 0.0f;
    for (size_t i = 0; i < a.size(); ++i)
        maxDiff = std::max(maxDiff, std::abs(a[i] - b[i]));
    return maxDiff;
}

void checkZeroDepthChannelHasNoLfoModulation()
{
    for (int filterMode = 0; filterMode <= 4; ++filterMode)
    {
        OscillatorChannel reference;
        reference.initialise({ 48000.0, 512, 1 });
        reference.updateLfoParameters(0, 0.0f);
        reference.updateOscillatorParameters(1, 2, 0.3f, 0.0f, 0.0f);
        reference.updateFilterParameters(filterMode, 1200.0f, 0.5f, 0.0f, 0.0f);
        reference.updateAdsrParameters(0.0f, 0.0f, 1.0f, 0.1f);
        reference.updateGainParameters(0.5f);
        reference.startNote(69, 1.0f, nullptr, 0);

        for (int lfoWaveform = 0; lfoWaveform < 4; ++lfoWaveform)
        {
            for (const float lfoFreq : { 1.0f, 20.0f, 120.0f })
            {
                OscillatorChannel candidate;
                candidate.initialise({ 48000.0, 512, 1 });
                candidate.updateLfoParameters(lfoWaveform, lfoFreq);
                candidate.updateOscillatorParameters(1, 2, 0.3f, 0.0f, 0.0f);
                candidate.updateFilterParameters(filterMode, 1200.0f, 0.5f, 0.0f, 0.0f);
                candidate.updateAdsrParameters(0.0f, 0.0f, 1.0f, 0.1f);
                candidate.updateGainParameters(0.5f);
                candidate.startNote(69, 1.0f, nullptr, 0);

                OscillatorChannel refCopy;
                refCopy.initialise({ 48000.0, 512, 1 });
                refCopy.updateLfoParameters(0, 0.0f);
                refCopy.updateOscillatorParameters(1, 2, 0.3f, 0.0f, 0.0f);
                refCopy.updateFilterParameters(filterMode, 1200.0f, 0.5f, 0.0f, 0.0f);
                refCopy.updateAdsrParameters(0.0f, 0.0f, 1.0f, 0.1f);
                refCopy.updateGainParameters(0.5f);
                refCopy.startNote(69, 1.0f, nullptr, 0);

                for (int i = 0; i < 4096; ++i)
                    require(candidate.getNextSample() == refCopy.getNextSample(),
                            "Zero LFO mod depth must produce no audible LFO modulation");
            }
        }
    }
}

void checkLegacySavedStateWithOrphanedLfoAmpModDepth()
{
    // Verify that legacy state containing non-zero ch{1,2,3}LfoAmpModDepth (from before its UI slider was removed)
    // does not cause audible LFO modulation when the visible LFO modulation sliders are at 0.
    for (int channel = 1; channel <= 3; ++channel)
    {
        Synth0nmsAudioProcessor baseline;
        auto& baseState = baseline.getState();
        *baseState.ch1IsEnabled = channel == 1;
        *baseState.ch2IsEnabled = channel == 2;
        *baseState.ch3IsEnabled = channel == 3;
        *baseState.ch1LfoFrequency = 20.0f;
        *baseState.ch2LfoFrequency = 20.0f;
        *baseState.ch3LfoFrequency = 20.0f;
        const auto expected = renderProcessor(baseline);

        Synth0nmsAudioProcessor restored;
        juce::MemoryBlock stateBlock;
        baseline.getStateInformation(stateBlock);

        // Inject legacy ch{1,2,3}LfoAmpModDepth parameters into the saved XML state.
        auto xml = juce::AudioProcessor::getXmlFromBinary(stateBlock.getData(), static_cast<int>(stateBlock.getSize()));
        require(xml != nullptr, "Serialized state XML must be valid");
        for (const char* id : { "ch1LfoAmpModDepth", "ch2LfoAmpModDepth", "ch3LfoAmpModDepth" })
        {
            auto* param = xml->createNewChildElement("PARAM");
            param->setAttribute("id", id);
            param->setAttribute("value", 1.0);
        }
        juce::MemoryBlock legacyStateBlock;
        juce::AudioProcessor::copyXmlToBinary(*xml, legacyStateBlock);
        restored.setStateInformation(legacyStateBlock.getData(), static_cast<int>(legacyStateBlock.getSize()));

        const auto actual = renderProcessor(restored);
        require(maxDifference(expected, actual) == 0.0f,
                "Legacy LfoAmpModDepth in saved state must not modulate audio");
    }
}

void checkModulationOnlyWhenSlidersDialledIn()
{
    Synth0nmsAudioProcessor clean;
    auto& cleanState = clean.getState();
    *cleanState.ch1OscAWaveform = 1; // Sawtooth
    *cleanState.ch1FilterType = 1;   // LowPass
    *cleanState.ch1FilterCutoff = 1200.0f;
    *cleanState.ch1FilterResonance = 0.5f;
    *cleanState.ch1LfoFrequency = 20.0f;
    const auto cleanOutput = renderProcessor(clean);

    // Changing LFO frequency/waveform with all mod sliders at 0 must not change output.
    Synth0nmsAudioProcessor differentLfo;
    auto& diffState = differentLfo.getState();
    *diffState.ch1OscAWaveform = 1;
    *diffState.ch1FilterType = 1;
    *diffState.ch1FilterCutoff = 1200.0f;
    *diffState.ch1FilterResonance = 0.5f;
    *diffState.ch1LfoWaveform = 2;
    *diffState.ch1LfoFrequency = 110.0f;
    require(maxDifference(cleanOutput, renderProcessor(differentLfo)) == 0.0f,
            "Changing LFO rate/shape with 0 mod depth must not affect output");

    // Dialling in each LFO modulation slider must audibly modulate the output.
    {
        Synth0nmsAudioProcessor freqMod;
        auto& s = freqMod.getState();
        *s.ch1OscAWaveform = 1;
        *s.ch1FilterType = 1;
        *s.ch1FilterCutoff = 1200.0f;
        *s.ch1FilterResonance = 0.5f;
        *s.ch1LfoFrequency = 20.0f;
        *s.ch1LfoFreqModDepth = 0.5f;
        require(maxDifference(cleanOutput, renderProcessor(freqMod)) > 0.01f,
                "Dialling in LFO frequency modulation must modulate output");
    }
    {
        Synth0nmsAudioProcessor cutoffMod;
        auto& s = cutoffMod.getState();
        *s.ch1OscAWaveform = 1;
        *s.ch1FilterType = 1;
        *s.ch1FilterCutoff = 1200.0f;
        *s.ch1FilterResonance = 0.5f;
        *s.ch1LfoFrequency = 20.0f;
        *s.ch1LfoCutoffModDepth = 0.5f;
        require(maxDifference(cleanOutput, renderProcessor(cutoffMod)) > 0.01f,
                "Dialling in LFO cutoff modulation must modulate output");
    }
    {
        Synth0nmsAudioProcessor resMod;
        auto& s = resMod.getState();
        *s.ch1OscAWaveform = 1;
        *s.ch1FilterType = 1;
        *s.ch1FilterCutoff = 1200.0f;
        *s.ch1FilterResonance = 0.5f;
        *s.ch1LfoFrequency = 20.0f;
        *s.ch1LfoResModDepth = 0.5f;
        require(maxDifference(cleanOutput, renderProcessor(resMod)) > 0.001f,
                "Dialling in LFO resonance modulation must modulate output");
    }
}

void checkFilterParameterDefaultsAndModes()
{
    Synth0nmsAudioProcessor processor;
    auto& state = processor.getState();
    const juce::StringArray expectedChoices { "None", "LowPass", "HighPass", "BandPass", "Notch" };
    for (auto* filterType : { state.ch1FilterType, state.ch2FilterType, state.ch3FilterType })
    {
        require(filterType->choices == expectedChoices, "Filter type choices must include None..Notch");
        require(filterType->getIndex() == 0, "Filter type must default to None");
    }
    for (auto* resonance : { state.ch1FilterResonance, state.ch2FilterResonance, state.ch3FilterResonance })
        require(resonance->get() == 0.0f, "Filter resonance must default to 0.0 within its 0..1 range");

    // Verify filter type None bypasses filtering even when filter LFO mod depths are dialled in.
    *state.ch1OscAWaveform = 1;
    *state.ch1FilterType = 0; // None
    const auto unfiltered = renderProcessor(processor);

    Synth0nmsAudioProcessor unfilteredWithMod;
    auto& modState = unfilteredWithMod.getState();
    *modState.ch1OscAWaveform = 1;
    *modState.ch1FilterType = 0; // None
    *modState.ch1LfoCutoffModDepth = 1.0f;
    *modState.ch1LfoResModDepth = 1.0f;
    require(maxDifference(unfiltered, renderProcessor(unfilteredWithMod)) == 0.0f,
            "Filter type None must bypass filtering regardless of filter LFO modulation");
}
}

int main()
{
    checkZeroDepthChannelHasNoLfoModulation();
    checkLegacySavedStateWithOrphanedLfoAmpModDepth();
    checkModulationOnlyWhenSlidersDialledIn();
    checkFilterParameterDefaultsAndModes();
    return EXIT_SUCCESS;
}
