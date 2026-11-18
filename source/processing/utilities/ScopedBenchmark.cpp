#include "ScopedBenchmark.h"

ScopedBenchmark::ScopedBenchmark(const char* name) : name(name)
{
    start = juce::Time::getHighResolutionTicks();
}

ScopedBenchmark::~ScopedBenchmark()
{
    auto end = juce::Time::getHighResolutionTicks();
    double nanos = juce::Time::highResolutionTicksToSeconds(end - start) * 1.0e9;

    // Log to JUCE debug console
    // Note: DBG is a macro that vanishes in Release builds usually, so ensure JUCE_LOG_ASSERTIONS is enabled or use std::cout if needed.
    juce::Logger::writeToLog(juce::String(name) + ": " + juce::String(nanos, 2) + " ns");
}
