#pragma once

#include <vector>

class CircularBuffer
{
public:
    void setSize(int sizePowerOfTwo);
    void pushSample(float inputSample);
    float readSample(int delayInSamples) const;

private:
    std::vector<float> buffer;
    int writeIndex = 0;
    int wrapMask = 0;
};
