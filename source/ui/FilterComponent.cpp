#include "FilterComponent.h"

#include "UiHelpers.h"

FilterComponent::FilterComponent(Synth0nmsAudioProcessor& audioProcessor, const std::string& parameterPrefix)
{
    juce::StringArray filterTypes { "None", "LowPass", "HighPass", "BandPass", "Notch" };
    m_filterTypeComboBox.addItemList(filterTypes, 1);
    addAndMakeVisible(m_filterTypeComboBox);

    UiHelpers::configureRotarySlider(m_cutoffSlider);
    addAndMakeVisible(m_cutoffSlider);

    UiHelpers::configureLabel(m_cutoffLabel);
    addAndMakeVisible(m_cutoffLabel);

    UiHelpers::configureRotarySlider(m_lfoCutoffModSlider);
    addAndMakeVisible(m_lfoCutoffModSlider);

    UiHelpers::configureLabel(m_lfoCutoffModLabel);
    addAndMakeVisible(m_lfoCutoffModLabel);

    UiHelpers::configureRotarySlider(m_resonanceSlider);
    addAndMakeVisible(m_resonanceSlider);

    UiHelpers::configureLabel(m_resonanceLabel);
    addAndMakeVisible(m_resonanceLabel);

    UiHelpers::configureRotarySlider(m_lfoResModSlider);
    addAndMakeVisible(m_lfoResModSlider);

    UiHelpers::configureLabel(m_lfoResModLabel);
    addAndMakeVisible(m_lfoResModLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_filterTypeAttachment = state.addComboBoxAttachment(parameterPrefix + Synth0nmsState::ParameterIds::filterType, m_filterTypeComboBox);
    m_cutoffAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::filterCutoff, m_cutoffSlider);
    m_resonanceAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::filterResonance, m_resonanceSlider);
    m_lfoCutoffModAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoCutoffModDepth, m_lfoCutoffModSlider);
    m_lfoResonanceModAttachment = state.addSliderAttachment(parameterPrefix + Synth0nmsState::ParameterIds::lfoResModDepth, m_lfoResModSlider);
}

void FilterComponent::paint(juce::Graphics& graphics)
{
    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(getLocalBounds().toFloat(), UiHelpers::Layout::defaultCornerRadius, 1.0);
}

void FilterComponent::resized()
{
    /*
    -----------------------------
    |   TYPE                    |
    |    []   | []  | []  | []  |
    |    ()   | ()  | ()  | ()  |
    |  CUTOFF | LFO | RES | LFO |
    -----------------------------
    */

    const auto bounds = getLocalBounds().reduced(UiHelpers::Layout::defaultPadding);
    const auto columnWidth = bounds.getWidth() / 4;
    const auto comboBoxWidth = (columnWidth * 2) - (UiHelpers::Layout::defaultPadding * 2);
    const auto labelY = bounds.getHeight() - UiHelpers::Layout::defaultFooterHeight;
    const auto cutoffCenterX = bounds.getX() + (columnWidth / 2);
    const auto lfoCutoffCenterX = cutoffCenterX + columnWidth;
    const auto resonanceCenterX = lfoCutoffCenterX + columnWidth;
    const auto lfoResonanceCenterX = resonanceCenterX + columnWidth;

    m_filterTypeComboBox.setBounds(UiHelpers::Layout::defaultPadding, UiHelpers::Layout::defaultPadding, comboBoxWidth, UiHelpers::Controls::defaultComboBoxHeight);

    m_cutoffSlider.setBounds(cutoffCenterX - UiHelpers::Controls::defaultRotarySliderOffsetX, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultRotarySliderWidth, UiHelpers::Controls::defaultRotarySliderHeight);
    m_lfoCutoffModSlider.setBounds(lfoCutoffCenterX - UiHelpers::Controls::defaultRotarySliderOffsetX, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultRotarySliderWidth, UiHelpers::Controls::defaultRotarySliderHeight);
    m_resonanceSlider.setBounds(resonanceCenterX - UiHelpers::Controls::defaultRotarySliderOffsetX, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultRotarySliderWidth, UiHelpers::Controls::defaultRotarySliderHeight);
    m_lfoResModSlider.setBounds(lfoResonanceCenterX - UiHelpers::Controls::defaultRotarySliderOffsetX, UiHelpers::Layout::defaultBodyControlsY, UiHelpers::Controls::defaultRotarySliderWidth, UiHelpers::Controls::defaultRotarySliderHeight);

    m_cutoffLabel.setBounds(bounds.getX(), labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
    m_lfoCutoffModLabel.setBounds(columnWidth, labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
    m_resonanceLabel.setBounds(columnWidth * 2, labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
    m_lfoResModLabel.setBounds(columnWidth * 3, labelY, columnWidth, UiHelpers::Layout::defaultFooterHeight);
}
