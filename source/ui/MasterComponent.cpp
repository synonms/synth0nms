#include "MasterComponent.h"

#include "BinaryData.h"
#include "UiHelpers.h"
#include "utilities/ComponentLayout.h"

MasterComponent::MasterComponent(Synth0nmsAudioProcessor& audioProcessor)
    : m_meterComponent(audioProcessor)
{
    UiHelpers::configureTitleLabel(m_titleLabel);
    addAndMakeVisible(m_titleLabel);

    UiHelpers::configureHorizontalSlider(m_gainSlider, false);
    addAndMakeVisible(m_gainSlider);

    UiHelpers::configureLabel(m_gainLabel);
    addAndMakeVisible(m_gainLabel);

    UiHelpers::configureLabel(m_leftMeterLabel);
    addAndMakeVisible(m_leftMeterLabel);
    UiHelpers::configureLabel(m_rightMeterLabel);
    addAndMakeVisible(m_rightMeterLabel);

    addAndMakeVisible(m_meterComponent);

    Synth0nmsState& state = audioProcessor.getState();

    m_masterGainAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::masterGain, m_gainSlider);
}

void MasterComponent::paint(juce::Graphics& graphics)
{
    const auto bounds = getLocalBounds().toFloat();
    auto bodyBounds = bounds;
    bodyBounds.removeFromTop(static_cast<float>(UiHelpers::Layout::chromeThickness()));

    graphics.fillAll(juce::Colours::darkgrey);

    graphics.setColour(juce::Colours::ivory);
    graphics.fillRoundedRectangle(bodyBounds, UiHelpers::Layout::cornerRadius());

    graphics.setColour(juce::Colours::darkgrey.darker());
    graphics.drawRoundedRectangle(bounds, UiHelpers::Layout::cornerRadius(), 4.0f);

    const auto columnWidth = bounds.getWidth() / 3;

    const auto rosetteImage = juce::ImageCache::getFromMemory(BinaryData::candidaterosette_charcoal_png, BinaryData::candidaterosette_charcoal_pngSize);
    graphics.drawImage(rosetteImage, juce::Rectangle<float>(columnWidth * 3, 0, columnWidth, bounds.getHeight()));
}

void MasterComponent::resized()
{
    /*
    --------------------
    | GAIN <---------> |
    | L    <---------> |
    | R    <---------> |
    --------------------
    */

    const auto bounds = getLocalBounds();
    auto titleBounds = bounds;
    titleBounds.removeFromBottom(bounds.getHeight() - UiHelpers::Layout::chromeThickness());
    auto bodyBounds = bounds;
    bodyBounds.removeFromTop(UiHelpers::Layout::chromeThickness());
    auto labelBounds = bodyBounds.removeFromLeft(bodyBounds.getWidth() / 3);
    const auto rowHeight = bodyBounds.getHeight() / 3;

    m_titleLabel.setBounds(titleBounds);

    m_gainLabel.setBounds(labelBounds.getX(), labelBounds.getY(), labelBounds.getWidth(), rowHeight);
    m_leftMeterLabel.setBounds(labelBounds.getX(), labelBounds.getY() + rowHeight, labelBounds.getWidth(), rowHeight);
    m_rightMeterLabel.setBounds(labelBounds.getX(), labelBounds.getY() + rowHeight * 2, labelBounds.getWidth(), rowHeight);

    m_gainSlider.setBounds(bodyBounds.getX(), bodyBounds.getY(), bodyBounds.getWidth(), rowHeight);
    m_meterComponent.setBounds(bodyBounds.getX(), bodyBounds.getY() + rowHeight, bodyBounds.getWidth(), rowHeight * 2);
}
