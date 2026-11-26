#pragma once
#include <Windows.h>
#include <stddef.h>

// Observed worker layout. Original nominal class remains open.
struct RuntimeWorkerView
{
    RuntimeWorkerView();
    virtual ~RuntimeWorkerView() { Stop(); }
    HANDLE thread;
    unsigned int threadId;
    int stopRequested, active;
    unsigned int unknown014;
    void *entry;

    void Stop();
};
typedef char RuntimeWorkerOffsets[(offsetof(RuntimeWorkerView, thread) == 4 &&
    offsetof(RuntimeWorkerView, stopRequested) == 0x0c &&
    offsetof(RuntimeWorkerView, active) == 0x10 &&
    offsetof(RuntimeWorkerView, entry) == 0x18) ? 1 : -1];
