#include "SessionOwner44f4Initialization.hpp"
#include "RuntimeSessionUpdate.hpp"
#include <new>

namespace
{
__forceinline void RemoveSessionLaserNode(
    SessionListOwner44f4View *owner, LaserDataInf *node)
{
    node->Unlink();
    owner->count=static_cast<int>(static_cast<unsigned int>(owner->count)-1u);
    LaserDataInf *previous=node->previous;
    LaserDataInf *linkedNext=node->next;
    previous->next=linkedNext;
    if(linkedNext)linkedNext->previous=previous;
    if(owner->last==node)owner->last=previous;
    ::operator delete(node);
}
}

__declspec(noinline) int __cdecl UpdateSessionOwner44f4Nodes(SessionListOwner44f4View *self)
{
    LaserDataInf *node=self->sentinel.next;
    while(node)
    {
        LaserDataInf *next=node->next;
        unsigned char &delay=node->tweens[0].unknown00c;
        if(delay)delay=static_cast<unsigned char>(delay+1u);
        if(delay>=2)goto removeShared;
        if(node->transitionState==1)goto removeTransition;
        if(node->Slot08())goto removeShared;
        {
            SceneVmTimer &time=node->firstTime;
            time.previous=time.current;
            if(*time.scale>0.99 && *time.scale<1.01f)
            {
                time.current=static_cast<int>(static_cast<unsigned int>(time.current)+1u);
                time.fraction=static_cast<float>(time.fraction+1.0);
            }
            else
            {
                const float fraction=*time.scale+time.fraction;
                time.fraction=fraction;
                time.current=static_cast<int>(fraction);
            }
            node->tweens[0].unknown00d=1;
        }
        node=next;
        continue;

removeTransition:
        {
            node->Unlink();
            self->count=static_cast<int>(static_cast<unsigned int>(self->count)-1u);
            LaserDataInf *previous=node->previous;
            LaserDataInf *linkedNext=node->next;
            previous->next=linkedNext;
            if(linkedNext)linkedNext->previous=previous;
            if(self->last==node)self->last=previous;
            ::operator delete(node);
        }
        node=next;
        continue;

removeShared:
        RemoveSessionLaserNode(self,node);
        node=next;
    }
    return 1;
}

__declspec(noinline) int __cdecl DrawSessionOwner44f4Nodes(SessionListOwner44f4View *self)
{
    LaserDataInf *node=self->sentinel.next;
    while(node)
    {
        LaserDataInf *next=node->next;
        if(node->transitionState!=1)node->Slot0c();
        node=next;
    }
    return 1;
}

int __fastcall SessionOwner44f4UpdateCallback(void *context)
{
    SessionListOwner44f4View *self=static_cast<SessionListOwner44f4View *>(context);
    const unsigned int flags=reinterpret_cast<RuntimeSessionUpdateView *>(g_SecondaryDialogueSession)->flags;
    if(((flags>>2)|flags)&1u)return 1;
    if(flags&0x400u)return 1;
    if(flags&2u)
    {
        const float scale=g_AnimationTimeScale;
        g_AnimationTimeScale=0.0f;
        UpdateSessionOwner44f4Nodes(self);
        g_AnimationTimeScale=scale;
    }
    else UpdateSessionOwner44f4Nodes(self);
    return 1;
}

int __fastcall SessionOwner44f4DrawCallback(void *context)
{
    SessionListOwner44f4View *self=static_cast<SessionListOwner44f4View *>(context);
    if(reinterpret_cast<RuntimeSessionUpdateView *>(g_SecondaryDialogueSession)->flags&4u)return 1;
    return DrawSessionOwner44f4Nodes(self);
}
