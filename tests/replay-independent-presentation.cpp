#include "ReplayIndependentPresentation.hpp"
#include "PauseRecordTimingLifetime.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "InputBackend.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

PauseRecordTimingView *g_PauseRecordTiming;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
InputStateView g_InputState;

namespace
{
struct GuardedTiming
{
    unsigned int before;
    PauseRecordTimingView timing;
    unsigned int after;
};
struct GuardedReplay
{
    unsigned int before;
    ReplayPresentationView replay;
    unsigned char tail[0x2e0-sizeof(ReplayPresentationView)];
    unsigned int after;
};
}

int main()
{
    GuardedTiming timing;
    memset(&timing,0xa5,sizeof(timing));
    g_PauseRecordTiming=&timing.timing;
    const unsigned int rateBits[]={0,0x80000000u,0x3f800000u,0x42700000u,
        0xc2480000u,0x7f7fffffu,0x00800000u};
    for(unsigned int i=0;i<sizeof(rateBits)/sizeof(*rateBits);++i)
    {
        memcpy(&timing.timing.rate,rateBits+i,sizeof(float));
        GuardedTiming snapshot=timing;
        float rate=GetPauseRecordTimingRate();
        assert(!memcmp(&rate,rateBits+i,sizeof(rate)));
        assert(!memcmp(&timing,&snapshot,sizeof(timing)));
        assert(g_PauseRecordTiming==&timing.timing);
    }

    GuardedReplay replay;
    RuntimeSessionUpdateView session;
    memset(&replay,0x5a,sizeof(replay));
    memset(&session,0x96,sizeof(session));
    memset(&g_InputState,0x3c,sizeof(g_InputState));
    g_SecondaryDialogueSession=0;
    assert(GetReplayUpdateInterval(0)==1);
    g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&session);
    const int modes[]={0,1,2,-1,INT_MIN,INT_MAX};
    const int frames[]={INT_MIN,-7,-6,-1,0,1,5,6,7,INT_MAX};
    const unsigned int inputs[]={0,0x200,0x201,0xffffffffu,0x400};
    const unsigned int flags[]={0,4,0xffffffffu};
    for(unsigned int m=0;m<sizeof(modes)/sizeof(*modes);++m)
    for(unsigned int f=0;f<sizeof(frames)/sizeof(*frames);++f)
    for(unsigned int b=0;b<sizeof(inputs)/sizeof(*inputs);++b)
    for(unsigned int s=0;s<sizeof(flags)/sizeof(*flags);++s)
    {
        replay.replay.mode=modes[m];
        replay.replay.frameCounter=frames[f];
        g_InputState.current=inputs[b];
        session.flags=flags[s];
        GuardedReplay savedReplay=replay;
        RuntimeSessionUpdateView savedSession=session;
        InputStateView savedInput=g_InputState;
        const int expected=modes[m]==1 && (inputs[b]&0x200u) && frames[f]%6 ? 6:1;
        assert(GetReplayUpdateInterval(&replay.replay)==expected);
        assert(!memcmp(&replay,&savedReplay,sizeof(replay)));
        assert(!memcmp(&session,&savedSession,sizeof(session)));
        assert(!memcmp(&g_InputState,&savedInput,sizeof(g_InputState)));
        assert(g_SecondaryDialogueSession==reinterpret_cast<SecondaryDialogueSessionView *>(&session));
    }
    return 0;
}
