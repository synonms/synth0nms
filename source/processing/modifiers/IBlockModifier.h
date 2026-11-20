#pragma once

#include <juce_dsp/juce_dsp.h>

class IBlockModifier
{
protected:
    ~IBlockModifier() = default;

public:
    virtual void initialise(const juce::dsp::ProcessSpec& processSpec) = 0;
    virtual void modifyBlock(juce::AudioBuffer<float>& buffer, int numSamples) const = 0;

    [[nodiscard]] virtual bool isEnabled() const { return m_isEnabled; }
    void setIsEnabled(const bool isActive) { m_isEnabled = isActive; }

protected:
    bool m_isEnabled {false};
};