#include "SceneTransitionUpdate.hpp"
#include "StageTween.hpp"
#include "StageSceneDrawing.hpp"
#include "RuntimeSceneOwners.hpp"
#include "ChainRegistration.hpp"
#include "Random.hpp"
#include <assert.h>
#include <float.h>
#include <new>
#include <string.h>

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
unsigned int g_EndingAuxiliary;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
RandomStateView g_TextRandomState;
float g_AnimationTimeScale=1;
namespace
{
struct Session {unsigned char unknown[0x60];unsigned int flags;} session;
ChainManagerView manager;
CameraView &Camera(){return StageRuntime(&g_MainRuntime).cameras[2].view;}
void Reset(bool locking=false)
{
    assert(!g_MainRuntime.criticalDepth[0] && !g_MainRuntime.criticalDepth[10]);
    memset(&manager,0,sizeof(manager));manager.updateHead.link.element=&manager.updateHead;
    manager.drawHead.link.element=&manager.drawHead;g_ChainManager=&manager;
    g_MainRuntime.flags=locking?0x8000:0;g_EndingAuxiliary=0;g_SecondaryDialogueSession=0;
    memset(&session,0,sizeof(session));memset(&g_TextRandomState,0,sizeof(g_TextRandomState));
    g_AnimationTimeScale=1;Camera().offsetX=111;Camera().offsetY=222;
}
void Prepare(SceneTransitionView &view,int duration,int frame=0)
{
    // Fresh synthetic input; no chain owns this object yet.
    memset(&view,0,sizeof(view));view.duration=duration;SetStageTimer(&view.time,frame);
}
void Alpha()
{
    Reset();SceneTransitionView v;Prepare(v,4,1);
    assert(UpdateSceneTransitionDecreasingAlphaCallback(&v)==1 && v.alpha==191 && v.time.current==2);
    SetStageTimer(&v.time,4);
    assert(UpdateSceneTransitionDecreasingAlphaCallback(&v)==7 && v.alpha==0 && v.time.current==4);
    Prepare(v,0);v.alpha=91;
    assert(UpdateSceneTransitionDecreasingAlphaCallback(&v)==7 && v.alpha==91);
    Prepare(v,4,-1);
    assert(UpdateSceneTransitionDecreasingAlphaCallback(&v)==1 && v.alpha==318);
    g_EndingAuxiliary=1;v.alpha=123;
    assert(UpdateSceneTransitionDecreasingAlphaCallback(&v)==7 && v.alpha==123 && v.time.current==0);
    Reset();Prepare(v,4,1);
    assert(UpdateSceneTransitionIncreasingAlphaCallback(&v)==1 && v.alpha==63 && v.time.current==2);
    g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&session);
    const unsigned int paused[]={1,4,5};
    for(unsigned int i=0;i<3;++i)
    {
        session.flags=paused[i];SetStageTimer(&v.time,1);v.alpha=0;
        assert(UpdateSceneTransitionIncreasingAlphaCallback(&v)==1 && v.alpha==63 && v.time.current==1);
    }
    session.flags=2;
    assert(UpdateSceneTransitionIncreasingAlphaCallback(&v)==1 && v.time.current==2);
    SetStageTimer(&v.time,4);
    assert(UpdateSceneTransitionIncreasingAlphaCallback(&v)==1 && v.alpha==255 && v.time.current==5);
    assert(UpdateSceneTransitionIncreasingAlphaCallback(&v)==1 && v.time.current==6);
    assert(UpdateSceneTransitionIncreasingAlphaCallback(&v)==7 && v.time.current==6);
    Prepare(v,0);v.alpha=91;
    assert(UpdateSceneTransitionIncreasingAlphaCallback(&v)==1 && v.alpha==91 && v.time.current==1);
    assert(UpdateSceneTransitionIncreasingAlphaCallback(&v)==1 && v.time.current==2);
    assert(UpdateSceneTransitionIncreasingAlphaCallback(&v)==7 && v.time.current==2);
    g_EndingAuxiliary=1;Prepare(v,4,1);v.alpha=19;
    assert(UpdateSceneTransitionIncreasingAlphaCallback(&v)==7 && v.alpha==19 && v.time.current==1);
}
void Pulse()
{
    Reset();SceneTransitionView v;Prepare(v,4,4);g_EndingAuxiliary=1;
    assert(UpdateSceneTransitionPulseCallback(&v)==1 && v.alpha==128 && v.time.current==5);
    v.alpha=77;
    assert(UpdateSceneTransitionPulseCallback(&v)==1 && v.alpha==77 && v.time.current==6);
    v.phase=1;SetStageTimer(&v.time,4);
    assert(UpdateSceneTransitionPulseCallback(&v)==1 && v.alpha==64 && v.time.current==5);
    SetStageTimer(&v.time,8);
    assert(UpdateSceneTransitionPulseCallback(&v)==1 && v.alpha==0 && v.time.current==9);
    assert(UpdateSceneTransitionPulseCallback(&v)==7 && v.time.current==9);
}
void Repeating()
{
    Reset();SceneTransitionView v;
    const unsigned int modes[]={_RC_NEAR,_RC_DOWN,_RC_UP,_RC_CHOP};
    unsigned int saved=_control87(0,0);
    for(unsigned int i=0;i<4;++i)
    {
        Prepare(v,3,1);v.value1=0xc8000000;v.value0=2;
        _control87(modes[i],_MCW_RC);
        assert(UpdateSceneTransitionRepeatingAlphaCallback(&v)==1 && v.alpha==134 && v.time.current==2);
        assert((_control87(0,0)&_MCW_RC)==modes[i]);
    }
    _control87(saved,_MCW_RC);
    SetStageTimer(&v.time,3);
    assert(UpdateSceneTransitionRepeatingAlphaCallback(&v)==1 && v.value0==1 && v.alpha==0 && v.time.current==1);
    SetStageTimer(&v.time,3);
    assert(UpdateSceneTransitionRepeatingAlphaCallback(&v)==0 && v.value0==0 && v.time.current==3);
    v.value0=9;g_EndingAuxiliary=1;
    assert(UpdateSceneTransitionRepeatingAlphaCallback(&v)==0 && v.value0==9 && v.time.current==3);
}
void Seed(unsigned short seed)
{g_TextRandomState.seed=seed;g_TextRandomState.calls=0;Camera().offsetX=111;Camera().offsetY=222;}
void Offsets(float x,float y,unsigned short finalSeed)
{
    assert(Camera().offsetX==x && Camera().offsetY==y && g_TextRandomState.calls==4 && g_TextRandomState.seed==finalSeed);
    assert(!g_MainRuntime.criticalDepth[10]);
}
void Shake(bool locking)
{
    Reset(locking);SceneTransitionView v;Prepare(v,8);v.value0=2;v.value1=10;Seed(0);
    assert(UpdateSceneTransitionLinearShakeCallback(&v)==1 && v.time.current==1);Offsets(-3,0,0x7d40);
    SetStageTimer(&v.time,3);Seed(1);
    assert(UpdateSceneTransitionLinearShakeCallback(&v)==1);Offsets(6,6,0x7c40);
    v.value0=static_cast<unsigned int>(-6);v.value1=2;SetStageTimer(&v.time,3);Seed(2);
    assert(UpdateSceneTransitionLinearShakeCallback(&v)==1);Offsets(0,2,0x7b40);
    SetStageTimer(&v.time,7);Seed(1);
    assert(UpdateSceneTransitionLinearShakeCallback(&v)==7 && v.time.current==8);
    assert(!g_TextRandomState.calls && Camera().offsetX==111 && Camera().offsetY==222);
    Prepare(v,3,1);v.time.fraction=1.5f;g_AnimationTimeScale=0;v.value1=16777217;Seed(1);
    assert(UpdateSceneTransitionLinearShakeCallback(&v)==1);Offsets(8388609,8388609,0x7c40);
    g_EndingAuxiliary=1;Seed(1);int frame=v.time.current;
    assert(UpdateSceneTransitionLinearShakeCallback(&v)==7 && v.time.current==frame && !g_TextRandomState.calls);

    Reset(locking);Prepare(v,8);v.value0=4;v.value1=2;v.value2=4;
    assert(UpdateSceneTransitionEnvelopeShakeCallback(&v)==1 && !v.time.current && !g_TextRandomState.calls);
    g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&session);
    const unsigned int blocked[]={1,2,4,0x10,0x20,0x40};
    for(unsigned int i=0;i<6;++i)
    {
        session.flags=blocked[i];Seed(1);
        assert(UpdateSceneTransitionEnvelopeShakeCallback(&v)==1 && !v.time.current && !g_TextRandomState.calls);
    }
    session.flags=8;Seed(1);
    assert(UpdateSceneTransitionEnvelopeShakeCallback(&v)==1 && v.time.current==1);Offsets(2,2,0x7c40);
    session.flags=0x80;SetStageTimer(&v.time,3);Seed(3);
    assert(UpdateSceneTransitionEnvelopeShakeCallback(&v)==1);Offsets(-8,8,0xb243);
    session.flags=0;SetStageTimer(&v.time,5);Seed(0x1234);
    assert(UpdateSceneTransitionEnvelopeShakeCallback(&v)==1);Offsets(-8,8,0xd9a6);
    SetStageTimer(&v.time,7);Seed(1);
    assert(UpdateSceneTransitionEnvelopeShakeCallback(&v)==1);Offsets(4,4,0x7c40);
    SetStageTimer(&v.time,9);Seed(1);
    assert(UpdateSceneTransitionEnvelopeShakeCallback(&v)==7 && v.time.current==10);
    assert(!g_TextRandomState.calls && Camera().offsetX==111 && Camera().offsetY==222);
    g_EndingAuxiliary=1;SetStageTimer(&v.time,0);
    assert(UpdateSceneTransitionEnvelopeShakeCallback(&v)==7 && !v.time.current);
}
int __fastcall Draw(void *){return 1;}
void Registered(bool locking,bool repeating)
{
    Reset(locking);void *storage=operator new(sizeof(SceneTransitionView));memset(storage,0,sizeof(SceneTransitionView));
    SceneTransitionView *v=new(storage) SceneTransitionView;Prepare(*v,4,4);v->value0=1;
    v->updateChain=new ChainElement;v->drawChain=new ChainElement;
    memset(v->updateChain,0,sizeof(ChainElement));memset(v->drawChain,0,sizeof(ChainElement));
    v->updateChain->SetCallback(repeating?UpdateSceneTransitionRepeatingAlphaCallback:UpdateSceneTransitionDecreasingAlphaCallback);
    v->updateChain->auxiliaryCallback=ReleaseSceneTransitionCallback;v->drawChain->SetCallback(Draw);
    v->updateChain->context=v->drawChain->context=v;v->updateChain->flags=v->drawChain->flags=3;
    v->updateChain->link.element=v->updateChain;v->drawChain->link.element=v->drawChain;
    AddToUpdateChain(v->updateChain,14);AddToDrawChain(v->drawChain,11);
    assert(manager.ExecuteUpdateChain()==1 && !manager.updateHead.link.next && !g_MainRuntime.criticalDepth[0]);
    if(repeating)
    {
        assert(manager.drawHead.link.next && !v->value0 && !v->alpha && v->time.current==4);
        // Return zero removed the owned update element; it did not release v.
        v->updateChain=0;delete v;
    }
    assert(!manager.drawHead.link.next && !g_MainRuntime.criticalDepth[0]);
}
}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    Alpha();Pulse();Repeating();
    for(int locking=0;locking<2;++locking){Shake(locking!=0);Registered(locking!=0,false);Registered(locking!=0,true);}
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);return 0;
}
