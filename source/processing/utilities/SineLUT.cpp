#include "SineLUT.h"

#include <cmath>
#include <numbers>

void SineLUT::initialise(int tableSize)
{
    data.resize(tableSize + 1); // +1 for simplified interpolation guarding
    size = tableSize;

    for (int i = 0; i <= size; ++i)
    {
        double angle = (double)i / size * 2.0 * std::numbers::pi;
        data[i] = (float)std::sin(angle);
    }
}

float SineLUT::getSample(float phase) const
{
    // Calculate fractional index
    float indexF = phase * size;

    // Separate integer and fractional parts
    int indexA = (int)indexF;
    float frac = indexF - (float)indexA;

    // Linear interpolation
    // Using the extra guard point at data[size] prevents wrapping logic here
    return data[indexA] + (frac * (data[indexA + 1] - data[indexA]));
}
