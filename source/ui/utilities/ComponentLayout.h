#pragma once

#include <juce_graphics/juce_graphics.h>

#include "ControlBlockLayout.h"
#include "../Synth0nmsLookAndFeel.h"

class ComponentLayout
{
public:
    ComponentLayout(const juce::Rectangle<int>& bounds, const int numColumns)
        : m_bounds(bounds), m_numColumns(numColumns)
    {
        jassert(numColumns > 0);
    }

    [[nodiscard]] ControlBlockLayout getControlBlockBounds(const int columnIndex) const
    {
        if (m_numColumns <= 0 || columnIndex < 0 || columnIndex >= m_numColumns)
        {
            juce::Logger::writeToLog("ComponentLayout: invalid column index " + juce::String(columnIndex)
                                     + " for column count " + juce::String(m_numColumns));
            jassertfalse;
            return { juce::Rectangle<int>() };
        }

        const int width = juce::jmax(0, m_bounds.getWidth());
        const int padding = m_numColumns > 1
            ? juce::jmin(Synth0nmsLookAndFeel::Layout::padding(), width / (m_numColumns - 1))
            : 0;
        const int columnWidth = (width - padding * (m_numColumns - 1)) / m_numColumns;

        return {
            juce::Rectangle<int>(
                m_bounds.getX() + (columnIndex * (columnWidth + padding)),
                m_bounds.getY(),
                columnWidth,
                juce::jmax(0, m_bounds.getHeight())
            )
        };
    }

private:
    const juce::Rectangle<int> m_bounds;
    const int m_numColumns;
};
