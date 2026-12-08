#include "ui/utilities/ComponentLayout.h"

#include <cstdlib>
#include <iostream>

namespace
{
void require(const bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

ComponentLayout makeLayout()
{
    return { juce::Rectangle<int>(10, 20, 320, 200), 3 };
}

void checkColumns()
{
    const auto layout = makeLayout();
    const auto first = layout.getControlBlockBounds(0);
    const auto second = layout.getControlBlockBounds(1);
    const auto third = layout.getControlBlockBounds(2);
    require(first.getHeaderBounds() == juce::Rectangle<int>(10, 20, 100, 30), "First column bounds");
    require(second.getHeaderBounds() == juce::Rectangle<int>(120, 20, 100, 30), "Second column bounds");
    require(third.getHeaderBounds() == juce::Rectangle<int>(230, 20, 100, 30), "Third column bounds");
    require(first.getBodyBounds() == juce::Rectangle<int>(10, 60, 100, 90), "Body bounds");
    require(first.getFullBodyBounds() == juce::Rectangle<int>(10, 60, 100, 130), "Full body bounds");
    require(first.getLabelBounds() == juce::Rectangle<int>(10, 160, 100, 30), "Label bounds");
    require(first.getFooterBounds() == juce::Rectangle<int>(10, 190, 100, 30), "Footer bounds");

    const ControlBlockLayout temporaryBounds(juce::Rectangle<int>(3, 4, 50, 150));
    require(temporaryBounds.getHeaderBounds() == juce::Rectangle<int>(3, 4, 50, 30),
            "Control block must own temporary bounds");
}

void checkSmallBounds()
{
    for (int width = 0; width <= 30; ++width)
    {
        for (int height = 0; height <= 150; ++height)
        {
            const juce::Rectangle<int> outer(10, 20, width, height);
            const ComponentLayout layout(outer, 3);
            int previousRight = outer.getX();
            for (int column = 0; column < 3; ++column)
            {
                const auto block = layout.getControlBlockBounds(column);
                const auto header = block.getHeaderBounds();
                const auto body = block.getBodyBounds();
                const auto fullBody = block.getFullBodyBounds();
                const auto label = block.getLabelBounds();
                const auto footer = block.getFooterBounds();

                require(header.getX() >= previousRight && header.getRight() <= outer.getRight(),
                        "Columns must remain ordered and within their parent");
                previousRight = header.getRight();
                for (const auto& slice : { header, body, fullBody, label, footer })
                    require(slice.getWidth() >= 0 && slice.getHeight() >= 0
                                && slice.getY() >= outer.getY() && slice.getBottom() <= outer.getBottom(),
                            "Slices must remain within their parent and have non-negative dimensions");
                require(header.getBottom() <= body.getY() && body.getBottom() <= label.getY()
                            && label.getBottom() <= footer.getY(),
                        "Control slices must not overlap");
                require(fullBody.getY() <= label.getY() && fullBody.getBottom() >= label.getBottom(),
                        "Full body must include the label");
            }
        }
    }
}

void checkInvalidColumns()
{
#if ! JUCE_ASSERTIONS_ENABLED
    const juce::Rectangle<int> bounds(10, 20, 100, 100);
    require(ComponentLayout(bounds, 0).getControlBlockBounds(0).getHeaderBounds().isEmpty(),
            "Zero columns must not divide by zero");
    require(ComponentLayout(bounds, -1).getControlBlockBounds(0).getHeaderBounds().isEmpty(),
            "Negative column counts must be rejected");
    const ComponentLayout layout(bounds, 3);
    require(layout.getControlBlockBounds(-1).getHeaderBounds().isEmpty(), "Negative column index must be rejected");
    require(layout.getControlBlockBounds(3).getHeaderBounds().isEmpty(), "Out-of-range column index must be rejected");
#endif
}

void checkScaling()
{
    Synth0nmsLookAndFeel::Window::setSize(
        Synth0nmsLookAndFeel::Window::defaultWidth / 2,
        (Synth0nmsLookAndFeel::Window::defaultHeight * 3) / 4);

    require(Synth0nmsLookAndFeel::Window::getHorizontalScale() == 0.5f, "Horizontal window scale");
    require(Synth0nmsLookAndFeel::Window::getVerticalScale() == 0.75f, "Vertical window scale");
    require(Synth0nmsLookAndFeel::Layout::padding() == 5, "Padding uses the limiting window scale");
    require(Synth0nmsLookAndFeel::Layout::headerHeight() == 22, "Vertical sizes use the vertical window scale");
    require(Synth0nmsLookAndFeel::Controls::RotarySlider::width() == 40, "Control widths use the horizontal window scale");
    require(Synth0nmsLookAndFeel::Controls::RotarySlider::height() == 90, "Control heights use the vertical window scale");

    Synth0nmsLookAndFeel::Window::setSize(Synth0nmsLookAndFeel::Window::defaultWidth, Synth0nmsLookAndFeel::Window::defaultHeight);
}
}

int main()
{
    checkScaling();
    checkColumns();
    checkSmallBounds();
    checkInvalidColumns();
    return EXIT_SUCCESS;
}
