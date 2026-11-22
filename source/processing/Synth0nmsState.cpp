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
    auto ch1IsEnabledParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch1" + ParameterIds::isEnabled, 1), "Is Enabled", true);
    ch1IsEnabled = ch1IsEnabledParam.get();
    layout.add(std::move(ch1IsEnabledParam));

    auto ch2IsEnabledParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch2" + ParameterIds::isEnabled, 1), "Is Enabled", false);
    ch2IsEnabled = ch2IsEnabledParam.get();
    layout.add(std::move(ch2IsEnabledParam));

    auto ch3IsEnabledParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch3" + ParameterIds::isEnabled, 1), "Is Enabled", false);
    ch3IsEnabled = ch3IsEnabledParam.get();
    layout.add(std::move(ch3IsEnabledParam));

    // Is frequency driven by input (keyboard) - NOTE: This should disable FREQ slider
    auto ch1HasKeyboardParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch1" + ParameterIds::hasKeyboard, 1), "Has Keyboard", true);
    ch1HasKeyboard = ch1HasKeyboardParam.get();
    layout.add(std::move(ch1HasKeyboardParam));

    auto ch2HasKeyboardParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch2" + ParameterIds::hasKeyboard, 1), "Has Keyboard", true);
    ch2HasKeyboard = ch2HasKeyboardParam.get();
    layout.add(std::move(ch2HasKeyboardParam));

    auto ch3HasKeyboardParam = std::make_unique<juce::AudioParameterBool>(juce::ParameterID("ch3" + ParameterIds::hasKeyboard, 1), "Has Keyboard", true);
    ch3HasKeyboard = ch3HasKeyboardParam.get();
    layout.add(std::move(ch3HasKeyboardParam));

    // LFO
    // Maps 0, 1, 2 to Sine, Saw, Square
    juce::StringArray lfoWaves {"Sine", "Sawtooth", "Square", "Triangle"};
    auto lfoFrequencyRange = juce::NormalisableRange<float>(0.0f, 220.0f, 1.0f, 0.3f);

    auto ch1LfoWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch1" + ParameterIds::lfoWaveform, 1), "LFO Waveform", lfoWaves, 0);
    ch1LfoWaveform = ch1LfoWaveformParam.get();
    layout.add(std::move(ch1LfoWaveformParam));

    auto ch1LfoFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch1" + ParameterIds::lfoFrequency, 1), "LFO Frequency", lfoFrequencyRange, 20.0f);
    ch1LfoFrequency = ch1LfoFrequencyParam.get();
    layout.add(std::move(ch1LfoFrequencyParam));

    auto ch2LfoWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch2" + ParameterIds::lfoWaveform, 1), "LFO Waveform", lfoWaves, 0);
    ch2LfoWaveform = ch2LfoWaveformParam.get();
    layout.add(std::move(ch2LfoWaveformParam));

    auto ch2LfoFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch2" + ParameterIds::lfoFrequency, 1), "LFO Frequency", lfoFrequencyRange, 20.0f);
    ch2LfoFrequency = ch2LfoFrequencyParam.get();
    layout.add(std::move(ch2LfoFrequencyParam));

    auto ch3LfoWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch3" + ParameterIds::lfoWaveform, 1), "LFO Waveform", lfoWaves, 0);
    ch3LfoWaveform = ch3LfoWaveformParam.get();
    layout.add(std::move(ch3LfoWaveformParam));

    auto ch3LfoFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch3" + ParameterIds::lfoFrequency, 1), "LFO Frequency", lfoFrequencyRange, 20.0f);
    ch3LfoFrequency = ch3LfoFrequencyParam.get();
    layout.add(std::move(ch3LfoFrequencyParam));


    // OSCILLATOR
    // Maps 0, 1, 2 to Sine, Saw, Square
    juce::StringArray oscWaves {"Sine", "Sawtooth", "Square", "Triangle"};
    auto oscBlendRange = juce::NormalisableRange<float>(0.0f, 1.0f, 0.1f);

    auto ch1OscAWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch1" + ParameterIds::oscAWaveform, 1), "Waveform A", oscWaves, 0);
    ch1OscAWaveform = ch1OscAWaveformParam.get();
    layout.add(std::move(ch1OscAWaveformParam));

    auto ch1OscBWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch1" + ParameterIds::oscBWaveform, 1), "Waveform B", oscWaves, 0);
    ch1OscBWaveform = ch1OscBWaveformParam.get();
    layout.add(std::move(ch1OscBWaveformParam));

    auto ch1OscWaveformBlendParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch1" + ParameterIds::oscWaveformBlend, 1), "Blend", oscBlendRange, 0);
    ch1OscWaveformBlend = ch1OscWaveformBlendParam.get();
    layout.add(std::move(ch1OscWaveformBlendParam));

    auto ch2OscAWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch2" + ParameterIds::oscAWaveform, 1), "Waveform A", oscWaves, 0);
    ch2OscAWaveform = ch2OscAWaveformParam.get();
    layout.add(std::move(ch2OscAWaveformParam));

    auto ch2OscBWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch2" + ParameterIds::oscBWaveform, 1), "Waveform B", oscWaves, 0);
    ch2OscBWaveform = ch2OscBWaveformParam.get();
    layout.add(std::move(ch2OscBWaveformParam));

    auto ch2OscWaveformBlendParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch2" + ParameterIds::oscWaveformBlend, 1), "Blend", oscBlendRange, 0);
    ch2OscWaveformBlend = ch2OscWaveformBlendParam.get();
    layout.add(std::move(ch2OscWaveformBlendParam));

    auto ch3OscAWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch3" + ParameterIds::oscAWaveform, 1), "Waveform A", oscWaves, 0);
    ch3OscAWaveform = ch3OscAWaveformParam.get();
    layout.add(std::move(ch3OscAWaveformParam));

    auto ch3OscBWaveformParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch3" + ParameterIds::oscBWaveform, 1), "Waveform B", oscWaves, 0);
    ch3OscBWaveform = ch3OscBWaveformParam.get();
    layout.add(std::move(ch3OscBWaveformParam));

    auto ch3OscWaveformBlendParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch3" + ParameterIds::oscWaveformBlend, 1), "Blend", oscBlendRange, 0);
    ch3OscWaveformBlend = ch3OscWaveformBlendParam.get();
    layout.add(std::move(ch3OscWaveformBlendParam));

    // Frequency Hz
    auto oscFrequencyRange = juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.3f);

    auto ch1OscFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch1" + ParameterIds::oscFrequency, 1), "Frequency", oscFrequencyRange, 440.0f);
    ch1OscFrequency = ch1OscFrequencyParam.get();
    layout.add(std::move(ch1OscFrequencyParam));

    auto ch2OscFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch2" + ParameterIds::oscFrequency, 1), "Frequency", oscFrequencyRange, 440.0f);
    ch2OscFrequency = ch2OscFrequencyParam.get();
    layout.add(std::move(ch2OscFrequencyParam));

    auto ch3OscFrequencyParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch3" + ParameterIds::oscFrequency, 1), "Frequency", oscFrequencyRange, 440.0f);
    ch3OscFrequency = ch3OscFrequencyParam.get();
    layout.add(std::move(ch3OscFrequencyParam));

    // Detune Cents
    // 1 cent: 1/100th of a semitone (a tiny pitch shift)
    // 100 cents: 1 semitone (e.g., C to C♯)
    // 200 cents: 1 whole tone (2 semitones)
    // 1,200 cents: 1 octave (12 semitones)
    auto oscDetuneRange = juce::NormalisableRange<float>(-100.0f, 100.0f, 1.0f, 0.3f);

    auto ch1OscDetuneCentsParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch1" + ParameterIds::oscDetuneCents, 1), "Detune (Cents)", oscDetuneRange, 0);
    ch1OscDetuneCents = ch1OscDetuneCentsParam.get();
    layout.add(std::move(ch1OscDetuneCentsParam));

    auto ch2OscDetuneCentsParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch2" + ParameterIds::oscDetuneCents, 1), "Detune (Cents)", oscDetuneRange, 0);
    ch2OscDetuneCents = ch2OscDetuneCentsParam.get();
    layout.add(std::move(ch2OscDetuneCentsParam));

    auto ch3OscDetuneCentsParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch3" + ParameterIds::oscDetuneCents, 1), "Detune (Cents)", oscDetuneRange, 0);
    ch3OscDetuneCents = ch3OscDetuneCentsParam.get();
    layout.add(std::move(ch3OscDetuneCentsParam));

    // Modulation
    auto oscModDepthRange = juce::NormalisableRange<float>(0.0f, 1.0f, 0.1f);

    auto ch1OscLfoModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch1" + ParameterIds::oscLfoModDepth, 1), "LFO Mod Depth", oscModDepthRange, 0);
    ch1OscLfoModDepth = ch1OscLfoModDepthParam.get();
    layout.add(std::move(ch1OscLfoModDepthParam));

    auto ch1OscAdsrModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch1" + ParameterIds::oscAdsrModDepth, 1), "ADSR Mod Depth", oscModDepthRange, 0);
    ch1OscAdsrModDepth = ch1OscAdsrModDepthParam.get();
    layout.add(std::move(ch1OscAdsrModDepthParam));

    auto ch2OscLfoModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch2" + ParameterIds::oscLfoModDepth, 1), "LFO Mod Depth", oscModDepthRange, 0);
    ch2OscLfoModDepth = ch2OscLfoModDepthParam.get();
    layout.add(std::move(ch2OscLfoModDepthParam));

    auto ch2OscAdsrModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch2" + ParameterIds::oscAdsrModDepth, 1), "ADSR Mod Depth", oscModDepthRange, 0);
    ch2OscAdsrModDepth = ch2OscAdsrModDepthParam.get();
    layout.add(std::move(ch2OscAdsrModDepthParam));

    auto ch3OscLfoModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch3" + ParameterIds::oscLfoModDepth, 1), "LFO Mod Depth", oscModDepthRange, 0);
    ch3OscLfoModDepth = ch3OscLfoModDepthParam.get();
    layout.add(std::move(ch3OscLfoModDepthParam));

    auto ch3OscAdsrModDepthParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch3" + ParameterIds::oscAdsrModDepth, 1), "ADSR Mod Depth", oscModDepthRange, 0);
    ch3OscAdsrModDepth = ch3OscAdsrModDepthParam.get();
    layout.add(std::move(ch3OscAdsrModDepthParam));


    // FILTER
    // Range: 20Hz to 20kHz. Skew factor 0.3 provides logarithmic feel
    juce::StringArray filterTypes {"LowPass", "HighPass", "BandPass", "Notch"};
    auto cutoffRange = juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.3f);
    auto resonanceRange = juce::NormalisableRange<float>(0.0f, 1.0f, 0.1f);

    auto ch1FilterTypeParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch1" + ParameterIds::filterType, 1), "Filter", filterTypes, 0);
    ch1FilterType = ch1FilterTypeParam.get();
    layout.add(std::move(ch1FilterTypeParam));

    auto ch1FilterCutoffParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch1" + ParameterIds::filterCutoff, 1), "Cutoff", cutoffRange, 1000.0f);
    ch1FilterCutoff = ch1FilterCutoffParam.get();
    layout.add(std::move(ch1FilterCutoffParam));

    auto ch1FilterResonanceParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch1" + ParameterIds::filterResonance, 1), "Resonance", resonanceRange, 1000.0f);
    ch1FilterResonance = ch1FilterResonanceParam.get();
    layout.add(std::move(ch1FilterResonanceParam));

    auto ch2FilterTypeParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch2" + ParameterIds::filterType, 1), "Filter", filterTypes, 0);
    ch2FilterType = ch2FilterTypeParam.get();
    layout.add(std::move(ch2FilterTypeParam));

    auto ch2FilterCutoffParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch2" + ParameterIds::filterCutoff, 1), "Cutoff", cutoffRange, 1000.0f);
    ch2FilterCutoff = ch2FilterCutoffParam.get();
    layout.add(std::move(ch2FilterCutoffParam));

    auto ch2FilterResonanceParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch2" + ParameterIds::filterResonance, 1), "Resonance", resonanceRange, 1000.0f);
    ch2FilterResonance = ch2FilterResonanceParam.get();
    layout.add(std::move(ch2FilterResonanceParam));

    auto ch3FilterTypeParam = std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("ch3" + ParameterIds::filterType, 1), "Filter", filterTypes, 0);
    ch3FilterType = ch3FilterTypeParam.get();
    layout.add(std::move(ch3FilterTypeParam));

    auto ch3FilterCutoffParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch3" + ParameterIds::filterCutoff, 1), "Cutoff", cutoffRange, 1000.0f);
    ch3FilterCutoff = ch3FilterCutoffParam.get();
    layout.add(std::move(ch3FilterCutoffParam));

    auto ch3FilterResonanceParam = std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("ch3" + ParameterIds::filterResonance, 1), "Resonance", resonanceRange, 1000.0f);
    ch3FilterResonance = ch3FilterResonanceParam.get();
    layout.add(std::move(ch3FilterResonanceParam));


    // Bypass switch
    layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("bypass", 1), "Bypass", false));

    return layout;
}
