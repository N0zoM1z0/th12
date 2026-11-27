#include "SceneTransitionCreation.hpp"
#include "SceneTransitionUpdate.hpp"
#include "SceneTransitionDrawing.hpp"
#include "ChainRegistration.hpp"
#include "StageTween.hpp"
#include <string.h>

namespace
{
struct TransitionChainElement : ChainElement
{
    TransitionChainElement()
    {
        flags&=~1u;
        callback=0;unknown0c=0;auxiliaryCallback=0;
        priority=0;link.element=this;link.next=0;link.previous=0;
    }
};
__forceinline ChainElement *MakeTransitionChain(ChainCallback callback,SceneTransitionView *owner)
{
    ChainElement *element=new TransitionChainElement;
    element->SetCallback(callback);element->context=owner;element->flags|=3u;
    return element;
}
}

void __stdcall InitializeSceneTransition(SceneTransitionView *self,int kind,int duration,
    int value0,int value1,int value2,int priority)
{
    ChainElement *element;
    switch(kind)
    {
    case 0:
        element=MakeTransitionChain(UpdateSceneTransitionDecreasingAlphaCallback,self);
        AddToUpdateChain(element,14);self->updateChain=element;
        element=MakeTransitionChain(DrawSceneTransitionViewportCallback,self);
        AddToDrawChain(element,priority);self->drawChain=element;
        break;
    case 1:
        element=MakeTransitionChain(UpdateSceneTransitionLinearShakeCallback,self);
        AddToUpdateChain(element,14);self->updateChain=element;
        break;
    case 2:
        element=MakeTransitionChain(UpdateSceneTransitionIncreasingAlphaCallback,self);
        AddToUpdateChain(element,14);self->updateChain=element;
        element=MakeTransitionChain(DrawSceneTransitionInsetCallback,self);
        AddToDrawChain(element,priority);self->drawChain=element;
        break;
    case 3:
        self->alpha=255;
        element=MakeTransitionChain(UpdateSceneTransitionDecreasingAlphaCallback,self);
        AddToUpdateChain(element,14);self->updateChain=element;
        element=MakeTransitionChain(DrawSceneTransitionInsetCallback,self);
        AddToDrawChain(element,priority);self->drawChain=element;
        break;
    case 4:
        element=MakeTransitionChain(UpdateSceneTransitionRepeatingAlphaCallback,self);
        AddToUpdateChain(element,14);self->updateChain=element;
        element=MakeTransitionChain(DrawSceneTransitionAlternateCallback,self);
        AddToDrawChain(element,priority);self->drawChain=element;
        break;
    case 5:
        element=MakeTransitionChain(UpdateSceneTransitionIncreasingAlphaCallback,self);
        AddToUpdateChain(element,14);self->updateChain=element;
        element=MakeTransitionChain(DrawSceneTransitionViewportCallback,self);
        AddToDrawChain(element,priority);self->drawChain=element;
        break;
    case 6:
        element=MakeTransitionChain(UpdateSceneTransitionPulseCallback,self);
        AddToUpdateChain(element,14);self->updateChain=element;
        element=MakeTransitionChain(DrawSceneTransitionFullscreenCallback,self);
        AddToDrawChain(element,priority);self->drawChain=element;
        break;
    case 7:
        element=MakeTransitionChain(UpdateSceneTransitionPulseCallback,self);
        AddToUpdateChain(element,14);self->updateChain=element;
        element=MakeTransitionChain(DrawSceneTransitionInsetSecondaryCallback,self);
        AddToDrawChain(element,priority);self->drawChain=element;
        break;
    case 8:
        element=MakeTransitionChain(UpdateSceneTransitionEnvelopeShakeCallback,self);
        AddToUpdateChain(element,14);self->updateChain=element;
        break;
    }
    self->updateChain->auxiliaryCallback=ReleaseSceneTransitionCallback;
    SetStageTimer(&self->time,0);
    self->kind=kind;self->duration=duration;
    self->value0=value0;self->value1=value1;self->value2=value2;
}

void *__stdcall CreateStageTransition(int kind,int duration,int value0,int value1,int value2,int priority)
{
    SceneTransitionView *self=new SceneTransitionView;
    if(!self)return 0;
    memset(self,0,sizeof(*self));self->flags|=2u;
    InitializeSceneTransition(self,kind,duration,value0,value1,value2,priority);
    return self;
}
