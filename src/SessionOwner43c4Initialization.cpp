#include "SessionOwner43c4Initialization.hpp"
#include "ChainRegistration.hpp"
#include <new>

namespace
{
struct OwnerChainElement : ChainElement
{
    OwnerChainElement()
    {
        flags &= ~1u;
        callback=0; unknown0c=0; auxiliaryCallback=0;
        priority=0; link.element=this; link.next=0; link.previous=0;
    }
};
inline ChainElement *MakeOwnerChain(ChainCallback callback,void *context)
{
    ChainElement *element=new OwnerChainElement;
    element->flags |= 3u;
    element->SetCallback(callback);
    element->context=context;
    return element;
}
}

int __stdcall InitializeSessionOwner43c4(SessionVmOwner43c4View *self)
{
    ChainElement *element=MakeOwnerChain(SessionOwner43c4UpdateCallback,self);
    AddToUpdateChain(element,17);
    self->updateChain=element;
    element=MakeOwnerChain(SessionOwner43c4DrawCallback,self);
    AddToDrawChain(element,35);
    self->drawChain=element;
    return 0;
}

SessionVmOwner43c4View *__cdecl CreateSessionOwner43c4()
{
    SessionVmOwner43c4View *self=new SessionVmOwner43c4View;
    if (InitializeSessionOwner43c4(self))
    {
        delete self;
        return 0;
    }
    return self;
}
