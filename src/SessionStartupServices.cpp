#include "SessionStartupServices.hpp"
#include "AnimationVmEvents.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "RenderBatch.hpp"

namespace
{
struct SessionDrawRendererView
{
    unsigned char unknown000[0xa0];
    unsigned int valuea0,valuea4,valuea8,valueac;
};
typedef char SessionDrawRendererLayout[(sizeof(SessionDrawRendererView)==0xb0)?1:-1];
}

int __fastcall RuntimeSessionDrawCallback(void *context)
{
    if(!(static_cast<RuntimeSessionUpdateView *>(context)->flags&4u))
    {
        SessionDrawRendererView *renderer=reinterpret_cast<SessionDrawRendererView *>(g_RenderBatch);
        renderer->valuea4=0;renderer->valuea8=0;renderer->valuea0=0;renderer->valueac=0;
    }
    return 1;
}

void RuntimeLoadingPresentationView::Finish()
{
    if(state==1)
    {
        SignalSecondaryAnimationEvent(g_RuntimeLoadingAnimations[0],1);
        SignalSecondaryAnimationEvent(g_RuntimeLoadingAnimations[1],1);
        SignalSecondaryAnimationEvent(g_RuntimeLoadingAnimations[2],1);
        g_RuntimeLoadingAnimations[0].value=0;
        g_RuntimeLoadingAnimations[1].value=0;
        g_RuntimeLoadingAnimations[2].value=0;
        state=0;
    }
    if(g_RuntimeLoadingGate)g_RuntimeLoadingGate=0;
}

void RuntimeLoadingPresentationView::Cancel()
{
    if(state==1)
    {
        SignalSecondaryAnimationEvent(g_RuntimeLoadingAnimations[0],2);
        SignalSecondaryAnimationEvent(g_RuntimeLoadingAnimations[1],2);
        SignalSecondaryAnimationEvent(g_RuntimeLoadingAnimations[2],2);
        g_RuntimeLoadingAnimations[0].value=0;
        g_RuntimeLoadingAnimations[1].value=0;
        g_RuntimeLoadingAnimations[2].value=0;
        state=2;
    }
    if(g_RuntimeLoadingGate)g_RuntimeLoadingGate=0;
}
