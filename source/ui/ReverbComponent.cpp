#include "ReverbComponent.h"

#include "UiHelpers.h"

namespace
{
constexpr int kHeaderHeight = 36;
}

ReverbComponent::ReverbComponent(Synth0nmsAudioProcessor& audioProcessor)
{
    UiHelpers::configureToggleButton(m_isEnabledButton, "O");
    m_isEnabledButton.setToggleState(false, juce::dontSendNotification);
    addAndMakeVisible(m_isEnabledButton);

    UiHelpers::configureTitleLabel(m_titleLabel);
    m_titleLabel.setInterceptsMouseClicks(false, false);
    addAndMakeVisible(m_titleLabel);

    UiHelpers::configureRotarySlider(m_dryWetSlider);
    addAndMakeVisible(m_dryWetSlider);
    UiHelpers::configureLabel(m_dryWetLabel);
    addAndMakeVisible(m_dryWetLabel);

    UiHelpers::configureRotarySlider(m_sizeSlider);
    addAndMakeVisible(m_sizeSlider);
    UiHelpers::configureLabel(m_sizeLabel);
    addAndMakeVisible(m_sizeLabel);

    UiHelpers::configureRotarySlider(m_densitySlider);
    addAndMakeVisible(m_densitySlider);
    UiHelpers::configureLabel(m_densityLabel);
    addAndMakeVisible(m_densityLabel);

    UiHelpers::configureRotarySlider(m_colourSlider);
    addAndMakeVisible(m_colourSlider);
    UiHelpers::configureLabel(m_colourLabel);
    addAndMakeVisible(m_colourLabel);

    Synth0nmsState& state = audioProcessor.getState();

    m_isEnabledAttachment = state.addButtonAttachment(Synth0nmsState::ParameterIds::reverbEnabled, m_isEnabledButton);
    m_dryWetAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::reverbDryWet, m_dryWetSlider);
    m_sizeAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::reverbSize, m_sizeSlider);
    m_densityAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::reverbDensity, m_densitySlider);
    m_colourAttachment = state.addSliderAttachment(Synth0nmsState::ParameterIds::reverbColour, m_colourSlider);
}

void ReverbComponent::paint(juce::Graphics& graphics)
{
    auto bounds = getLocalBounds().toFloat();
    if (bounds.isEmpty())
        return;

    const float headerHeight = std::min(static_cast<float>(kHeaderHeight), bounds.getHeight());
    auto bodyBounds = bounds;
    bodyBounds.removeFromTop(headerHeight);

    graphics.setColour(juce::Colours::darkgrey);
    graphics.fillRoundedRectangle(bounds, UiHelpers::Layout::defaultCornerRadius);

    graphics.setColour(juce::Colours::ivory);
    graphics.fillRoundedRectangle(bodyBounds, UiHelpers::Layout::defaultCornerRadius);

    graphics.setColour(juce::Colours::darkgrey);
    graphics.drawRoundedRectangle(bounds, UiHelpers::Layout::defaultCornerRadius, 1.0f);
}

void ReverbComponent::resized()
{
    auto bounds = getLocalBounds();
    const int headerHeight = juce::jmin(kHeaderHeight, bounds.getHeight());
    auto headerBounds = bounds.removeFromTop(headerHeight);

    const int buttonPadding = juce::jmin(5, headerHeight / 4);
    const int buttonSize = juce::jmax(0, headerHeight - (buttonPadding * 2));
    m_isEnabledButton.setBounds(
        headerBounds.getX() + buttonPadding,
        headerBounds.getY() + buttonPadding,
        juce::jmin(buttonSize, headerBounds.getWidth()),
        buttonSize);

    const int titleInset = juce::jmin(buttonSize + (buttonPadding * 2), headerBounds.getWidth() / 2);
    m_titleLabel.setBounds(headerBounds.reduced(titleInset, 0));

    const int padding = juce::jmin(UiHelpers::Layout::defaultPadding,
                                   juce::jmin(bounds.getWidth() / 4, bounds.getHeight() / 4));
    auto gridBounds = bounds.reduced(padding);

    const int rowGap = juce::jmin(padding, gridBounds.getHeight());
    const int rowHeight = juce::jmax(0, (gridBounds.getHeight() - rowGap) / 2);
    auto topRow = gridBounds.removeFromTop(rowHeight);
    gridBounds.removeFromTop(rowGap);
    auto bottomRow = gridBounds.removeFromTop(rowHeight);

    const auto layoutRow = [padding](juce::Rectangle<int> rowBounds,
                                     juce::Slider& leftSlider, juce::Label& leftLabel,
                                     juce::Slider& rightSlider, juce::Label& rightLabel)
    {
        const int colGap = juce::jmin(padding, rowBounds.getWidth());
        const int colWidth = juce::jmax(0, (rowBounds.getWidth() - colGap) / 2);

        auto leftCell = rowBounds.removeFromLeft(colWidth);
        rowBounds.removeFromLeft(colGap);
        auto rightCell = rowBounds.removeFromLeft(colWidth);

        const auto layoutCell = [](juce::Rectangle<int> cell, juce::Slider& slider, juce::Label& label)
        {
            const int labelHeight = juce::jmin(24, cell.getHeight() / 3);
            const auto labelBounds = cell.removeFromBottom(labelHeight);
            label.setBounds(labelBounds);
            slider.setBounds(cell);
        };

        layoutCell(leftCell, leftSlider, leftLabel);
        layoutCell(rightCell, rightSlider, rightLabel);
    };

    layoutRow(topRow, m_dryWetSlider, m_dryWetLabel, m_sizeSlider, m_sizeLabel);
    layoutRow(bottomRow, m_densitySlider, m_densityLabel, m_colourSlider, m_colourLabel);
}
