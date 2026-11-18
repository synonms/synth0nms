#pragma once

#include <juce_core/juce_core.h>

/*
 * Usage inside processBlock:
 *
 * ScopedBenchmark timer("VoiceRender");
 * voice.renderNextBlock(...);
 */

class ScopedBenchmark
{
public:
    ScopedBenchmark(const char* name);
    ~ScopedBenchmark();

private:
    const char* name;
    juce::int64 start;

};

