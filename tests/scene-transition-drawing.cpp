#include "SceneTransitionDrawing.hpp"
#include "SceneTransitionGradient.hpp"
#include "SceneRendererConstruction.hpp"
#include "MainRuntime.hpp"
#include "ChainRegistration.hpp"
#include <assert.h>
#include <new>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
namespace
{
SceneRendererView *renderers[3];SceneTransitionView *transition;
void *methods[119];struct Device {void **methods;} devices[3];
struct Event {char kind;unsigned int key,value;const void *device;};Event events[64];int eventCount;
SceneTransitionVertex submitted[4];
int rectangles,batches,viewports;
bool afterDraw,atRestore,atBatch,atViewport;
void Cache(int index,bool changed,bool flushed=false)
{
    unsigned char expected[24];memset(expected,0x5a,sizeof(expected));
    if(changed)
    {
        memset(expected+4,0,4);expected[8]=7;expected[9]=expected[10]=expected[11]=0xff;
        memset(expected+16,0,4);
    }
    if(flushed)expected[15]=1;
    assert(!memcmp(reinterpret_cast<unsigned char *>(renderers[index])+0x4b5638,expected,sizeof(expected)));
}
void Log(char kind,IDirect3DDevice9 *self,unsigned int key,unsigned int value)
{
    assert(eventCount<64 && self==g_MainRuntime.d3dDevice && !g_MainRuntime.criticalDepth[0]);
    Event &e=events[eventCount++];e.kind=kind;e.key=key;e.value=value;e.device=self;
}
HRESULT WINAPI Stage(IDirect3DDevice9 *self,DWORD stage,D3DTEXTURESTAGESTATETYPE key,DWORD value)
{
    assert(!stage);Log('T',self,key,value);
    if(rectangles && key==D3DTSS_ALPHAOP && value==D3DTOP_MODULATE && atRestore)
    {
        Cache(2,true);g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderers[1]);
        g_MainRuntime.d3dDevice=devices+1;atRestore=false;
    }
    return E_FAIL;
}
HRESULT WINAPI State(IDirect3DDevice9 *self,D3DRENDERSTATETYPE key,DWORD value)
{assert(key==D3DRS_DESTBLEND && value==D3DBLEND_INVSRCALPHA);Log('R',self,key,value);return E_FAIL;}
HRESULT WINAPI Fvf(IDirect3DDevice9 *self,DWORD value)
{assert(value==0x44 || value==0x144);Log('F',self,value,0);return E_FAIL;}
HRESULT WINAPI Draw(IDirect3DDevice9 *self,D3DPRIMITIVETYPE kind,UINT count,const void *data,UINT stride)
{
    assert(count==2);Log('D',self,kind,stride);
    if(stride==28)
    {
        assert(kind==D3DPT_TRIANGLELIST && data==renderers[0]->vertices);++batches;
        if(atBatch)
        {
            transition->alpha=0x55;transition->value0=0x00334455;
            g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderers[1]);g_MainRuntime.d3dDevice=devices+1;
        }
    }
    else
    {
        assert(kind==D3DPT_TRIANGLESTRIP && stride==20);memcpy(submitted,data,sizeof(submitted));++rectangles;
        if(afterDraw){g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderers[2]);g_MainRuntime.d3dDevice=devices+2;}
    }
    return E_FAIL;
}
HRESULT WINAPI Viewport(IDirect3DDevice9 *self,const D3DVIEWPORT9 *viewport)
{
    assert(viewport==reinterpret_cast<D3DVIEWPORT9 *>(reinterpret_cast<unsigned char *>(&g_MainRuntime)+0xdc));
    assert(!viewport->X && !viewport->Y && viewport->Width==640 && viewport->Height==480);
    assert(viewport->MinZ==0.125f && viewport->MaxZ==0.875f);Log('V',self,0,0);++viewports;
    if(atViewport)
    {
        transition->alpha=7;transition->value0=0x00123456;
        g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderers[1]);g_MainRuntime.d3dDevice=devices+1;
    }
    return E_FAIL;
}
void Reset()
{
    for(int i=0;i<3;++i)
    {
        memset(renderers[i],0,sizeof(*renderers[i]));
        memset(reinterpret_cast<unsigned char *>(renderers[i])+0x4b5638,0x5a,24);
        renderers[i]->nextVertex=renderers[i]->batchStart=renderers[i]->vertices;
    }
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));g_MainRuntime.d3dDevice=devices;
    D3DVIEWPORT9 &viewport=*reinterpret_cast<D3DVIEWPORT9 *>(reinterpret_cast<unsigned char *>(&g_MainRuntime)+0xdc);
    viewport.X=12;viewport.Y=34;viewport.Width=20;viewport.Height=30;viewport.MinZ=0.125f;viewport.MaxZ=0.875f;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderers[0]);
    transition->alpha=0x12;transition->value0=0xaa112233;transition->value1=0xcc445566;
    eventCount=rectangles=batches=viewports=0;afterDraw=atRestore=atBatch=atViewport=false;
}
void Quad(float left,float top,float right,float bottom,unsigned int color)
{
    assert(rectangles==1);
    const float xs[]={left,right,left,right},ys[]={top,top,bottom,bottom};
    for(int i=0;i<4;++i)assert(submitted[i].position.x==xs[i] && submitted[i].position.y==ys[i] && submitted[i].position.z==0 && submitted[i].rhw==1 && submitted[i].color==color);
}
void Direct()
{
    Reset();SceneTransitionRectangle rectangle={-2,-3,10,12};DrawSceneTransitionRectangle(&rectangle,0x12345678);
    Quad(-2,-3,10,12,0x12345678);Cache(0,true);
    const Event expected[]={{'T',4,2,0},{'T',1,2,0},{'T',5,0,0},{'T',2,0,0},{'R',20,6,0},
        {'F',0x44,0,0},{'D',5,20,0},{'T',4,4,0},{'T',1,4,0},{'T',5,2,0},{'T',2,2,0}};
    assert(eventCount==11);
    for(int i=0;i<11;++i)assert(events[i].kind==expected[i].kind && events[i].key==expected[i].key && events[i].value==expected[i].value);
    Reset();afterDraw=atRestore=true;DrawSceneTransitionRectangle(&rectangle,0xabcdef01);
    Quad(-2,-3,10,12,0xabcdef01);Cache(0,false);Cache(1,false);Cache(2,true);
    assert(events[7].device==devices+2 && events[8].device==devices+1 && g_MainRuntime.d3dDevice==devices+1);
}
void Gradient()
{
    const unsigned int colors[] = {0x11223344, 0x55667788, 0x99aabbcc, 0xddeeff00};
    SceneTransitionRectangle rectangle = {-2, -3, 10, 12};
    const float xs[] = {-2, 10, -2, 10}, ys[] = {-3, -3, 12, 12};
    const Event expected[] = {{'T',4,2,0},{'T',1,2,0},{'T',5,0,0},{'T',2,0,0},
        {'R',20,6,0},{'F',0x44,0,0},{'D',5,20,0},{'T',4,4,0},{'T',1,4,0},{'T',5,2,0},{'T',2,2,0}};
    for (int mode = 0; mode < 3; ++mode)
    {
        Reset();
        afterDraw = atRestore = mode == 1;
        if (mode == 2)
        {
            atBatch = true;
            renderers[0]->quadCount = 1;
            renderers[0]->nextVertex = renderers[0]->vertices + 6;
        }
        DrawSceneTransitionGradient(&rectangle, colors[0], colors[1], colors[2], colors[3]);
        assert(rectangles == 1 && !viewports);
        for (int i = 0; i < 4; ++i)
            assert(submitted[i].position.x == xs[i] && submitted[i].position.y == ys[i] &&
                submitted[i].position.z == 0 && submitted[i].rhw == 1 && submitted[i].color == colors[i]);
        int start = eventCount - 11;
        assert(start >= 0);
        for (int i = 0; i < 11; ++i)
            assert(events[start+i].kind == expected[i].kind &&
                events[start+i].key == expected[i].key && events[start+i].value == expected[i].value);
        if (mode == 0)
        {
            assert(eventCount == 11 && !batches); Cache(0,true);
        }
        else if (mode == 1)
        {
            Cache(0,false); Cache(1,false); Cache(2,true);
            assert(events[start+7].device == devices+2 && events[start+8].device == devices+1);
        }
        else
        {
            assert(batches == 1 && !renderers[0]->quadCount);
            assert(renderers[0]->batchStart == renderers[0]->nextVertex);
            Cache(0,false,true); Cache(1,true);
            assert(events[start].device == devices+1);
        }
    }
}
void Callbacks()
{
    ChainCallback callbacks[]={DrawSceneTransitionViewportCallback,DrawSceneTransitionInsetCallback,
        DrawSceneTransitionFullscreenCallback,DrawSceneTransitionInsetSecondaryCallback,DrawSceneTransitionAlternateCallback};
    for(int i=0;i<5;++i)
    {
        Reset();assert(callbacks[i](transition)==1);
        bool full=i==0 || i==2;Quad(full?0:32,full?0:16,full?640:416,full?480:464,i==4?0x12445566:0xba112233);
        assert(viewports==(i==0?1:0));Cache(0,true);
    }
    Reset();atViewport=true;assert(DrawSceneTransitionViewportCallback(transition)==1);
    Quad(0,0,640,480,0x07123456);Cache(0,false);Cache(1,true);
    Reset();atBatch=true;renderers[0]->quadCount=1;renderers[0]->nextVertex=renderers[0]->vertices+6;
    assert(DrawSceneTransitionFullscreenCallback(transition)==1 && batches==1);
    Quad(0,0,640,480,0xba112233);assert(transition->alpha==0x55 && transition->value0==0x00334455);
    assert(!renderers[0]->quadCount && renderers[0]->batchStart==renderers[0]->nextVertex && reinterpret_cast<RenderBatchView *>(renderers[0])->drawCalls==1);
    Cache(0,false,true);Cache(1,true);
    Reset();transition->alpha=-1;transition->value0=0;assert(DrawSceneTransitionInsetCallback(transition)==1);Quad(32,16,416,464,0xff000000);
    Reset();transition->alpha=0;transition->value0=0;assert(DrawSceneTransitionInsetCallback(transition)==1);Quad(32,16,416,464,0);
}
void Registered(bool locking)
{
    Reset();ChainManagerView manager;memset(&manager,0,sizeof(manager));
    manager.updateHead.link.element=&manager.updateHead;manager.drawHead.link.element=&manager.drawHead;g_ChainManager=&manager;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);g_MainRuntime.flags=locking?0x8000:0;
    ChainCallback callbacks[]={DrawSceneTransitionViewportCallback,DrawSceneTransitionInsetCallback,
        DrawSceneTransitionFullscreenCallback,DrawSceneTransitionInsetSecondaryCallback,DrawSceneTransitionAlternateCallback};
    for(int i=0;i<5;++i)
    {
        ChainElement *element=new ChainElement;memset(element,0,sizeof(*element));
        element->flags=3;element->link.element=element;element->context=transition;element->SetCallback(callbacks[i]);
        AddToDrawChain(element,11+i);
    }
    assert(ExecuteDrawChain()==5 && rectangles==5 && viewports==1 && !batches && !g_MainRuntime.criticalDepth[0]);
    assert(submitted[0].position.x==32 && submitted[3].position.y==464 && submitted[0].color==0x12445566);
    while(manager.drawHead.link.next)UnregisterChainElement(&manager,manager.drawHead.link.next->element);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);g_ChainManager=0;
}
}
int main()
{
    for(int i=0;i<3;++i){renderers[i]=static_cast<SceneRendererView *>(calloc(1,sizeof(SceneRendererView)));assert(renderers[i]);devices[i].methods=methods;}
    void *storage=operator new(sizeof(SceneTransitionView));memset(storage,0,sizeof(SceneTransitionView));transition=new(storage) SceneTransitionView;
    methods[57]=reinterpret_cast<void *>(State);methods[67]=reinterpret_cast<void *>(Stage);
    methods[89]=reinterpret_cast<void *>(Fvf);methods[83]=reinterpret_cast<void *>(Draw);methods[47]=reinterpret_cast<void *>(Viewport);
    Direct();Gradient();Callbacks();Registered(false);Registered(true);delete transition;for(int i=0;i<3;++i)free(renderers[i]);return 0;
}
