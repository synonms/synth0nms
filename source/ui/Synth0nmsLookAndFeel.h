#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class Synth0nmsLookAndFeel : public juce::LookAndFeel_V4
{
public:
    Synth0nmsLookAndFeel();

    class Window
    {
    public:
        static constexpr int defaultWidth = 2048;
        static constexpr int defaultHeight = 1024;

        static void setSize(int width, int height);
        [[nodiscard]] static float getHorizontalScale();
        [[nodiscard]] static float getVerticalScale();
    };

    class Layout
    {
    public:
        static constexpr int defaultPadding = 10;
        static constexpr int defaultCornerRadius = 5;
        static constexpr int defaultChromeThickness = 50;

        static constexpr int defaultHeaderHeight = 30;
        static constexpr int defaultLabelHeight = 30;
        static constexpr int defaultFooterHeight = 30;
        static constexpr int defaultBodyControlsY = defaultHeaderHeight + defaultPadding;

        [[nodiscard]] static int padding();
        [[nodiscard]] static float cornerRadius();
        [[nodiscard]] static int chromeThickness();
        [[nodiscard]] static int headerHeight();
        [[nodiscard]] static int labelHeight();
        [[nodiscard]] static int footerHeight();
        [[nodiscard]] static int bodyControlsY();
    };

    class Controls
    {
    public:
        class RotarySlider
        {
        public:
            static constexpr int defaultWidth = 80;
            static constexpr int defaultOffsetX = defaultWidth / 2;
            static constexpr int defaultHeight = 120;
            static constexpr int defaultTextBoxWidth = defaultWidth;
            static constexpr int defaultTextBoxHeight = 20;

            [[nodiscard]] static int width();
            [[nodiscard]] static int offsetX();
            [[nodiscard]] static int height();
            [[nodiscard]] static int textBoxWidth();
            [[nodiscard]] static int textBoxHeight();
        };

        class LinearSlider
        {
        public:
            static constexpr int defaultThickness = 20;
            static constexpr int defaultOffset = defaultThickness / 2;
            static constexpr int defaultHorizontalTextBoxWidth = 50;
            static constexpr int defaultHorizontalTextBoxHeight = 25;
            static constexpr int defaultTextBoxWidth = RotarySlider::defaultTextBoxWidth;
            static constexpr int defaultTextBoxHeight = RotarySlider::defaultTextBoxHeight;

            [[nodiscard]] static int thickness();
            [[nodiscard]] static int offset();
            [[nodiscard]] static int horizontalTextBoxWidth();
            [[nodiscard]] static int horizontalTextBoxHeight();
            [[nodiscard]] static int textBoxWidth();
            [[nodiscard]] static int textBoxHeight();
        };

        class ComboBox
        {
        public:
            static constexpr int defaultHeight =
                Layout::defaultHeaderHeight - Layout::defaultPadding * 2;

            [[nodiscard]] static int height();
        };

        class Meter
        {
        public:
            static constexpr int defaultThickness = 30;
            static constexpr int defaultSpacing = 2;

            [[nodiscard]] static int thickness();
            [[nodiscard]] static int spacing();
        };
    };

    static void configureHorizontalSlider(juce::Slider& slider, bool hasTextBox = true);
    static void configureHorizontalBarSlider(juce::Slider& slider, bool hasTextBox = true);
    static void configureLabel(juce::Label& label);
    static void configureRotarySlider(juce::Slider& slider);
    static void configureTitleLabel(juce::Label& label);
    static void configureToggleButton(juce::TextButton& button, const juce::String& label);
    static void configureVerticalSlider(juce::Slider& slider, bool hasTextBox = true);
    static void configureVerticalBarSlider(juce::Slider& slider, bool hasTextBox = true);

    void drawRotarySlider(juce::Graphics &, int x, int y, int width, int height, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle, juce::Slider &) override;

private:
    static float horizontalScale;
    static float verticalScale;

    [[nodiscard]] static int scaleHorizontally(int value);
    [[nodiscard]] static int scaleVertically(int value);
    [[nodiscard]] static int scale(int value);
};
