#pragma once
#include <array>
#include <atomic>

struct FilterState
{
    float cutoff;
    float resonance;
    std::array<float, 4> coefficients;
};

// Placeholder pseudo code class
class GarbageCollector
{
public:
    void add(FilterState* /*state*/)
    {
        // PLACEHOLDER
    }
};

class FilterUpdater
{
public:
    FilterUpdater()
    {
        activeState = new FilterState();
    }

    ~FilterUpdater()
    {
        delete activeState.load();
    }

    // Call From: Audio Thread
    const FilterState& getCurrentState()
    {
        return *activeState.load();
    }

    // Call from: Message Thread
    void updateParams(float newCutoff, float newRes);

private:
    std::atomic<FilterState*> activeState;
    // Helper to manage deletion safely (pseudo code)
    GarbageCollector garbageBin;

    void calculateCoefficients(FilterState* state);
};
