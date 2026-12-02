#include "SessionOwner4534Initialization.hpp"
#include "ChainRegistration.hpp"
#include <new>

namespace
{
struct Owner4534ChainElement : ChainElement
{
    Owner4534ChainElement()
    {
        flags&=~1u;callback=0;unknown0c=0;auxiliaryCallback=0;
        priority=0;link.element=this;link.next=0;link.previous=0;
    }
};
__forceinline ChainElement *MakeOwner4534Chain(ChainCallback callback,void *context)
{
    ChainElement *element=new Owner4534ChainElement;
    element->SetCallback(callback);element->context=context;
    element->flags=(element->flags&~2u)|1u;
    return element;
}
}

int __stdcall InitializeSessionOwner4534(SessionThreeChainOwner4534View *self)
{
    ChainElement *element=MakeOwner4534Chain(SessionOwner4534UpdateCallback,self);
    AddToUpdateChain(element,19);self->updateChain=element;
    element=MakeOwner4534Chain(SessionOwner4534DrawCallback,self);
    AddToDrawChain(element,60);self->drawChain=element;
    element=MakeOwner4534Chain(SessionOwner4534AuxiliaryCallback,self);
    AddToDrawChain(element,22);self->auxiliaryChain=element;
    self->time.SetFrame(-1);
    return 0;
}

SessionThreeChainOwner4534View *__cdecl CreateSessionOwner4534()
{
    SessionThreeChainOwner4534View *self=new SessionThreeChainOwner4534View;
    if(InitializeSessionOwner4534(self))
    {delete self;return 0;}
    return self;
}
