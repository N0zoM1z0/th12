#include "ReplayEndMenu.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "TitleAnimationSlotLookup.hpp"
#include "TitleSceneLifetime.hpp"
#include "SceneAnimationVm.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "RuntimeSceneOwners.hpp"
#include "SoundQueue.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
SoundManagerQueueView g_SoundManagerQueue;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
void *g_SessionOwner4510;
float g_AnimationTimeScale;
unsigned int g_RuntimeSceneLoading;
extern const char g_ReplayMenuResumeCommand[]="UnPause";

namespace
{
union OwnerStorage { double align;unsigned char bytes[0x2e0]; } owners[2];
union VmStorage { double align;unsigned char bytes[sizeof(SceneAnimationVmView)]; } vms[3];
RuntimeSessionUpdateView sessions[2],expectedSessions[2];
unsigned char expectedOwners[sizeof(owners)],expectedVms[sizeof(vms)];
AnimationBindingNodeView published,expectedPublished;
SoundManagerQueueView expectedSound;
unsigned char *renderer,*expectedRenderer;
const size_t rendererBytes=sizeof(AnimationBindingListsView);
int cases,order,failure;bool mutate;
SessionReplayOwnerView *Owner(int i=0){return reinterpret_cast<SessionReplayOwnerView *>(owners[i].bytes);}
ReplayEndMenuFieldsView &Fields(int i=0){return *reinterpret_cast<ReplayEndMenuFieldsView *>(owners[i].bytes);}
SceneAnimationVmView *Vm(int i){return reinterpret_cast<SceneAnimationVmView *>(vms[i].bytes);}
void Restore(unsigned int flags,float savedScale,unsigned int savedLoading,bool change,int fail)
{
    memset(owners,0xa5,sizeof(owners));memset(sessions,0xa5,sizeof(sessions));
    memset(&g_SoundManagerQueue,0x55,sizeof(g_SoundManagerQueue));
    sessions[0].flags=flags;g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&sessions[0]);
    g_SessionOwner4510=Owner(1);Fields().savedTimeScale=savedScale;Fields().savedLoading=savedLoading;
    g_AnimationTimeScale=1.0f;g_RuntimeSceneLoading=0;
    order=0;failure=fail;mutate=change;
    memcpy(expectedOwners,owners,sizeof(owners));memcpy(expectedSessions,sessions,sizeof(sessions));expectedSound=g_SoundManagerQueue;
    expectedSessions[0].flags&=~0x10u;
    ReplayEndMenuFieldsView *expectedFields=reinterpret_cast<ReplayEndMenuFieldsView *>(expectedOwners);
    if(change)
    {
        expectedFields->savedTimeScale=-0.0f;expectedFields->savedLoading=0x12345678;
        if(fail!=1){expectedFields->savedTimeScale=2.5f;expectedFields->savedLoading=0x87654321;}
    }
    ++cases;bool caught=false;
    try{Owner()->RestorePausedSession();}catch(int code){assert(code==fail);caught=true;}
    assert(caught==(fail!=0) && order==(fail==1?1:2));
    assert(!memcmp(expectedOwners,owners,sizeof(owners)) && !memcmp(expectedSessions,sessions,sizeof(sessions)));
    assert(!memcmp(&expectedSound,&g_SoundManagerQueue,sizeof(expectedSound)));
    float expectedScale=fail?1.0f:expectedFields->savedTimeScale;
    assert(!memcmp(&g_AnimationTimeScale,&expectedScale,sizeof(float)));
    assert(g_RuntimeSceneLoading==(fail?0:expectedFields->savedLoading));
    assert(g_SessionOwner4510==Owner(change?0:1));
    assert(g_SecondaryDialogueSession==reinterpret_cast<SecondaryDialogueSessionView *>(&sessions[change?1:0]));
}
void SetupLookup(bool second=false)
{
    memset(renderer,0xa5,rendererBytes);memset(vms,0xa5,sizeof(vms));
    for(int i=0;i<3;++i)
    {
        Vm(i)->id=41+i;Vm(i)->scriptId=static_cast<short>(i==0?91:i==1?-32768:101);
        Vm(i)->drawNode.vm=Vm(i);Vm(i)->drawNode.next=i==2?0:&Vm(i+1)->drawNode;
    }
    published.vm=reinterpret_cast<AnimationBindingVmView *>(Vm(0));published.next=0;
    AnimationBindingListsView *lists=reinterpret_cast<AnimationBindingListsView *>(renderer);
    lists->first=second?0:&published;lists->second=second?&published:0;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
}
void Lookup(int script,unsigned int expected,bool second=false,bool alias=false,bool duplicate=false)
{
    SetupLookup(second);if(duplicate)Vm(1)->scriptId=91;
    unsigned int id=41;unsigned int *input=alias?&Vm(0)->id:&id;
    memcpy(expectedRenderer,renderer,rendererBytes);memcpy(expectedVms,vms,sizeof(vms));expectedPublished=published;
    ++cases;assert(FindSecondaryAnimationByScript(input,script).value==expected && *input==41);
    assert(!memcmp(expectedRenderer,renderer,rendererBytes) && !memcmp(expectedVms,vms,sizeof(vms)));
    assert(!memcmp(&expectedPublished,&published,sizeof(published)) && g_RenderBatch==reinterpret_cast<RenderBatchView *>(renderer));
}
// The native missing-ID path clears the caller's ID, then faults on node+10h.
// Use an isolated SEH boundary so that this observation never becomes a guard.
void MissingLookup(unsigned int initial)
{
    unsigned int id=initial;bool caught=false;
    __try{FindSecondaryAnimationByScript(&id,91);}
    __except(GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION?EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH)
    {caught=true;}
    ++cases;assert(caught && id==0);
}
}

