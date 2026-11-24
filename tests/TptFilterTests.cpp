#include "processing/modifiers/TptFilter.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <utility>

namespace
{
void require(const bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void checkModulation(const TptFilter::Mode mode, const double sampleRate,
                     const float cutoff, const float resonance,
                     const float cutoffDepth, const float resonanceDepth)
{
    TptFilter modulated;
    TptFilter reference;
    modulated.initialise({sampleRate, 512, 1});
    reference.initialise({sampleRate, 512, 1});
    modulated.setMode(mode);
    reference.setMode(mode);
    modulated.setParameters(cutoff, resonance);

    for (int i = 0; i < 8192; ++i)
    {
        const float input = std::sin(static_cast<float>(i) * 0.13f);
        const float lfo = 2.0f * std::sin(static_cast<float>(i) * 0.001f);
        const float boundedLfo = std::clamp(lfo, -1.0f, 1.0f);
        // Drop modulation halfway through to check that base parameters were not overwritten.
        const float cd = i < 4096 ? cutoffDepth : 0.0f;
        const float rd = i < 4096 ? resonanceDepth : 0.0f;
        const float expectedCutoff = cutoff * std::exp2(boundedLfo * std::clamp(cd, 0.0f, 1.0f) * 4.0f);
        const float expectedResonance = resonance + boundedLfo * std::clamp(rd, 0.0f, 1.0f);
        reference.setParameters(expectedCutoff, expectedResonance);

        const float actual = modulated.modifySample(input, lfo, cd, rd);
        const float expected = reference.modifySample(input);
        require(std::isfinite(actual), "Filter output must remain finite");
        require(actual == expected, "Modulated output must match independently configured filter");
        if (mode == TptFilter::Mode::None)
            require(actual == input, "None must bypass filtering exactly");
    }
}
}

int main()
{
    for (const auto mode : {TptFilter::Mode::None, TptFilter::Mode::LowPass,
                            TptFilter::Mode::HighPass, TptFilter::Mode::BandPass,
                            TptFilter::Mode::Notch})
        for (const double sampleRate : {22050.0, 44100.0, 48000.0, 96000.0})
            for (const float cutoff : {20.0f, 1000.0f, 20000.0f})
                for (const float resonance : {0.0f, 0.5f, 1.0f})
                    for (const auto depths : {std::pair{0.0f, 0.0f}, std::pair{1.0f, 0.0f},
                                              std::pair{0.0f, 1.0f}, std::pair{0.5f, 0.25f},
                                              std::pair{1.0f, 1.0f}, std::pair{-1.0f, 2.0f}})
                        checkModulation(mode, sampleRate, cutoff, resonance, depths.first, depths.second);
}
