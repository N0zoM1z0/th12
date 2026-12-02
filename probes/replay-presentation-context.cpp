#include "ReplayPresentation.hpp"
#include "Chain.hpp"
extern "C" int __stdcall ReplayPresentationProbe(ReplayPresentationView *self,int operation,ChainElement *chain)
{
    if(operation==0)chain->SetCallback(ReplayAuxiliaryUpdateCallback);
    else if(operation==1)chain->SetCallback(ReplayFpsDrawCallback);
    else return self->DrawFps();
    chain->context=self;
    return chain->callback(chain->context);
}
