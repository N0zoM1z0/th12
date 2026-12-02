#include "ReplayMenuExit.hpp"
#include "AnimationVmEvents.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale;
void *g_SessionOwner4510;

namespace
{
union Owner {double align;unsigned char bytes[0x2e0];} owners[2],wanted[2];
AnimationEventVmView vms[3],expectedVms[3];
AnimationBindingNodeView nodes[3];
int calls,cases,failure;
bool mutate;
float otherScale;
ReplayPauseStateFieldsView &F(){return *reinterpret_cast<ReplayPauseStateFieldsView *>(owners[0].bytes);}
ReplayPauseStateFieldsView &E(){return *reinterpret_cast<ReplayPauseStateFieldsView *>(wanted[0].bytes);}
void __fastcall Callback(AnimationEventVmView *vm,int event)
{
    assert(event==1 && vm==&vms[calls==0?1:mutate?2:0]);
    ++calls;
    if(calls==1)
    {
        assert(F().mode==19 && F().firstTime.previous==-1 && F().firstTime.current==0 &&
            F().firstTime.fraction==0 && (F().firstTime.flags&1));
        if(mutate)
        {
            F().menuId.value=E().menuId.value=43;F().mode=E().mode=77;
            F().firstTime.current=E().firstTime.current=22;
            F().savedTimeScale=E().savedTimeScale=2.5f;
            g_SessionOwner4510=owners[1].bytes;
        }
    }
    else if(mutate)F().savedTimeScale=E().savedTimeScale=-0.0f;
    if(failure==calls){g_AnimationTimeScale=9.0f;throw calls;}
}
void Example(unsigned int flags,bool change,int fail,bool missing=false)
{
    memset(owners,0xa5,sizeof(owners));memset(vms,0xa5,sizeof(vms));
    for(int i=0;i<3;++i)
    {
        vms[i].id=41+i;vms[i].marker018=&vms[i];vms[i].callback=Callback;
        nodes[i].vm=reinterpret_cast<AnimationBindingVmView *>(&vms[i]);nodes[i].next=i==2?0:&nodes[i+1];
    }
    AnimationBindingListsView *lists=reinterpret_cast<AnimationBindingListsView *>(g_RenderBatch);
    lists->first=&nodes[0];lists->second=0;
    F().firstTime.flags=flags;F().firstTime.scale=&otherScale;
    F().menuId.value=missing?0:41;F().backgroundId.value=missing?999:42;F().savedTimeScale=0.5f;
    g_AnimationTimeScale=1.0f;g_SessionOwner4510=owners[0].bytes;
    mutate=change;failure=fail;calls=0;
    memcpy(wanted,owners,sizeof(owners));memcpy(expectedVms,vms,sizeof(vms));
    E().mode=19;E().firstTime.previous=-1;E().firstTime.current=0;E().firstTime.fraction=0;
    if(!(flags&1)){E().firstTime.flags|=1;E().firstTime.scale=&g_AnimationTimeScale;}
    if(!missing)
    {
        if(fail!=1)expectedVms[1].event=1;
        if(!fail)expectedVms[change?2:0].event=1;
    }
    ++cases;bool caught=false;
    try{CloseReplayMenuAnimations(reinterpret_cast<SessionReplayOwnerView *>(owners[0].bytes));}
    catch(int value){assert(value==fail);caught=true;}
    assert(caught==(fail!=0) && calls==(missing?0:fail==1?1:2));
    assert(!memcmp(owners,wanted,sizeof(owners)) && !memcmp(vms,expectedVms,sizeof(vms)));
    float expectedScale=fail?9.0f:change?-0.0f:0.5f;
    assert(!memcmp(&g_AnimationTimeScale,&expectedScale,sizeof(float)));
    assert(g_SessionOwner4510==owners[change?1:0].bytes);
}
}

// The helper uses the actual event provider and lookup, never the interpreter.
int __stdcall ExecuteAnimationVm(AnimationVmView *){assert(false);return 0;}

int main()
{
    g_RenderBatch=static_cast<RenderBatchView *>(malloc(sizeof(AnimationBindingListsView)));
    assert(g_RenderBatch);memset(g_RenderBatch,0xa5,sizeof(AnimationBindingListsView));
    Example(0x80,false,0);Example(0x81,false,0);Example(0x81,true,0);
    Example(0x80,true,1);Example(0x81,true,2);Example(0x80,false,0,true);
    free(g_RenderBatch);
    printf("replay menu exit: %d actual event/lookup cases passed\n",cases);
    return 0;
}
