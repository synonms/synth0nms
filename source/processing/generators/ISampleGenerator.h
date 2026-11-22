#pragma once

#include <juce_dsp/juce_dsp.h>

class ISampleGenerator
{
protected:
    ~ISampleGenerator() = default;

public:
    virtual void initialise(const juce::dsp::ProcessSpec& processSpec) = 0;
    virtual float getNextSample() = 0;
};
