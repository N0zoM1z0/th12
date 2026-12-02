#include "SessionValueQueue.hpp"
extern "C" int __stdcall SessionValueQueueProbe(SessionValueQueueView *self,int value,int operation)
{
    if(operation==0)return self->Push(value);
    RotateSessionValueAnimations();return 0;
}
