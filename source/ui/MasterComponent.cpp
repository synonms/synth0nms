#include "MasterComponent.h"

#include "BinaryData.h"
#include "UiHelpers.h"
#include "utilities/ComponentLayout.h"

MasterComponent::MasterComponent(Synth0nmsAudioProcessor& audioProcessor)
    : m_meterComponent(audioProcessor)
{
    UiHelpers::configureTitleLabel(m_titleLabel);
    addAndMakeVisible(m_titleLabel);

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
    const auto bounds = getLocalBounds().toFloat();
    auto bodyBounds = bounds;
    bodyBounds.removeFromTop(UiHelpers::Layout::defaultChromeThickness);

    graphics.fillAll(juce::Colours::darkgrey);

    graphics.setColour(juce::Colours::ivory);
    graphics.fillRoundedRectangle(bodyBounds, UiHelpers::Layout::defaultCornerRadius);

    graphics.setColour(juce::Colours::darkgrey.darker());
    graphics.drawRoundedRectangle(bounds, UiHelpers::Layout::defaultCornerRadius, 4.0f);

    const auto columnWidth = bounds.getWidth() / 3;

    const auto rosetteImage = juce::ImageCache::getFromMemory(BinaryData::candidaterosette_charcoal_png, BinaryData::candidaterosette_charcoal_pngSize);
    graphics.drawImage(rosetteImage, juce::Rectangle<float>(columnWidth * 3, 0, columnWidth, bounds.getHeight()));
}

void MasterComponent::resized()
{
    /*
    ------------------------
    |          | ^ ^ |
    |    []    | | | | (  )
    |    ()    | | | |  ||
    |   GAIN   | v v |  ||
    |xxxxxxxxxx| L R |   w
    -------------------------
    */

    const auto bounds = getLocalBounds();
    auto titleBounds = bounds;
    titleBounds.removeFromBottom(bounds.getHeight() - UiHelpers::Layout::defaultChromeThickness);
    auto bodyBounds = bounds;
    bodyBounds.removeFromTop(UiHelpers::Layout::defaultChromeThickness);

    const auto layout = ComponentLayout(bodyBounds.reduced(
        juce::jmin(UiHelpers::Layout::defaultPadding, bodyBounds.getWidth() / 2),
        juce::jmin(UiHelpers::Layout::defaultPadding, bodyBounds.getHeight() / 2)), 3);
    const auto col1Bounds = layout.getControlBlockBounds(0);
    const auto col2Bounds = layout.getControlBlockBounds(1);

    m_gainSlider.setBounds(col1Bounds.getBodyBounds());
    m_gainLabel.setBounds(col1Bounds.getLabelBounds());

    m_titleLabel.setBounds(titleBounds);

    m_meterComponent.setBounds(col2Bounds.getBounds());
}
