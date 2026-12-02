#include "SessionStartupServices.hpp"
#include "AnimationVmEvents.hpp"
#include "RuntimeSessionUpdate.hpp"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
AnimationVmId g_RuntimeLoadingAnimations[3]={AnimationVmId(0),AnimationVmId(0),AnimationVmId(0)};
int g_RuntimeLoadingGate;
RenderBatchView *g_RenderBatch;
namespace
{
struct LoadingStorage {unsigned char before[16];RuntimeLoadingPresentationView value;unsigned char after[16];} runtime,wantedRuntime;
struct SessionStorage {unsigned char before[16];RuntimeSessionUpdateView value;unsigned char after[16];} session,wantedSession;
union RendererStorage {double align;unsigned char bytes[0xc0];} renderer,wantedRenderer;
AnimationVmId wantedIds[3]={AnimationVmId(0),AnimationVmId(0),AnimationVmId(0)};int wantedGate;
struct Operation {unsigned int id;short event;} operations[3];
int count,failAt,cases;bool mutate;
void Setup(int state,int gate)
{
    memset(&runtime,0xa5,sizeof(runtime));memset(&session,0xa5,sizeof(session));memset(&renderer,0xa5,sizeof(renderer));
    runtime.value.state=state;session.value.flags=0;g_RuntimeLoadingGate=gate;
    g_RuntimeLoadingAnimations[0].value=11;g_RuntimeLoadingAnimations[1].value=22;g_RuntimeLoadingAnimations[2].value=33;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer.bytes);count=failAt=0;mutate=false;
    runtime.before[0]=0x73;runtime.after[0]=0x46;session.before[0]=0x73;session.after[0]=0x46;
}
void Snapshot()
{wantedRuntime=runtime;wantedSession=session;wantedRenderer=renderer;memcpy(wantedIds,g_RuntimeLoadingAnimations,sizeof(wantedIds));wantedGate=g_RuntimeLoadingGate;}
void Check()
{
    assert(!memcmp(&runtime,&wantedRuntime,sizeof(runtime)) && !memcmp(&session,&wantedSession,sizeof(session)));
    assert(!memcmp(&renderer,&wantedRenderer,sizeof(renderer)) && !memcmp(g_RuntimeLoadingAnimations,wantedIds,sizeof(wantedIds)));
    assert(g_RuntimeLoadingGate==wantedGate);
}
void Present(bool cancel,int state,int gate=7,bool change=false,int failure=0)
{
    Setup(state,gate);mutate=change;failAt=failure;Snapshot();
    if(state==1)
    {
        if(change)
        {
            wantedIds[0].value=110;wantedIds[1].value=220;wantedIds[2].value=failure==1?330:440;
            wantedRuntime.value.state=77;wantedGate=99;
        }
        if(!failure)
        {wantedIds[0].value=wantedIds[1].value=wantedIds[2].value=0;wantedRuntime.value.state=cancel?2:0;}
    }
    if(!failure)wantedGate=0;
    bool caught=false;try{if(cancel)runtime.value.Cancel();else runtime.value.Finish();}catch(int code){assert(code==31);caught=true;}
    assert(caught==(state==1 && failure!=0));Check();
    int wantedCount=state==1?(failure?failure:3):0;assert(count==wantedCount);
    for(int i=0;i<count;++i)
    {
        assert(operations[i].event==(cancel?2:1));
        assert(operations[i].id==(i==0?11u:change?(i==1?220u:440u):(i==1?22u:33u)));
    }
    ++cases;
}
void Draw(unsigned int flags,bool noRenderer=false)
{
    Setup(1,7);session.value.flags=flags;if(noRenderer)g_RenderBatch=0;Snapshot();
    if(!(flags&4))
    {assert(!noRenderer);memset(wantedRenderer.bytes+0xa0,0,0x10);}
    assert(RuntimeSessionDrawCallback(&session.value)==1);Check();assert(!count);++cases;
}
}
// Explicit event observation boundary. Native comparisons link actual events
// and lookup; here callbacks mutate subsequent IDs and exercise throwing prefixes.
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id,short event)
{
    assert(count<3);operations[count].id=id.value;operations[count].event=event;++count;
    if(mutate)
    {
        if(count==1){g_RuntimeLoadingAnimations[0].value=110;g_RuntimeLoadingAnimations[1].value=220;g_RuntimeLoadingAnimations[2].value=330;runtime.value.state=77;g_RuntimeLoadingGate=99;}
        if(count==2)g_RuntimeLoadingAnimations[2].value=440;
    }
    if(count==failAt)throw 31;
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    const int states[]={0,1,2,-1,INT_MIN,INT_MAX};
    for(int mode=0;mode<2;++mode)
    {
        for(int i=0;i<6;++i)Present(mode!=0,states[i]);
        Present(mode!=0,1,0);Present(mode!=0,1,7,true);
        for(int i=1;i<=3;++i)Present(mode!=0,1,7,false,i);
        Present(mode!=0,1,7,true,2);
    }
    Draw(0);Draw(2);Draw(4);Draw(0xffffffff);Draw(0x10004);Draw(4,true);
    printf("Session startup service protocols passed (%d cases)\n",cases);return 0;
}
