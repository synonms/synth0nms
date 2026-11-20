#include "CommandQueue.h"

bool CommandQueue::pushCommand(CommandEvent::Type type, int note, float vel)
{
    // Acquire write permission
    int start1, size1, start2, size2;

    fifo.prepareToWrite(1, start1, size1, start2, size2);

    if (size1 + size2 == 0)
    {
        // Queue is full
        return false;
    }

    // Write data to the buffer at the correct index
    buffer[start1] = {
        .type = type,
        .noteNumber = note,
        .velocity = vel
    };

    // Notify buffer we are done writing
    fifo.finishedWrite(1);

    return true;
}

bool CommandQueue::popCommand(CommandEvent &eventOut)
{
    int start1, size1, start2, size2;

    fifo.prepareToRead(1, start1, size1, start2, size2);

    if (size1 + size2 == 0)
    {
        // Queue is empty
        return false;
    }

    // Read data
    eventOut = buffer[start1];

    // Notify buffer we are finished reading
    fifo.finishedRead(1);

    return true;
}
