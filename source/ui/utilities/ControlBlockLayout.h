#pragma once

#include <juce_graphics/juce_graphics.h>

#include "../Synth0nmsLookAndFeel.h"

class ControlBlockLayout
{
public:
    ControlBlockLayout(const juce::Rectangle<int>& bounds)
        : m_bounds(bounds)
    {
    }

    [[nodiscard]] juce::Rectangle<int> getBounds() const
    {
        return m_bounds;
    }

    [[nodiscard]] juce::Rectangle<int> getHeaderBounds() const
    {
        auto bounds = getUsableBounds();
        return bounds.removeFromTop(Synth0nmsLookAndFeel::Layout::headerHeight());
    }

    /*
     * Get body bounds including label block.
     */
    [[nodiscard]] juce::Rectangle<int> getFullBodyBounds() const
    {
        auto bounds = getBoundsBetweenHeaderAndFooter();
        const auto availablePadding = juce::jmax(0, bounds.getHeight() - Synth0nmsLookAndFeel::Layout::labelHeight());
        bounds.removeFromTop(juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), availablePadding));
        bounds.removeFromBottom(juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), availablePadding));
        return bounds;
    }

    [[nodiscard]] juce::Rectangle<int> getBodyBounds() const
    {
        auto bounds = getBoundsBetweenHeaderAndFooter();
        bounds.removeFromBottom(Synth0nmsLookAndFeel::Layout::labelHeight());
        bounds.removeFromBottom(Synth0nmsLookAndFeel::Layout::padding());
        bounds.removeFromTop(Synth0nmsLookAndFeel::Layout::padding());
        return bounds;
    }

    [[nodiscard]] juce::Rectangle<int> getLabelBounds() const
    {
        auto bounds = getBoundsBetweenHeaderAndFooter();
        return bounds.removeFromBottom(Synth0nmsLookAndFeel::Layout::labelHeight());
    }

    [[nodiscard]] juce::Rectangle<int> getFooterBounds() const
    {
        auto bounds = getUsableBounds();
        bounds.removeFromTop(Synth0nmsLookAndFeel::Layout::headerHeight());
        return bounds.removeFromBottom(Synth0nmsLookAndFeel::Layout::footerHeight());
    }

    [[nodiscard]] juce::Rectangle<int> getLfoModFooterBounds() const
    {
        auto bounds = getFooterBounds();
        bounds.translate(0, Synth0nmsLookAndFeel::Layout::padding());
        return bounds;
    }

private:
    [[nodiscard]] juce::Rectangle<int> getUsableBounds() const
    {
        return m_bounds.withSize(juce::jmax(0, m_bounds.getWidth()), juce::jmax(0, m_bounds.getHeight()));
    }

    [[nodiscard]] juce::Rectangle<int> getBoundsBetweenHeaderAndFooter() const
    {
        auto bounds = getUsableBounds();
        bounds.removeFromTop(Synth0nmsLookAndFeel::Layout::headerHeight());
        bounds.removeFromBottom(Synth0nmsLookAndFeel::Layout::footerHeight());
        return bounds;
    }

    const juce::Rectangle<int> m_bounds;
};
