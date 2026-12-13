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
    node->previous->next=node->next;
    if(node->next)node->next->previous=node->previous;
    if(owner->last==node)owner->last=node->previous;
    ::operator delete(node);
}
}

__declspec(noinline) int __cdecl UpdateSessionOwner44f4Nodes(SessionListOwner44f4View *self)
{
    LaserDataInf *node=self->sentinel.next;
    while(node)
    {
        unsigned char delay=node->tweens[0].unknown00c;
        LaserDataInf *next=node->next;
        if(delay && (node->tweens[0].unknown00c=static_cast<unsigned char>(delay+1u))>=2)
        {
removeShared:
            RemoveSessionLaserNode(self,node);
        }
        else if(node->transitionState==1)
        {
            node->Unlink();
            self->count=static_cast<int>(static_cast<unsigned int>(self->count)-1u);
            node->previous->next=node->next;
            if(node->next)node->next->previous=node->previous;
            if(self->last==node)self->last=node->previous;
            ::operator delete(node);
        }
        else if(node->Slot08())goto removeShared;
        else
        {
            SceneVmTimer &time=node->firstTime;
            time.previous=time.current;
            if(*time.scale>static_cast<double>(0.99f) && *time.scale<1.01f)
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
        int result=UpdateSessionOwner44f4Nodes(self);
        g_AnimationTimeScale=scale;
        return result;
    }
    return UpdateSessionOwner44f4Nodes(self);
}

int __fastcall SessionOwner44f4DrawCallback(void *context)
{
    SessionListOwner44f4View *self=static_cast<SessionListOwner44f4View *>(context);
    if(reinterpret_cast<RuntimeSessionUpdateView *>(g_SecondaryDialogueSession)->flags&4u)return 1;
    return DrawSessionOwner44f4Nodes(self);
}
