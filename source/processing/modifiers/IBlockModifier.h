#pragma once

#include <juce_dsp/juce_dsp.h>

class IBlockModifier
{
protected:
    ~IBlockModifier() = default;

public:
    virtual void initialise(const juce::dsp::ProcessSpec& processSpec) = 0;
    virtual void modifyBlock(juce::AudioBuffer<float>& buffer, int numSamples) const = 0;
};