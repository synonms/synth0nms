#include "Synthesiser.h"

#include "SynthSound.h"
#include "SynthVoice.h"

#include <juce_dsp/juce_dsp.h>

Synthesiser::Synthesiser(Synth0nmsState& state)
    : m_state(state)
{
    addSound(new SynthSound());
    for (int i = 0; i < 16; ++i)
        addVoice(new SynthVoice());
}

void Synthesiser::initialise (const double sampleRate, const int samplesPerBlock, const int numOutputChannels)
{
    setCurrentPlaybackSampleRate(sampleRate);
    m_parametersInitialised = false;

    juce::dsp::ProcessSpec processSpec {};
    processSpec.maximumBlockSize = samplesPerBlock;
    processSpec.sampleRate = sampleRate;
    processSpec.numChannels = numOutputChannels;

    m_distortion.initialise(processSpec);
    m_delay.initialise(processSpec);
    m_reverb.initialise(processSpec);
    m_outputStage.initialise(processSpec);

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
    int ch1OscAWaveForm = m_state.ch1OscAWaveform->getIndex();
    int ch1OscBWaveForm = m_state.ch1OscBWaveform->getIndex();
    float ch1WaveformBlend = m_state.ch1OscWaveformBlend->get();
    float ch1OscDetuneCents = m_state.ch1OscDetuneCents->get();
    float ch1LfoFreqModDepth = m_state.ch1LfoFreqModDepth->get();

    int ch1FilterType = m_state.ch1FilterType->getIndex();
    float ch1FilterCutoff = m_state.ch1FilterCutoff->get();
    float ch1FilterResonance = m_state.ch1FilterResonance->get();
    float ch1LfoCutoffModDepth = m_state.ch1LfoCutoffModDepth->get();
    float ch1LfoResonanceModDepth = m_state.ch1LfoResModDepth->get();

    float ch1Attack = m_state.ch1Attack->get();
    float ch1Decay = m_state.ch1Decay->get();
    float ch1Sustain = m_state.ch1Sustain->get();
    float ch1Release = m_state.ch1Release->get();

    float ch1Gain = m_state.ch1Gain->get();
    float ch1Pan = m_state.ch1Pan->get();

    auto ch2LfoWaveform = m_state.ch2LfoWaveform->getIndex();
    auto ch2LfoFrequency = m_state.ch2LfoFrequency->get();

    bool ch2IsEnabled = m_state.ch2IsEnabled->get();
    int ch2OscAWaveForm = m_state.ch2OscAWaveform->getIndex();
    int ch2OscBWaveForm = m_state.ch2OscBWaveform->getIndex();
    float ch2WaveformBlend = m_state.ch2OscWaveformBlend->get();
    float ch2OscDetuneCents = m_state.ch2OscDetuneCents->get();
    float ch2LfoFreqModDepth = m_state.ch2LfoFreqModDepth->get();

    int ch2FilterType = m_state.ch2FilterType->getIndex();
    float ch2FilterCutoff = m_state.ch2FilterCutoff->get();
    float ch2FilterResonance = m_state.ch2FilterResonance->get();
    float ch2LfoCutoffModDepth = m_state.ch2LfoCutoffModDepth->get();
    float ch2LfoResonanceModDepth = m_state.ch2LfoResModDepth->get();

    float ch2Attack = m_state.ch2Attack->get();
    float ch2Decay = m_state.ch2Decay->get();
    float ch2Sustain = m_state.ch2Sustain->get();
    float ch2Release = m_state.ch2Release->get();

    float ch2Gain = m_state.ch2Gain->get();
    float ch2Pan = m_state.ch2Pan->get();

    auto ch3LfoWaveform = m_state.ch3LfoWaveform->getIndex();
    auto ch3LfoFrequency = m_state.ch3LfoFrequency->get();

    bool ch3IsEnabled = m_state.ch3IsEnabled->get();
    int ch3OscAWaveForm = m_state.ch3OscAWaveform->getIndex();
    int ch3OscBWaveForm = m_state.ch3OscBWaveform->getIndex();
    float ch3WaveformBlend = m_state.ch3OscWaveformBlend->get();
    float ch3OscDetuneCents = m_state.ch3OscDetuneCents->get();
    float ch3LfoFreqModDepth = m_state.ch3LfoFreqModDepth->get();

    int ch3FilterType = m_state.ch3FilterType->getIndex();
    float ch3FilterCutoff = m_state.ch3FilterCutoff->get();
    float ch3FilterResonance = m_state.ch3FilterResonance->get();
    float ch3LfoCutoffModDepth = m_state.ch3LfoCutoffModDepth->get();
    float ch3LfoResonanceModDepth = m_state.ch3LfoResModDepth->get();

    float ch3Attack = m_state.ch3Attack->get();
    float ch3Decay = m_state.ch3Decay->get();
    float ch3Sustain = m_state.ch3Sustain->get();
    float ch3Release = m_state.ch3Release->get();

    float ch3Gain = m_state.ch3Gain->get();
    float ch3Pan = m_state.ch3Pan->get();

    const std::array<ChannelParameters, 3> parameters {{
        { ch1IsEnabled, { ch1LfoWaveform, ch1LfoFrequency },
          { ch1OscAWaveForm, ch1OscBWaveForm, ch1WaveformBlend, ch1OscDetuneCents, ch1LfoFreqModDepth },
          { ch1FilterType, ch1FilterCutoff, ch1FilterResonance, ch1LfoCutoffModDepth, ch1LfoResonanceModDepth },
          { ch1Attack, ch1Decay, ch1Sustain, ch1Release }, ch1Gain, ch1Pan },
        { ch2IsEnabled, { ch2LfoWaveform, ch2LfoFrequency },
          { ch2OscAWaveForm, ch2OscBWaveForm, ch2WaveformBlend, ch2OscDetuneCents, ch2LfoFreqModDepth },
          { ch2FilterType, ch2FilterCutoff, ch2FilterResonance, ch2LfoCutoffModDepth, ch2LfoResonanceModDepth },
          { ch2Attack, ch2Decay, ch2Sustain, ch2Release }, ch2Gain, ch2Pan },
        { ch3IsEnabled, { ch3LfoWaveform, ch3LfoFrequency },
          { ch3OscAWaveForm, ch3OscBWaveForm, ch3WaveformBlend, ch3OscDetuneCents, ch3LfoFreqModDepth },
          { ch3FilterType, ch3FilterCutoff, ch3FilterResonance, ch3LfoCutoffModDepth, ch3LfoResonanceModDepth },
          { ch3Attack, ch3Decay, ch3Sustain, ch3Release }, ch3Gain, ch3Pan }
    }};

    for (int i = 0; i < getNumVoices(); ++i) {
        if (auto* voice = dynamic_cast<SynthVoice*>(getVoice(i)))
        {
            const std::array<OscillatorChannel*, 3> channels { &voice->channel1, &voice->channel2, &voice->channel3 };
            for (size_t channelIndex = 0; channelIndex < channels.size(); ++channelIndex)
            {
                auto& channel = *channels[channelIndex];
                const auto& current = parameters[channelIndex];
                const auto& previous = m_previousParameters[channelIndex];
                if (!m_parametersInitialised || current.isEnabled != previous.isEnabled)
                    channel.isEnabled = current.isEnabled;
                if (!m_parametersInitialised || current.lfo != previous.lfo)
                    std::apply([&](auto... args) { channel.updateLfoParameters(args...); }, current.lfo);
                if (!m_parametersInitialised || current.oscillator != previous.oscillator)
                    std::apply([&](auto... args) { channel.updateOscillatorParameters(args...); }, current.oscillator);
                if (!m_parametersInitialised || current.filter != previous.filter)
                    std::apply([&](auto... args) { channel.updateFilterParameters(args...); }, current.filter);
                if (!m_parametersInitialised || current.adsr != previous.adsr)
                    std::apply([&](auto... args) { channel.updateAdsrParameters(args...); }, current.adsr);
                if (!m_parametersInitialised || current.gain != previous.gain)
                    channel.updateGainParameters(current.gain);
                if (!m_parametersInitialised || current.pan != previous.pan)
                    voice->updatePanParameters(channelIndex, current.pan);
            }
        }
    }
    const DistortionParameters distortionParameters {
        m_state.distortionEnabled->get(),
        m_state.distortionDrive->get(),
        m_state.distortionInertia->get(),
        m_state.distortionDryWet->get()
    };

    if (!m_parametersInitialised || distortionParameters != m_previousDistortionParameters)
    {
        m_distortion.updateParameters(
            distortionParameters.isEnabled,
            distortionParameters.drive,
            distortionParameters.inertia,
            distortionParameters.dryWet);
        m_previousDistortionParameters = distortionParameters;
    }

    const DelayParameters delayParameters {
        m_state.delayEnabled->get(),
        m_state.delayDryWet->get(),
        m_state.delayTime->get(),
        m_state.delayFeedback->get(),
        m_state.delayRate->get()
    };

    if (!m_parametersInitialised || delayParameters != m_previousDelayParameters)
    {
        m_delay.updateParameters(
            delayParameters.isEnabled,
            delayParameters.dryWet,
            delayParameters.delayTimeMs,
            delayParameters.feedback,
            delayParameters.rate);
        m_previousDelayParameters = delayParameters;
    }

    const ReverbParameters reverbParameters {
        m_state.reverbEnabled->get(),
        m_state.reverbDryWet->get(),
        m_state.reverbSize->get(),
        m_state.reverbDensity->get(),
        m_state.reverbColour->get()
    };

    if (!m_parametersInitialised || reverbParameters != m_previousReverbParameters)
    {
        m_reverb.updateParameters(
            reverbParameters.isEnabled,
            reverbParameters.dryWet,
            reverbParameters.size,
            reverbParameters.density,
            reverbParameters.colour);
        m_previousReverbParameters = reverbParameters;
    }

    m_previousParameters = parameters;
    m_parametersInitialised = true;

    // Render voices
    renderNextBlock(audioBuffer, midiBuffer, 0, audioBuffer.getNumSamples());

    m_distortion.modifyBlock(audioBuffer, audioBuffer.getNumSamples());
    m_delay.modifyBlock(audioBuffer, audioBuffer.getNumSamples());
    m_reverb.modifyBlock(audioBuffer, audioBuffer.getNumSamples());
    m_outputStage.process(audioBuffer, m_state.masterGain->get());
}