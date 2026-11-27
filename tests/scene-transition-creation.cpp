#include "SceneTransitionCreation.hpp"
#include "SceneTransitionUpdate.hpp"
#include "SceneTransitionDrawing.hpp"
#include "SceneRendererConstruction.hpp"
#include "StageSceneDrawing.hpp"
#include "StageTween.hpp"
#include "RuntimeSceneOwners.hpp"
#include "Random.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
RenderBatchView *g_RenderBatch;
unsigned int g_EndingAuxiliary;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
RandomStateView g_TextRandomState;
float g_AnimationTimeScale=1;
namespace
{
ChainManagerView manager;
SceneRendererView *renderer;
void *methods[119];struct Device {void **methods;} device;
struct Session {unsigned char unknown[0x60];unsigned int flags;} session;
SceneTransitionVertex submitted[4];int draws,viewports;
void OutsideLock(){assert(!g_MainRuntime.criticalDepth[0]);}
HRESULT WINAPI Stage(IDirect3DDevice9 *,DWORD,D3DTEXTURESTAGESTATETYPE,DWORD)
{OutsideLock();return E_FAIL;}
HRESULT WINAPI State(IDirect3DDevice9 *,D3DRENDERSTATETYPE,DWORD)
{OutsideLock();return E_FAIL;}
HRESULT WINAPI Fvf(IDirect3DDevice9 *,DWORD value)
{OutsideLock();assert(value==0x44);return E_FAIL;}
HRESULT WINAPI Draw(IDirect3DDevice9 *,D3DPRIMITIVETYPE kind,UINT count,const void *data,UINT stride)
{
    OutsideLock();assert(kind==D3DPT_TRIANGLESTRIP && count==2 && stride==20);
    memcpy(submitted,data,sizeof(submitted));++draws;return E_FAIL;
}
HRESULT WINAPI Viewport(IDirect3DDevice9 *,const D3DVIEWPORT9 *view)
{
    OutsideLock();assert(!view->X && !view->Y && view->Width==640 && view->Height==480);
    assert(view->MinZ==0.125f && view->MaxZ==0.875f);++viewports;return E_FAIL;
}
void Reset(bool locking)
{
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
    assert(!g_MainRuntime.criticalDepth[0] && !g_MainRuntime.criticalDepth[10]);
    memset(&manager,0,sizeof(manager));manager.updateHead.link.element=&manager.updateHead;
    manager.drawHead.link.element=&manager.drawHead;g_ChainManager=&manager;
    g_MainRuntime.flags=locking?0x8000:0;g_EndingAuxiliary=0;g_MainRuntime.d3dDevice=&device;
    g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&session);
    session.flags=0;g_TextRandomState.seed=1;g_TextRandomState.calls=0;
    memset(renderer,0,sizeof(*renderer));renderer->nextVertex=renderer->batchStart=renderer->vertices;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
    D3DVIEWPORT9 &viewport=*reinterpret_cast<D3DVIEWPORT9 *>(reinterpret_cast<unsigned char *>(&g_MainRuntime)+0xdc);
    viewport.X=17;viewport.Y=19;viewport.Width=4;viewport.Height=5;viewport.MinZ=0.125f;viewport.MaxZ=0.875f;
    draws=viewports=0;
}
void Element(ChainElement *e,SceneTransitionView *self,ChainCallback callback,int priority,bool update)
{
    assert(e && e->callback==callback && e->context==self && e->priority==priority && (e->flags&3)==3);
    assert(!e->unknown0c && e->auxiliaryCallback==(update?ReleaseSceneTransitionCallback:0));
    assert(e->link.element==e && !e->link.next);
    assert(e->link.previous==(update?&manager.updateHead.link:&manager.drawHead.link));
}
void Modes(bool locking)
{
    ChainCallback updates[]={UpdateSceneTransitionDecreasingAlphaCallback,UpdateSceneTransitionLinearShakeCallback,
        UpdateSceneTransitionIncreasingAlphaCallback,UpdateSceneTransitionDecreasingAlphaCallback,
        UpdateSceneTransitionRepeatingAlphaCallback,UpdateSceneTransitionIncreasingAlphaCallback,
        UpdateSceneTransitionPulseCallback,UpdateSceneTransitionPulseCallback,UpdateSceneTransitionEnvelopeShakeCallback};
    ChainCallback drawing[]={DrawSceneTransitionViewportCallback,0,DrawSceneTransitionInsetCallback,
        DrawSceneTransitionInsetCallback,DrawSceneTransitionAlternateCallback,DrawSceneTransitionViewportCallback,
        DrawSceneTransitionFullscreenCallback,DrawSceneTransitionInsetSecondaryCallback,0};
    for(int kind=0;kind<9;++kind)
    {
        Reset(locking);int value1=kind==4?static_cast<int>(0xc8000003):3;
        SceneTransitionView *v=static_cast<SceneTransitionView *>(CreateStageTransition(kind,6,2,value1,4,77+kind));
        assert(v && v->flags==2 && !v->unknown004 && !v->unknown014 && !v->phase);
        assert(v->kind==kind && v->duration==6 && v->value0==2 && v->value1==static_cast<unsigned int>(value1) && v->value2==4);
        assert(v->alpha==(kind==3?255:0));
        assert(v->time.previous==-1 && !v->time.current && v->time.fraction==0 && v->time.flags==1 && v->time.scale==&g_AnimationTimeScale);
        Element(v->updateChain,v,updates[kind],14,true);
        assert(manager.updateHead.link.next==&v->updateChain->link);
        if(drawing[kind])
        {
            Element(v->drawChain,v,drawing[kind],77+kind,false);
            assert(ExecuteDrawChain()==1 && draws==1);
            bool inset=kind==2 || kind==3 || kind==4 || kind==7;
            assert(submitted[0].position.x==(inset?32.0f:0.0f) && submitted[0].position.y==(inset?16.0f:0.0f));
            assert(submitted[3].position.x==(inset?416.0f:640.0f) && submitted[3].position.y==(inset?464.0f:480.0f));
            assert(submitted[0].color==(kind==3?0xff000002u:kind==4?3u:2u));
            assert(viewports==((kind==0 || kind==5)?1:0));
        }
        else assert(!v->drawChain && !manager.drawHead.link.next && ExecuteDrawChain()==0);
        assert(manager.ExecuteUpdateChain()==1 && v->time.previous==0 && v->time.current==1);
        if(kind==1 || kind==8)assert(g_TextRandomState.calls==4 && g_TextRandomState.seed==0x7c40);
        else assert(!g_TextRandomState.calls);
        delete v;assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
    }
}
void Finish(bool locking)
{
    Reset(locking);CreateStageTransition(3,0,0,0,0,11);
    assert(manager.ExecuteUpdateChain()==1 && !manager.updateHead.link.next && !manager.drawHead.link.next);
    Reset(locking);
    SceneTransitionView *v=static_cast<SceneTransitionView *>(CreateStageTransition(4,0,1,static_cast<int>(0xc8000000),0,11));
    assert(manager.ExecuteUpdateChain()==1 && !manager.updateHead.link.next && manager.drawHead.link.next);
    assert(!v->value0 && !v->alpha);v->updateChain=0;delete v;
    assert(!manager.drawHead.link.next);
    Reset(locking);v=new SceneTransitionView;memset(v,0xa5,sizeof(*v));
    v->updateChain=v->drawChain=0;v->time.flags=0x81;float scale=0.5f;v->time.scale=&scale;
    v->alpha=19;InitializeSceneTransition(v,1,9,-2,3,4,99);
    assert(v->alpha==19 && v->flags==0xa5a5a5a5 && v->unknown004==0xa5a5a5a5);
    assert(v->time.flags==0x81 && v->time.scale==&scale && v->time.previous==-1 && !v->time.current && !v->time.fraction);
    assert(v->value0==static_cast<unsigned int>(-2) && !v->drawChain);delete v;
}
}
int main()
{
    renderer=static_cast<SceneRendererView *>(malloc(sizeof(SceneRendererView)));assert(renderer);
    device.methods=methods;methods[57]=reinterpret_cast<void *>(State);methods[67]=reinterpret_cast<void *>(Stage);
    methods[89]=reinterpret_cast<void *>(Fvf);methods[83]=reinterpret_cast<void *>(Draw);methods[47]=reinterpret_cast<void *>(Viewport);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    for(int locking=0;locking<2;++locking){Modes(locking!=0);Finish(locking!=0);}
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);
    free(renderer);return 0;
}
