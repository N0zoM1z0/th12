#include "SessionValueQueue.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "AnimationVmEvents.hpp"

namespace
{
struct SessionValueAnimationSlot
{
    AnimationEventVmView vm;
    unsigned char unknown498[0x4b4-0x498];
};
struct SessionValueAnimationOwner
{
    unsigned char unknown000[0x54b8];
    SessionValueAnimationSlot slots[4];
    int cursor;
};
typedef char SessionValueAnimationLayout[(sizeof(SessionValueAnimationSlot)==0x4b4 &&
    offsetof(SessionValueAnimationOwner,cursor)==0x6788)?1:-1];

__forceinline void Notify(AnimationEventVmView *vm, short event)
{
    AnimationVmEventCallback callback=vm->callback;
    if(callback)callback(vm,event);
    vm->event=event;
}
}

void __cdecl RotateSessionValueAnimations()
{
    SessionValueAnimationOwner *self=static_cast<SessionValueAnimationOwner *>(g_SessionOwner43e4);
    int index=self->cursor+1;
    SessionValueAnimationSlot *slot=&self->slots[index++];
    Notify(&slot->vm,9);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&slot->vm));
    if(index>=4)index=1;
    slot=&self->slots[index++];
    Notify(&slot->vm,7);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&slot->vm));
    if(index>=4)index=1;
    slot=&self->slots[index];
    Notify(&slot->vm,8);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&slot->vm));
    self->cursor=(self->cursor+1)%3;
}

int SessionValueQueueView::Push(int value)
{
    if(value>0)
    {
        reset=0;
        if(!values[2])
        {
            if(!values[0]){count=phase=1;values[0]=value;return 0;}
            if(!values[1]){count=phase=2;values[1]=value;return 0;}
            values[2]=value;count=phase=3;
            if(values[0]==value && values[1]==value){lastMatch=value;return value;}
            if(values[0]!=value && values[1]!=value && values[0]!=values[1])
            {lastMatch=-1;return -1;}
            RotateSessionValueAnimations();
            values[0]=values[1];values[2]=0;count=2;phase=4;values[1]=value;
        }
    }
    return 0;
}
