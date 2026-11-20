#include "MidiQueue.h"

bool MidiQueue::pushEvent(const int note, const float vel, const bool on)
{
    // Acquire write permission
    int start1, size1, start2, size2;

    abstractFifo.prepareToWrite(1, start1, size1, start2, size2);

    if (size1 + size2 == 0)
    {
        // Queue is full
        return false;
    }

    // Write data to the buffer at the correct index
    buffer[start1] = {
        .noteNumber = note,
        .velocity = vel,
        .isNoteOn = on
    };

    // Notify buffer we are done writing
    abstractFifo.finishedWrite(1);

    return true;
}

bool MidiQueue::popEvent(MidiEvent& eventOut)
{
    int start1, size1, start2, size2;

    abstractFifo.prepareToRead(1, start1, size1, start2, size2);

    if (size1 + size2 == 0)
    {
        // Queue is empty
        return false;
    }

    // Read data
    eventOut = buffer[start1];

    // Notify buffer we are finished reading
    abstractFifo.finishedRead(1);

    return true;
}