// Observation fixtures for the two sound boundaries, not game implementations.
void __cdecl ResumeSessionSoundEffects()
{
    assert(++order==1 && !(sessions[0].flags&0x10u));
    assert(g_AnimationTimeScale==1.0f && g_RuntimeSceneLoading==0);
    if(mutate)
    {
        g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&sessions[1]);
        g_SessionOwner4510=Owner(0);Fields().savedTimeScale=-0.0f;Fields().savedLoading=0x12345678;
    }
    if(failure==1)throw 1;
}
void __stdcall EnqueueSoundCommand(SoundManagerQueueView *queue,int opcode,int value,const char *text)
{
    assert(++order==2 && queue==&g_SoundManagerQueue && opcode==7 && value==0 && text==g_ReplayMenuResumeCommand);
    assert(!strcmp(text,"UnPause") && g_AnimationTimeScale==1.0f && g_RuntimeSceneLoading==0);
    if(mutate){Fields().savedTimeScale=2.5f;Fields().savedLoading=0x87654321;}
    if(failure==2)throw 2;
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Restore(0,0.25f,0xabcdef01,false,0);Restore(0x10,-0.0f,0,false,0);
    Restore(0xffffffff,3.0f,0xffffffff,false,0);Restore(0xa5a5a5a5,0.0f,7,false,0);
    Restore(0x10,0.5f,9,true,0);Restore(0xffffffff,0.5f,9,true,1);Restore(0xffffffff,0.5f,9,true,2);
    renderer=static_cast<unsigned char *>(malloc(rendererBytes));expectedRenderer=static_cast<unsigned char *>(malloc(rendererBytes));assert(renderer && expectedRenderer);
    Lookup(91,41);Lookup(-32768,42);Lookup(101,43,true);Lookup(-1,41);
    Lookup(92,0);Lookup(65535,0);Lookup(-32768,42,true,true);
    Lookup(91,41,false,false,true);
    SetupLookup();Vm(0)->drawNode.next=0;unsigned int id=41;++cases;
    assert(!FindSecondaryAnimationByScript(&id,101).value && id==41);
    SetupLookup();MissingLookup(999);MissingLookup(0);
    SetupLookup(true);
    TitleSceneView *title=static_cast<TitleSceneView *>(calloc(1,sizeof(TitleSceneView)));
    assert(title);
    unsigned int *ids=reinterpret_cast<unsigned int *>(title->unknown2c8);
    ids[1]=111;ids[2]=41;ids[3]=333;
    ++cases;assert(FindTitleAnimationSlotScript(2,title,-32768).value==42);
    ++cases;assert(FindTitleAnimationSlotScript(2,title,-1).value==41);
    ++cases;assert(FindTitleAnimationSlotScript(2,title,92).value==0);
    assert(ids[1]==111 && ids[2]==41 && ids[3]==333);
    free(title);
    free(expectedRenderer);free(renderer);
    printf("Replay menu restore/script-lookup protocols passed (%d cases)\n",cases);
    return 0;
}
