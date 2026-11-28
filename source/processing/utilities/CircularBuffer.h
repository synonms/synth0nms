#pragma once

#include <vector>

class CircularBuffer
{
public:
    void setSize(int sizePowerOfTwo);
    void setMinimumSize(int minimumSamples);
    void clear();

    void pushSample(float inputSample);
    [[nodiscard]] float readSample(int delayInSamples) const;
    [[nodiscard]] float readSampleInterpolated(float delayInSamples) const;
    [[nodiscard]] int getSize() const { return static_cast<int>(buffer.size()); }

private:
    std::vector<float> buffer;
    int writeIndex = 0;
    int wrapMask = 0;
};
