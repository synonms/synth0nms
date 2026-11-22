#include "FilterUpdater.h"

void FilterUpdater::updateParams(float newCutoff, float newRes)
{
    // Create new state on the heap (allocation is OK on Message Thread)
    FilterState* newState = new FilterState();
    newState->cutoff = newCutoff;
    newState->resonance = newRes;
    calculateCoefficients(newState);

    // Atommic swap. The audio thread switches instantly.
    FilterState* oldState = activeState.exchange(newState);

    // Delete cold state
    // You cannot delete oldState immediately if the Audio Thread is currently reading it.
    // Use a ReferenceCountedObject or a trash collector that waits for the audio thread to finish.
    garbageBin.add(oldState);
}

void FilterUpdater::calculateCoefficients(FilterState* /*state*/)
{
    // TODO
}
