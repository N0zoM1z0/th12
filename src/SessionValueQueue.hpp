#pragma once
#include <stddef.h>

struct SessionValueQueueView
{
    int values[3];
    int count,phase,reset,lastMatch;
    int Push(int value);
};
typedef char SessionValueQueueLayout[(sizeof(SessionValueQueueView)==0x1c &&
    offsetof(SessionValueQueueView,count)==0x0c && offsetof(SessionValueQueueView,lastMatch)==0x18)?1:-1];
void __cdecl RotateSessionValueAnimations();
