#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class UiHelpers
{
public:
    class Window
    {
    public:
        static constexpr int defaultWidth = 2048;
        static constexpr int defaultHeight = 1024;
    };

    class Layout
    {
    public:
        static constexpr int defaultPadding = 10;
        static constexpr int defaultCornerRadius = 5;
        static constexpr int defaultChromeThickness = 50;

        // Control Block
        static constexpr int defaultHeaderHeight = 30;
        static constexpr int defaultLabelHeight = 30;
        static constexpr int defaultFooterHeight = 30;

        static constexpr int defaultBodyControlsY = defaultHeaderHeight + defaultPadding;
    };

    class Controls
    {
    public:
        static constexpr int defaultRotarySliderWidth = 80;
        static constexpr int defaultRotarySliderOffsetX = defaultRotarySliderWidth / 2;
        static constexpr int defaultRotarySliderHeight = 120;
        static constexpr int defaultRotarySliderTextBoxWidth = defaultRotarySliderWidth;
        static constexpr int defaultRotarySliderTextBoxHeight = 20;
        static constexpr int defaultLinearSliderThickness = 20;
        static constexpr int defaultLinearSliderOffset = defaultLinearSliderThickness / 2;
        static constexpr int defaultLinearSliderTextBoxWidth = defaultRotarySliderTextBoxWidth;
        static constexpr int defaultLinearSliderTextBoxHeight = defaultRotarySliderTextBoxHeight;
        static constexpr int defaultComboBoxHeight = Layout::defaultHeaderHeight - (Layout::defaultPadding * 2);
        static constexpr int defaultMeterThickness = 30;
        static constexpr int defaultMeterSpacing = 2;
    };


    static void configureHorizontalSlider(juce::Slider& slider, bool hasTextBox = true);
    static void configureHorizontalBarSlider(juce::Slider& slider, bool hasTextBox = true);
    static void configureLabel(juce::Label& label);
    static void configureRotarySlider(juce::Slider& slider);
    static void configureTitleLabel(juce::Label& label);
    static void configureToggleButton(juce::TextButton& button, const juce::String& label);
    static void configureVerticalSlider(juce::Slider& slider, bool hasTextBox = true);
    static void configureVerticalBarSlider(juce::Slider& slider, bool hasTextBox = true);
};

