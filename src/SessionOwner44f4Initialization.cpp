#include "SessionOwner44f4Initialization.hpp"
#include "ChainRegistration.hpp"
#include "ErrorLog.hpp"
#include <new>

namespace
{
struct Owner44f4ChainElement : ChainElement
{
    Owner44f4ChainElement()
    {
        flags&=~1u;callback=0;unknown0c=0;auxiliaryCallback=0;
        priority=0;link.element=this;link.next=0;link.previous=0;
    }
};
__forceinline ChainElement *MakeOwner44f4Chain(ChainCallback callback,void *context)
{
    ChainElement *element=new Owner44f4ChainElement;
    element->SetCallback(callback);element->context=context;
    element->flags=(element->flags&~2u)|1u;
    return element;
}
}

int __stdcall InitializeSessionOwner44f4(SessionListOwner44f4View *self)
{
    self->file=AcquireAnimationDocument(6,g_GameplayBulletAnimationFile);
    if(!self->file)
    {AppendLog(&g_RuntimeLog.buffer,g_SessionOwner44f4LoadError);return -1;}
    ChainElement *element=MakeOwner44f4Chain(SessionOwner44f4UpdateCallback,self);
    AddToUpdateChain(element,20);self->updateChain=element;
    element=MakeOwner44f4Chain(SessionOwner44f4DrawCallback,self);
    AddToDrawChain(element,29);self->drawChain=element;
    self->last=&self->sentinel;
    return 0;
}

SessionListOwner44f4View *__cdecl CreateSessionOwner44f4()
{
    SessionListOwner44f4View *self=new SessionListOwner44f4View;
    if(InitializeSessionOwner44f4(self))
    {delete self;return 0;}
    return self;
}
