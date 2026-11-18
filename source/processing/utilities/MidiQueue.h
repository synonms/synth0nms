#pragma once

#include <juce_core/juce_core.h>
#include <array>

struct MidiEvent
{
    int noteNumber;
    float velocity;
    bool isNoteOn;
};

class MidiQueue
{
public:
    MidiQueue() : abstractFifo(1024) {}

    // Call from : Message Thread (Producer)
    bool pushEvent(int note, float vel, bool on);
    // Call from: Audio Thread (Consumer)
    bool popEvent(MidiEvent& eventOut);

private:
    // JUCE's AbstractFifo manages the read/write indices atomically
    juce::AbstractFifo abstractFifo;

    // The actual data storage
    // std::array is fixed size and contiguous
    std::array<MidiEvent, 1024> buffer;
};
