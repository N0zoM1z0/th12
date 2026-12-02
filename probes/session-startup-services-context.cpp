#include "SessionStartupServices.hpp"
#include "Chain.hpp"
extern "C" int __stdcall SessionStartupServicesProbe(RuntimeLoadingPresentationView *runtime,
    int operation,ChainElement *chain,void *context)
{
    if(operation==0)runtime->Finish();
    else if(operation==1)runtime->Cancel();
    else
    {
        chain->SetCallback(RuntimeSessionDrawCallback);chain->context=context;
        return chain->callback(chain->context);
    }
    return runtime->state;
}
