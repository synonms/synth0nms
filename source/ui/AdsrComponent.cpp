#include "AdsrComponent.h"

#include "UiHelpers.h"

AdsrComponent::AdsrComponent(Synth0nmsAudioProcessor& audioProcessor, const juce::String& parameterPrefix)
{
    UiHelpers::configureVerticalSlider(m_attackSlider);
    addAndMakeVisible(m_attackSlider);

    UiHelpers::configureVerticalSlider(m_decaySlider);
    addAndMakeVisible(m_decaySlider);

    UiHelpers::configureVerticalSlider(m_sustainSlider);
    addAndMakeVisible(m_sustainSlider);

    UiHelpers::configureVerticalSlider(m_releaseSlider);
    addAndMakeVisible(m_releaseSlider);

    Synth0nmsState& state = audioProcessor.getState();

    m_attackAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::attack, m_attackSlider);
    m_decayAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::decay, m_decaySlider);
    m_sustainAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::sustain, m_sustainSlider);
    m_releaseAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::release, m_releaseSlider);
}

void AdsrComponent::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colours::ivory);
    graphics.setColour(juce::Colours::black);
    graphics.drawRect(getLocalBounds());
}

void AdsrComponent::resized()
{
    const int padding = 20;
    const juce::Rectangle<int> bounds = getLocalBounds().reduced(padding);
    auto headerHeight = bounds.getHeight() / 4;
    auto bodyHeight = bounds.getHeight() - headerHeight;
    auto columnWidth = bounds.getWidth() / 4;

    m_attackSlider.setBounds (bounds.getX(), bounds.getY() + headerHeight, columnWidth - padding, bodyHeight);
    m_decaySlider.setBounds (m_attackSlider.getRight() + padding, bounds.getY() + headerHeight, columnWidth - padding, bodyHeight);
    m_sustainSlider.setBounds (m_decaySlider.getRight() + padding, bounds.getY() + headerHeight, columnWidth - padding, bodyHeight);
    m_releaseSlider.setBounds (m_sustainSlider.getRight() + padding, bounds.getY() + headerHeight, columnWidth - padding, bodyHeight);
}
