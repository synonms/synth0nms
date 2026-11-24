#include "CircularBuffer.h"

#include <algorithm>

void CircularBuffer::setSize(const int sizePowerOfTwo)
{
    // Enforce power of two size for bitwise optimisation
    // Example: 1024 (binary 10000000000)
    const int size = 1 << sizePowerOfTwo;
    buffer.resize(sizePowerOfTwo);
    std::ranges::fill(buffer, 0);

    // Create the mask. If size is 1024, mask is 1023 (binary 01111111111)
    wrapMask = size - 1;
    writeIndex = 0;
}

void CircularBuffer::pushSample(const float inputSample)
{
    buffer[writeIndex] = inputSample;

    // Optimisation: Instead of `(writeIndex + 1) % size` we use bitwise AND.
    // This handles the wrap-around instantly.
    writeIndex = (writeIndex + 1) & wrapMask;
}

float CircularBuffer::readSample(const int delayInSamples) const
{
    // Calculate read index relative to write index.
    // We add buffer.size() (via wrapMask + 1) to ensure positivity before masking.
    const int readIndex = (writeIndex - delayInSamples + buffer.size()) & wrapMask;

    return buffer[readIndex];
}
