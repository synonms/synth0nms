#include "MasterComponent.h"

#include "BinaryData.h"
#include "UiHelpers.h"

MasterComponent::MasterComponent(Synth0nmsAudioProcessor& audioProcessor)
    : m_reverbComponent(audioProcessor)
    , m_meterComponent(audioProcessor)
{
    UiHelpers::configureTitleLabel(m_titleLabel);
    addAndMakeVisible(m_titleLabel);

    addAndMakeVisible(m_reverbComponent);

    UiHelpers::configureVerticalSlider(m_gainSlider);
    addAndMakeVisible(m_gainSlider);

    UiHelpers::configureLabel(m_gainLabel);
    addAndMakeVisible(m_gainLabel);

    addAndMakeVisible(m_meterComponent);

    Synth0nmsState& state = audioProcessor.getState();

    m_masterGainAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::masterGain, m_gainSlider);
}

void MasterComponent::paint(juce::Graphics& graphics)
{
    auto bounds = getLocalBounds().toFloat();
    const auto bodyBounds = bounds.removeFromBottom(bounds.getHeight() - UiHelpers::Layout::defaultChromeThickness);

    graphics.setColour(juce::Colours::darkgrey);
    graphics.fillRoundedRectangle(bounds, UiHelpers::Layout::defaultCornerRadius);

    graphics.setColour(juce::Colours::ivory);
    graphics.fillRoundedRectangle(bodyBounds, UiHelpers::Layout::defaultCornerRadius);

    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(bounds, UiHelpers::Layout::defaultCornerRadius, 1.0);

    const auto rosetteImage = juce::ImageCache::getFromMemory(BinaryData::candidaterosette_charcoal_png, BinaryData::candidaterosette_charcoal_pngSize);
    graphics.drawImage(rosetteImage, juce::Rectangle<float>(0, 0));
}

void MasterComponent::resized()
{
    auto bounds = getLocalBounds();
    const int chromeHeight = juce::jmin(UiHelpers::Layout::defaultChromeThickness, bounds.getHeight());
    const auto bodyBounds = bounds.removeFromBottom(bounds.getHeight() - chromeHeight);

    m_titleLabel.setBounds(bounds.getX(), bounds.getY(), bounds.getWidth(), chromeHeight);

    const int padding = UiHelpers::Layout::defaultPadding;
    auto contentBounds = bodyBounds.reduced(
        juce::jmin(padding, bodyBounds.getWidth() / 2),
        juce::jmin(padding, bodyBounds.getHeight() / 2));

    const int reverbHeight = juce::roundToInt(static_cast<float>(contentBounds.getHeight()) * 0.45f);
    m_reverbComponent.setBounds(contentBounds.removeFromTop(reverbHeight));

    contentBounds.removeFromTop(juce::jmin(padding, contentBounds.getHeight()));

    const int meterWidth = juce::jmin(UiHelpers::Controls::defaultMeterThickness, contentBounds.getWidth());
    m_meterComponent.setBounds(contentBounds.removeFromRight(meterWidth));

    contentBounds.removeFromRight(juce::jmin(padding, contentBounds.getWidth()));

    const int gainColumnWidth = juce::jmin(UiHelpers::Controls::defaultLinearSliderTextBoxWidth, contentBounds.getWidth());
    auto gainColumn = contentBounds.removeFromLeft(gainColumnWidth);
    const int labelHeight = juce::jmin(UiHelpers::Layout::defaultLabelHeight, gainColumn.getHeight());
    const auto gainLabelBounds = gainColumn.removeFromBottom(labelHeight);
    gainColumn.removeFromBottom(juce::jmin(padding, gainColumn.getHeight()));

    m_gainSlider.setBounds(gainColumn);
    m_gainLabel.setBounds(gainLabelBounds);
}
