#include "HeaderComponent.h"

HeaderComponent::HeaderComponent(Synth0nmsAudioProcessor &ap)
    : audioProcessor(ap)
{
}

void HeaderComponent::resized()
{
    // Define bounds
    auto bounds = getLocalBounds().reduced(10);

    // Setup flexbox
    juce::FlexBox fb;
    fb.flexDirection = juce::FlexBox::Direction::row;
    fb.justifyContent = juce::FlexBox::JustifyContent::spaceBetween;
    fb.alignItems = juce::FlexBox::AlignItems::center;

    // Add items
    fb.items.add(juce::FlexItem(titleLabel).withWidth(200.0f).withHeight(30.0f));
    fb.items.add(juce::FlexItem(bypassButton).withWidth(80.0f).withHeight(30.0f));

    fb.performLayout(bounds);
}

