#pragma once

#include <juce_dsp/juce_dsp.h>

class ISampleModifier
{
protected:
    ~ISampleModifier() = default;

public:
    virtual void initialise(const juce::dsp::ProcessSpec& processSpec) = 0;
    virtual float modifySample(float inputSample) = 0;
};