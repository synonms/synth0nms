#pragma once

#include <vector>

/*
 * Optimised Sine Oscillator using a lookup table with linear interpolation
 */
class SineLUT
{
public:
    void initialise(int tableSize = 2048);
    // Phase input must be 0.0 to 1.0
    float getSample(float phase) const;

private:
    std::vector<float> data;
    int size = 2048;
};


#endif //SYNTH0NMS_SINELUT_H
