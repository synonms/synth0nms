#include "AdsrComponent.h"

#include "UiHelpers.h"
#include "utilities/ComponentLayout.h"

AdsrComponent::AdsrComponent(Synth0nmsAudioProcessor& audioProcessor, const juce::String& parameterPrefix)
{
    UiHelpers::configureVerticalSlider(m_attackSlider);
    addAndMakeVisible(m_attackSlider);

    UiHelpers::configureLabel(m_attackLabel);
    addAndMakeVisible(m_attackLabel);

    UiHelpers::configureVerticalSlider(m_decaySlider);
    addAndMakeVisible(m_decaySlider);

    UiHelpers::configureLabel(m_decayLabel);
    addAndMakeVisible(m_decayLabel);

    UiHelpers::configureVerticalSlider(m_sustainSlider);
    addAndMakeVisible(m_sustainSlider);

    UiHelpers::configureLabel(m_sustainLabel);
    addAndMakeVisible(m_sustainLabel);

    UiHelpers::configureVerticalSlider(m_releaseSlider);
    addAndMakeVisible(m_releaseSlider);

    UiHelpers::configureLabel(m_releaseLabel);
    addAndMakeVisible(m_releaseLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_attackAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::attack, m_attackSlider);
    m_decayAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::decay, m_decaySlider);
    m_sustainAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::sustain, m_sustainSlider);
    m_releaseAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::release, m_releaseSlider);
}

void AdsrComponent::paint(juce::Graphics& graphics)
{
    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(getLocalBounds().toFloat(), UiHelpers::Layout::cornerRadius(), 1.0f);
}

void AdsrComponent::resized()
{
    UiHelpers::configureVerticalSlider(m_attackSlider);
    UiHelpers::configureVerticalSlider(m_decaySlider);
    UiHelpers::configureVerticalSlider(m_sustainSlider);
    UiHelpers::configureVerticalSlider(m_releaseSlider);

    const auto bounds = getLocalBounds();
    const auto layout = ComponentLayout(bounds.reduced(
        juce::jmin(UiHelpers::Layout::padding(), bounds.getWidth() / 2),
        juce::jmin(UiHelpers::Layout::padding(), bounds.getHeight() / 2)), 4);
    const auto col1Bounds = layout.getControlBlockBounds(0);
    const auto col2Bounds = layout.getControlBlockBounds(1);
    const auto col3Bounds = layout.getControlBlockBounds(2);
    const auto col4Bounds = layout.getControlBlockBounds(3);

    m_attackSlider.setBounds (col1Bounds.getBodyBounds());
    m_decaySlider.setBounds (col2Bounds.getBodyBounds());
    m_sustainSlider.setBounds (col3Bounds.getBodyBounds());
    m_releaseSlider.setBounds (col4Bounds.getBodyBounds());

    m_attackLabel.setBounds(col1Bounds.getLabelBounds());
    m_decayLabel.setBounds(col2Bounds.getLabelBounds());
    m_sustainLabel.setBounds(col3Bounds.getLabelBounds());
    m_releaseLabel.setBounds(col4Bounds.getLabelBounds());
}
