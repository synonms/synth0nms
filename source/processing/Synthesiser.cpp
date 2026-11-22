#include "Synthesiser.h"

#include "SynthSound.h"
#include "SynthVoice.h"

#include <juce_dsp/juce_dsp.h>

Synthesiser::Synthesiser(Synth0nmsState& state)
    : m_state(state)
{
    addSound(new SynthSound());
    addVoice(new SynthVoice());
    addVoice(new SynthVoice());
    addVoice(new SynthVoice());
}

void Synthesiser::initialise (const double sampleRate, const int samplesPerBlock, const int numOutputChannels)
{
    m_sampleRate = sampleRate;

    setCurrentPlaybackSampleRate(sampleRate);

    juce::dsp::ProcessSpec processSpec {};
    processSpec.maximumBlockSize = samplesPerBlock;
    processSpec.sampleRate = sampleRate;
    processSpec.numChannels = numOutputChannels;

    for (int i = 0; i < getNumVoices(); ++i) {
        if (auto* voice = dynamic_cast<SynthVoice*>(getVoice(i))) {
            voice->initialise(processSpec);
        }
    }
}

void Synthesiser::processBlock (juce::AudioBuffer<float>& audioBuffer, const juce::MidiBuffer& midiBuffer)
{
    auto ch1LfoWaveform = m_state.ch1LfoWaveform->getIndex();
    auto ch1LfoFrequency = m_state.ch1LfoFrequency->get();

    bool ch1IsEnabled = m_state.ch1IsEnabled->get();
    bool ch1HasKeyboard = m_state.ch1HasKeyboard->get();
    int ch1OscAWaveForm = m_state.ch1OscAWaveform->getIndex();
    int ch1OscBWaveForm = m_state.ch1OscBWaveform->getIndex();
    float ch1WaveformBlend = m_state.ch1OscWaveformBlend->get();
    float ch1OscFrequency = m_state.ch1OscFrequency->get();
    float ch1OscDetuneCents = m_state.ch1OscDetuneCents->get();
    float ch1OscLfoModDepth = m_state.ch1OscLfoModDepth->get();
    float ch1OscAdsrModDepth = m_state.ch1OscAdsrModDepth->get();

    int ch1FilterType = m_state.ch1FilterType->getIndex();
    float ch1FilterCutoff = m_state.ch1FilterCutoff->get();
    float ch1FilterResonance = m_state.ch1FilterResonance->get();

    auto ch2LfoWaveform = m_state.ch2LfoWaveform->getIndex();
    auto ch2LfoFrequency = m_state.ch2LfoFrequency->get();

    bool ch2IsEnabled = m_state.ch1IsEnabled->get();
    bool ch2HasKeyboard = m_state.ch1HasKeyboard->get();
    int ch2OscAWaveForm = m_state.ch1OscAWaveform->getIndex();
    int ch2OscBWaveForm = m_state.ch1OscBWaveform->getIndex();
    float ch2WaveformBlend = m_state.ch1OscWaveformBlend->get();
    float ch2OscFrequency = m_state.ch1OscFrequency->get();
    float ch2OscDetuneCents = m_state.ch1OscDetuneCents->get();
    float ch2OscLfoModDepth = m_state.ch1OscLfoModDepth->get();
    float ch2OscAdsrModDepth = m_state.ch1OscAdsrModDepth->get();

    int ch2FilterType = m_state.ch2FilterType->getIndex();
    float ch2FilterCutoff = m_state.ch2FilterCutoff->get();
    float ch2FilterResonance = m_state.ch2FilterResonance->get();

    auto ch3LfoWaveform = m_state.ch3LfoWaveform->getIndex();
    auto ch3LfoFrequency = m_state.ch3LfoFrequency->get();

    bool ch3IsEnabled = m_state.ch1IsEnabled->get();
    bool ch3HasKeyboard = m_state.ch1HasKeyboard->get();
    int ch3OscAWaveForm = m_state.ch1OscAWaveform->getIndex();
    int ch3OscBWaveForm = m_state.ch1OscBWaveform->getIndex();
    float ch3WaveformBlend = m_state.ch1OscWaveformBlend->get();
    float ch3OscFrequency = m_state.ch1OscFrequency->get();
    float ch3OscDetuneCents = m_state.ch1OscDetuneCents->get();
    float ch3OscLfoModDepth = m_state.ch1OscLfoModDepth->get();
    float ch3OscAdsrModDepth = m_state.ch1OscAdsrModDepth->get();

    int ch3FilterType = m_state.ch3FilterType->getIndex();
    float ch3FilterCutoff = m_state.ch3FilterCutoff->get();
    float ch3FilterResonance = m_state.ch3FilterResonance->get();

    for (int i = 0; i < getNumVoices(); ++i) {
        if (auto* voice = dynamic_cast<SynthVoice*>(getVoice(i)))
        {
            // TODO:
            voice->channel1.isEnabled = ch1IsEnabled;
            voice->channel1.updateLfoParameters(ch1LfoWaveform, ch1LfoFrequency);
            voice->channel1.updateOscillatorParameters(ch1HasKeyboard, ch1OscAWaveForm, ch1OscBWaveForm, ch1WaveformBlend, ch1OscFrequency, ch1OscDetuneCents, ch1OscLfoModDepth, ch1OscAdsrModDepth);
            voice->channel1.updateFilterParameters(ch1FilterType, ch1FilterCutoff, ch1FilterResonance);
            voice->channel2.isEnabled = ch2IsEnabled;
            voice->channel2.updateLfoParameters(ch2LfoWaveform, ch2LfoFrequency);
            voice->channel2.updateOscillatorParameters(ch2HasKeyboard, ch2OscAWaveForm, ch2OscBWaveForm, ch2WaveformBlend, ch2OscFrequency, ch2OscDetuneCents, ch2OscLfoModDepth, ch2OscAdsrModDepth);
            voice->channel2.updateFilterParameters(ch2FilterType, ch2FilterCutoff, ch2FilterResonance);
            voice->channel3.isEnabled = ch3IsEnabled;
            voice->channel3.updateLfoParameters(ch3LfoWaveform, ch3LfoFrequency);
            voice->channel3.updateOscillatorParameters(ch3HasKeyboard, ch3OscAWaveForm, ch3OscBWaveForm, ch3WaveformBlend, ch3OscFrequency, ch3OscDetuneCents, ch3OscLfoModDepth, ch3OscAdsrModDepth);
            voice->channel3.updateFilterParameters(ch3FilterType, ch3FilterCutoff, ch3FilterResonance);
        }
    }

    renderNextBlock(audioBuffer, midiBuffer, 0, audioBuffer.getNumSamples());
}