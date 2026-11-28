#include "CircularBuffer.h"

#include <algorithm>
#include <cmath>

void CircularBuffer::setSize(const int sizePowerOfTwo)
{
    // Enforce power of two size for bitwise optimisation
    // Example: 10 -> 1024 (binary 10000000000)
    const int clampedExponent = std::clamp(sizePowerOfTwo, 1, 24);
    const int size = 1 << clampedExponent;
    buffer.assign(static_cast<size_t>(size), 0.0f);

    // Create the mask. If size is 1024, mask is 1023 (binary 01111111111)
    wrapMask = size - 1;
    writeIndex = 0;
}

void CircularBuffer::setMinimumSize(const int minimumSamples)
{
    const int target = std::max(2, minimumSamples);
    int exponent = 1;
    while ((1 << exponent) < target && exponent < 24)
        ++exponent;

    setSize(exponent);
}

void CircularBuffer::clear()
{
    std::ranges::fill(buffer, 0.0f);
    writeIndex = 0;
}

void CircularBuffer::pushSample(const float inputSample)
{
    if (buffer.empty())
        return;

    buffer[static_cast<size_t>(writeIndex)] = inputSample;

    // Optimisation: Instead of `(writeIndex + 1) % size` we use bitwise AND.
    // This handles the wrap-around instantly.
    writeIndex = (writeIndex + 1) & wrapMask;
}

float CircularBuffer::readSample(const int delayInSamples) const
{
    if (buffer.empty())
        return 0.0f;

    const int size = static_cast<int>(buffer.size());
    const int clampedDelay = std::clamp(delayInSamples, 0, size - 1);

    // Calculate read index relative to write index.
    // Adding size ensures positivity before applying the bitmask.
    const int readIndex = (writeIndex - clampedDelay + size) & wrapMask;

    return buffer[static_cast<size_t>(readIndex)];
}

float CircularBuffer::readSampleInterpolated(const float delayInSamples) const
{
    if (buffer.empty())
        return 0.0f;

    const int size = static_cast<int>(buffer.size());
    if (size < 2)
        return buffer[0];

    const float maxDelay = static_cast<float>(size - 2);
    const float clampedDelay = std::clamp(delayInSamples, 0.0f, maxDelay);
    const int delayIndex = static_cast<int>(std::floor(clampedDelay));
    const float fraction = clampedDelay - static_cast<float>(delayIndex);

    const float sampleA = readSample(delayIndex);
    const float sampleB = readSample(delayIndex + 1);

    return sampleA + fraction * (sampleB - sampleA);
}
