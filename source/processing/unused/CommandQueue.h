#pragma once

#include <juce_core/juce_core.h>
#include <array>

struct CommandEvent
{
    enum Type { NotOn, NoteOff, Reset } type;
    int noteNumber;
    float velocity;
};

class CommandQueue
{
public:
    CommandQueue() : fifo(1024) {}

    bool pushCommand(CommandEvent::Type type, int note, float vel);
    bool popCommand(CommandEvent& eventOut);

private:
    // JUCE's AbstractFifo manages the read/write indices atomically
    juce::AbstractFifo fifo;

    // The actual data storage
    // std::array is fixed size and contiguous
    std::array<CommandEvent, 1024> buffer;
};
