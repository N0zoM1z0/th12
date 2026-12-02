#include "ReplayInputPlayback.hpp"

// A diagnostic anchor image is never executed.
extern "C" int __stdcall ReplayInputPlaybackProbe(ReplayInputPlaybackView *session,
    int operation,ChainElement *chain)
{
    if(operation==0)return session->ReadFrame();
    chain->SetCallback(ReplayInputPlaybackCallback);
    chain->context=session;
    return chain->callback(chain->context);
}
