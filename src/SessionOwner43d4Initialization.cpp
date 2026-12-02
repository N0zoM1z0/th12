#include "SessionOwner43d4Initialization.hpp"
#include "ChainRegistration.hpp"
#include "ErrorLog.hpp"
#include <new>

namespace
{
struct Owner43d4ChainElement : ChainElement
{
    Owner43d4ChainElement()
    {
        flags&=~1u;callback=0;unknown0c=0;auxiliaryCallback=0;
        priority=0;link.element=this;link.next=0;link.previous=0;
    }
};
__forceinline ChainElement *MakeOwner43d4Chain(ChainCallback callback,void *context)
{
    ChainElement *element=new Owner43d4ChainElement;
    element->SetCallback(callback);element->context=context;
    element->flags=(element->flags&~2u)|1u;
    return element;
}
}

int __fastcall SessionOwner43d4UpdateCallback(void *){return 1;}
int __fastcall SessionOwner43d4DrawCallback(void *){return 1;}

int __stdcall InitializeSessionOwner43d4(SessionFileOwner43d4View *self)
{
    self->file=AcquireAnimationDocument(6,g_GameplayBulletAnimationFile);
    if(!self->file)
    {AppendLog(&g_RuntimeLog.buffer,g_SessionOwner43d4LoadError);return -1;}
    ChainElement *element=MakeOwner43d4Chain(SessionOwner43d4UpdateCallback,self);
    AddToUpdateChain(element,24);self->updateChain=element;
    element=MakeOwner43d4Chain(SessionOwner43d4DrawCallback,self);
    AddToDrawChain(element,33);self->drawChain=element;
    return 0;
}

SessionFileOwner43d4View *__cdecl CreateSessionOwner43d4()
{
    SessionFileOwner43d4View *self=new SessionFileOwner43d4View;
    if(InitializeSessionOwner43d4(self))
    {delete self;return 0;}
    return self;
}
