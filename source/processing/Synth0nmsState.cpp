#include "Synth0nmsState.h"

Synth0nmsState::Synth0nmsState(juce::AudioProcessor& audioProcessor)
    : m_apValueTreeState(audioProcessor, nullptr, "SYNTH0NMS", createParameterLayout())
{
}

std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> Synth0nmsState::addButtonAttachment(const juce::String& parameterId, juce::Button& button)
{
    return std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(m_apValueTreeState, parameterId, button);
}

std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> Synth0nmsState::addComboBoxAttachment(const juce::String& parameterId, juce::ComboBox& comboBox)
{
    return std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(m_apValueTreeState, parameterId, comboBox);
}

std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> Synth0nmsState::addSliderAttachment(const juce::String& parameterId, juce::Slider& slider)
{
    return std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(m_apValueTreeState, parameterId, slider);
}

juce::AudioProcessorValueTreeState::ParameterLayout Synth0nmsState::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // Channel enable
    auto ch1IsEnabledParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID(juce::String("ch1") + ParameterIds::isEnabled, 1), "Is Enabled", true);
    ch1IsEnabled = ch1IsEnabledParam.get();
    layout.add(std::move(ch1IsEnabledParam));

    auto ch2IsEnabledParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID(juce::String("ch2") + ParameterIds::isEnabled, 1), "Is Enabled", false);
    ch2IsEnabled = ch2IsEnabledParam.get();
    layout.add(std::move(ch2IsEnabledParam));

    auto ch3IsEnabledParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID(juce::String("ch3") + ParameterIds::isEnabled, 1), "Is Enabled", false);
    ch3IsEnabled = ch3IsEnabledParam.get();
    layout.add(std::move(ch3IsEnabledParam));

    // Is frequency driven by input (keyboard) - NOTE: This should disable FREQ slider
    auto ch1HasKeyboardParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID(juce::String("ch1") + ParameterIds::hasKeyboard, 1), "Has Keyboard", true);
    ch1HasKeyboard = ch1HasKeyboardParam.get();
    layout.add(std::move(ch1HasKeyboardParam));

    auto ch2HasKeyboardParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID(juce::String("ch2") + ParameterIds::hasKeyboard, 1), "Has Keyboard", true);
    ch2HasKeyboard = ch2HasKeyboardParam.get();
    layout.add(std::move(ch2HasKeyboardParam));

    auto ch3HasKeyboardParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID(juce::String("ch3") + ParameterIds::hasKeyboard, 1), "Has Keyboard", true);
    ch3HasKeyboard = ch3HasKeyboardParam.get();
    layout.add(std::move(ch3HasKeyboardParam));

    // LFO
    // Maps 0, 1, 2 to Sine, Saw, Square
    juce::StringArray lfoWaves {"Sine", "Sawtooth", "Square", "Triangle"};
    auto lfoFrequencyRange = juce::NormalisableRange<float>(0.0f, 220.0f, 1.0f, 0.3f);

    auto ch1LfoWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch1") + ParameterIds::lfoWaveform, 1), "LFO Waveform", lfoWaves, 0);
    ch1LfoWaveform = ch1LfoWaveformParam.get();
    layout.add(std::move(ch1LfoWaveformParam));

    auto ch1LfoFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::lfoFrequency, 1), "LFO Frequency", lfoFrequencyRange, 20.0f);
    ch1LfoFrequency = ch1LfoFrequencyParam.get();
    layout.add(std::move(ch1LfoFrequencyParam));

    auto ch2LfoWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch2") + ParameterIds::lfoWaveform, 1), "LFO Waveform", lfoWaves, 0);
    ch2LfoWaveform = ch2LfoWaveformParam.get();
    layout.add(std::move(ch2LfoWaveformParam));

    auto ch2LfoFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::lfoFrequency, 1), "LFO Frequency", lfoFrequencyRange, 20.0f);
    ch2LfoFrequency = ch2LfoFrequencyParam.get();
    layout.add(std::move(ch2LfoFrequencyParam));

    auto ch3LfoWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch3") + ParameterIds::lfoWaveform, 1), "LFO Waveform", lfoWaves, 0);
    ch3LfoWaveform = ch3LfoWaveformParam.get();
    layout.add(std::move(ch3LfoWaveformParam));

    auto ch3LfoFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::lfoFrequency, 1), "LFO Frequency", lfoFrequencyRange, 20.0f);
    ch3LfoFrequency = ch3LfoFrequencyParam.get();
    layout.add(std::move(ch3LfoFrequencyParam));


    // OSCILLATOR
    // Maps 0, 1, 2 to Sine, Saw, Square
    juce::StringArray oscWaves {"Sine", "Sawtooth", "Square", "Triangle"};
    auto oscBlendRange = juce::NormalisableRange<float>(0.0f, 1.0f, 0.1f);

    auto ch1OscAWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch1") + ParameterIds::oscAWaveform, 1), "Waveform A", oscWaves, 0);
    ch1OscAWaveform = ch1OscAWaveformParam.get();
    layout.add(std::move(ch1OscAWaveformParam));

    auto ch1OscBWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch1") + ParameterIds::oscBWaveform, 1), "Waveform B", oscWaves, 0);
    ch1OscBWaveform = ch1OscBWaveformParam.get();
    layout.add(std::move(ch1OscBWaveformParam));

    auto ch1OscWaveformBlendParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::oscWaveformBlend, 1), "Blend", oscBlendRange, 0);
    ch1OscWaveformBlend = ch1OscWaveformBlendParam.get();
    layout.add(std::move(ch1OscWaveformBlendParam));

    auto ch2OscAWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch2") + ParameterIds::oscAWaveform, 1), "Waveform A", oscWaves, 0);
    ch2OscAWaveform = ch2OscAWaveformParam.get();
    layout.add(std::move(ch2OscAWaveformParam));

    auto ch2OscBWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch2") + ParameterIds::oscBWaveform, 1), "Waveform B", oscWaves, 0);
    ch2OscBWaveform = ch2OscBWaveformParam.get();
    layout.add(std::move(ch2OscBWaveformParam));

    auto ch2OscWaveformBlendParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::oscWaveformBlend, 1), "Blend", oscBlendRange, 0);
    ch2OscWaveformBlend = ch2OscWaveformBlendParam.get();
    layout.add(std::move(ch2OscWaveformBlendParam));

    auto ch3OscAWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch3") + ParameterIds::oscAWaveform, 1), "Waveform A", oscWaves, 0);
    ch3OscAWaveform = ch3OscAWaveformParam.get();
    layout.add(std::move(ch3OscAWaveformParam));

    auto ch3OscBWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch3") + ParameterIds::oscBWaveform, 1), "Waveform B", oscWaves, 0);
    ch3OscBWaveform = ch3OscBWaveformParam.get();
    layout.add(std::move(ch3OscBWaveformParam));

    auto ch3OscWaveformBlendParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::oscWaveformBlend, 1), "Blend", oscBlendRange, 0);
    ch3OscWaveformBlend = ch3OscWaveformBlendParam.get();
    layout.add(std::move(ch3OscWaveformBlendParam));

    // Frequency Hz
    auto oscFrequencyRange = juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.3f);

    auto ch1OscFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::oscFrequency, 1), "Frequency", oscFrequencyRange, 440.0f);
    ch1OscFrequency = ch1OscFrequencyParam.get();
    layout.add(std::move(ch1OscFrequencyParam));

    auto ch2OscFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::oscFrequency, 1), "Frequency", oscFrequencyRange, 440.0f);
    ch2OscFrequency = ch2OscFrequencyParam.get();
    layout.add(std::move(ch2OscFrequencyParam));

    auto ch3OscFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::oscFrequency, 1), "Frequency", oscFrequencyRange, 440.0f);
    ch3OscFrequency = ch3OscFrequencyParam.get();
    layout.add(std::move(ch3OscFrequencyParam));

    // Detune Cents
    // 1 cent: 1/100th of a semitone (a tiny pitch shift)
    // 100 cents: 1 semitone (e.g., C to C♯)
    // 200 cents: 1 whole tone (2 semitones)
    // 1,200 cents: 1 octave (12 semitones)
    auto oscDetuneRange = juce::NormalisableRange<float>(-100.0f, 100.0f, 1.0f);

    auto ch1OscDetuneCentsParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::oscDetuneCents, 1), "Detune (Cents)", oscDetuneRange, 0);
    ch1OscDetuneCents = ch1OscDetuneCentsParam.get();
    layout.add(std::move(ch1OscDetuneCentsParam));

    auto ch2OscDetuneCentsParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::oscDetuneCents, 1), "Detune (Cents)", oscDetuneRange, 0);
    ch2OscDetuneCents = ch2OscDetuneCentsParam.get();
    layout.add(std::move(ch2OscDetuneCentsParam));

    auto ch3OscDetuneCentsParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::oscDetuneCents, 1), "Detune (Cents)", oscDetuneRange, 0);
    ch3OscDetuneCents = ch3OscDetuneCentsParam.get();
    layout.add(std::move(ch3OscDetuneCentsParam));

    // Modulation
    auto lfoModDepthRange = juce::NormalisableRange<float>(0.0f, 1.0f, 0.1f);

    auto ch1LfoFreqModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::lfoFreqModDepth, 1), "LFO Freq Mod Depth", lfoModDepthRange, 0);
    ch1LfoFreqModDepth = ch1LfoFreqModDepthParam.get();
    layout.add(std::move(ch1LfoFreqModDepthParam));

    auto ch1LfoCutoffModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::lfoCutoffModDepth, 1), "LFO Cutoff Mod Depth", lfoModDepthRange, 0);
    ch1LfoCutoffModDepth = ch1LfoCutoffModDepthParam.get();
    layout.add(std::move(ch1LfoCutoffModDepthParam));

    auto ch1LfoResModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::lfoResModDepth, 1), "LFO Res Mod Depth", lfoModDepthRange, 0);
    ch1LfoResModDepth = ch1LfoResModDepthParam.get();
    layout.add(std::move(ch1LfoResModDepthParam));

    auto ch1LfoAmpModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::lfoAmpModDepth, 1), "LFO Amp Mod Depth", lfoModDepthRange, 0);
    ch1LfoAmpModDepth = ch1LfoAmpModDepthParam.get();
    layout.add(std::move(ch1LfoAmpModDepthParam));

    auto ch2LfoFreqModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::lfoFreqModDepth, 1), "LFO Freq Mod Depth", lfoModDepthRange, 0);
    ch2LfoFreqModDepth = ch2LfoFreqModDepthParam.get();
    layout.add(std::move(ch2LfoFreqModDepthParam));

    auto ch2LfoCutoffModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::lfoCutoffModDepth, 1), "LFO Cutoff Mod Depth", lfoModDepthRange, 0);
    ch2LfoCutoffModDepth = ch2LfoCutoffModDepthParam.get();
    layout.add(std::move(ch2LfoCutoffModDepthParam));

    auto ch2LfoResModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::lfoResModDepth, 1), "LFO Res Mod Depth", lfoModDepthRange, 0);
    ch2LfoResModDepth = ch2LfoResModDepthParam.get();
    layout.add(std::move(ch2LfoResModDepthParam));

    auto ch2LfoAmpModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::lfoAmpModDepth, 1), "LFO Amp Mod Depth", lfoModDepthRange, 0);
    ch2LfoAmpModDepth = ch2LfoAmpModDepthParam.get();
    layout.add(std::move(ch2LfoAmpModDepthParam));

    auto ch3LfoFreqModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::lfoFreqModDepth, 1), "LFO Freq Mod Depth", lfoModDepthRange, 0);
    ch3LfoFreqModDepth = ch3LfoFreqModDepthParam.get();
    layout.add(std::move(ch3LfoFreqModDepthParam));

    auto ch3LfoCutoffModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::lfoCutoffModDepth, 1), "LFO Cutoff Mod Depth", lfoModDepthRange, 0);
    ch3LfoCutoffModDepth = ch3LfoCutoffModDepthParam.get();
    layout.add(std::move(ch3LfoCutoffModDepthParam));

    auto ch3LfoResModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::lfoResModDepth, 1), "LFO Res Mod Depth", lfoModDepthRange, 0);
    ch3LfoResModDepth = ch3LfoResModDepthParam.get();
    layout.add(std::move(ch3LfoResModDepthParam));

    auto ch3LfoAmpModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::lfoAmpModDepth, 1), "LFO Amp Mod Depth", lfoModDepthRange, 0);
    ch3LfoAmpModDepth = ch3LfoAmpModDepthParam.get();
    layout.add(std::move(ch3LfoAmpModDepthParam));


    // FILTER
    // Range: 20Hz to 20kHz. Skew factor 0.3 provides logarithmic feel
    juce::StringArray filterTypes {"LowPass", "HighPass", "BandPass", "Notch"};
    auto cutoffRange = juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.3f);
    auto resonanceRange = juce::NormalisableRange<float>(0.0f, 1.0f, 0.1f);

    auto ch1FilterTypeParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch1") + ParameterIds::filterType, 1), "Filter", filterTypes, 0);
    ch1FilterType = ch1FilterTypeParam.get();
    layout.add(std::move(ch1FilterTypeParam));

    auto ch1FilterCutoffParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::filterCutoff, 1), "Cutoff", cutoffRange, 1000.0f);
    ch1FilterCutoff = ch1FilterCutoffParam.get();
    layout.add(std::move(ch1FilterCutoffParam));

    auto ch1FilterResonanceParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::filterResonance, 1), "Resonance", resonanceRange, 1000.0f);
    ch1FilterResonance = ch1FilterResonanceParam.get();
    layout.add(std::move(ch1FilterResonanceParam));

    auto ch2FilterTypeParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch2") + ParameterIds::filterType, 1), "Filter", filterTypes, 0);
    ch2FilterType = ch2FilterTypeParam.get();
    layout.add(std::move(ch2FilterTypeParam));

    auto ch2FilterCutoffParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::filterCutoff, 1), "Cutoff", cutoffRange, 1000.0f);
    ch2FilterCutoff = ch2FilterCutoffParam.get();
    layout.add(std::move(ch2FilterCutoffParam));

    auto ch2FilterResonanceParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::filterResonance, 1), "Resonance", resonanceRange, 1000.0f);
    ch2FilterResonance = ch2FilterResonanceParam.get();
    layout.add(std::move(ch2FilterResonanceParam));

    auto ch3FilterTypeParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID(juce::String("ch3") + ParameterIds::filterType, 1), "Filter", filterTypes, 0);
    ch3FilterType = ch3FilterTypeParam.get();
    layout.add(std::move(ch3FilterTypeParam));

    auto ch3FilterCutoffParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::filterCutoff, 1), "Cutoff", cutoffRange, 1000.0f);
    ch3FilterCutoff = ch3FilterCutoffParam.get();
    layout.add(std::move(ch3FilterCutoffParam));

    auto ch3FilterResonanceParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::filterResonance, 1), "Resonance", resonanceRange, 1000.0f);
    ch3FilterResonance = ch3FilterResonanceParam.get();
    layout.add(std::move(ch3FilterResonanceParam));

    // ADSR
    auto attackRange = juce::NormalisableRange<float>(0.0f, 1.0f, 0.1f);
    auto decayRange = juce::NormalisableRange<float>(0.0f, 1.0f, 0.1f);
    auto sustainRange = juce::NormalisableRange<float>(0.0f, 1.0f, 0.1f);
    auto releaseRange = juce::NormalisableRange<float>(0.0f, 4.0f, 0.1f);

    auto ch1AttackParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::attack, 1), "Attack", attackRange, 0.1f);
    ch1Attack = ch1AttackParam.get();
    layout.add(std::move(ch1AttackParam));

    auto ch1DecayParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::decay, 1), "Decay", decayRange, 0.1f);
    ch1Decay = ch1DecayParam.get();
    layout.add(std::move(ch1DecayParam));

    auto ch1SustainParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::sustain, 1), "Sustain", sustainRange, 0.5f);
    ch1Sustain = ch1SustainParam.get();
    layout.add(std::move(ch1SustainParam));

    auto ch1ReleaseParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::release, 1), "Release", releaseRange, 1.0f);
    ch1Release = ch1ReleaseParam.get();
    layout.add(std::move(ch1ReleaseParam));

    auto ch2AttackParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::attack, 1), "Attack", attackRange, 0.1f);
    ch2Attack = ch2AttackParam.get();
    layout.add(std::move(ch2AttackParam));

    auto ch2DecayParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::decay, 1), "Decay", decayRange, 0.1f);
    ch2Decay = ch2DecayParam.get();
    layout.add(std::move(ch2DecayParam));

    auto ch2SustainParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::sustain, 1), "Sustain", sustainRange, 0.5f);
    ch2Sustain = ch2SustainParam.get();
    layout.add(std::move(ch2SustainParam));

    auto ch2ReleaseParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::release, 1), "Release", releaseRange, 1.0f);
    ch2Release = ch2ReleaseParam.get();
    layout.add(std::move(ch2ReleaseParam));

    auto ch3AttackParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::attack, 1), "Attack", attackRange, 0.1f);
    ch3Attack = ch3AttackParam.get();
    layout.add(std::move(ch3AttackParam));

    auto ch3DecayParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::decay, 1), "Decay", decayRange, 0.1f);
    ch3Decay = ch3DecayParam.get();
    layout.add(std::move(ch3DecayParam));

    auto ch3SustainParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::sustain, 1), "Sustain", sustainRange, 0.5f);
    ch3Sustain = ch3SustainParam.get();
    layout.add(std::move(ch3SustainParam));

    auto ch3ReleaseParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::release, 1), "Release", releaseRange, 1.0f);
    ch3Release = ch3ReleaseParam.get();
    layout.add(std::move(ch3ReleaseParam));

    // GAIN
    auto gainRange = juce::NormalisableRange<float>(0.0f, 1.0f, 0.1f);

    auto ch1GainParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::gain, 1), "Gain", gainRange, 1.0f);
    ch1Gain = ch1GainParam.get();
    layout.add(std::move(ch1GainParam));

    auto ch2GainParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::gain, 1), "Gain", gainRange, 1.0f);
    ch2Gain = ch2GainParam.get();
    layout.add(std::move(ch2GainParam));

    auto ch3GainParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::gain, 1), "Gain", gainRange, 1.0f);
    ch3Gain = ch3GainParam.get();
    layout.add(std::move(ch3GainParam));

    // PAN
    auto panRange = juce::NormalisableRange<float>(-1.0f, 1.0f, 0.01f);

    auto ch1PanParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch1") + ParameterIds::pan, 1), "Pan", panRange, 0.0f);
    ch1Pan = ch1PanParam.get();
    layout.add(std::move(ch1PanParam));

    auto ch2PanParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch2") + ParameterIds::pan, 1), "Pan", panRange, 0.0f);
    ch2Pan = ch2PanParam.get();
    layout.add(std::move(ch2PanParam));

    auto ch3PanParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(juce::String("ch3") + ParameterIds::pan, 1), "Pan", panRange, 0.0f);
    ch3Pan = ch3PanParam.get();
    layout.add(std::move(ch3PanParam));

    // MASTER
    auto masterGainParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(ParameterIds::masterGain, 1), "Master Gain", gainRange, 0.5f);
    masterGain = masterGainParam.get();
    layout.add(std::move(masterGainParam));


    // Bypass switch
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("bypass", 1), "Bypass", false));

    return layout;
}
