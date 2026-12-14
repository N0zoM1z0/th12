#include "ScenePrimitives.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
namespace
{
RenderBatchView *a,*b;
ScenePrimitiveVertex *base;
void *methods[119];struct Device {void **methods;} device;
struct Event {char kind;const void *receiver;unsigned int key,value;};Event events[128];int eventCount;
struct Submission {D3DPRIMITIVETYPE type;UINT count;const void *pointer;ScenePrimitiveVertex vertices[10];};Submission submissions[4];int draws;
bool redirectFlush,flipGlobal;
ScenePrimitiveRendererView &Buffer(RenderBatchView *r){return *reinterpret_cast<ScenePrimitiveRendererView *>(r);}
AnimationDrawRendererView &State(RenderBatchView *r){return *reinterpret_cast<AnimationDrawRendererView *>(r);}
void Log(char kind,const void *receiver=0,unsigned int key=0,unsigned int value=0)
{assert(eventCount<128);events[eventCount].kind=kind;events[eventCount].receiver=receiver;events[eventCount].key=key;events[eventCount++].value=value;}
void Near(float value,float expected){assert(fabs(value-expected)<0.0001f);}
void Reset()
{
    memset(a,0,sizeof(ScenePrimitiveRendererView));memset(b,0,sizeof(ScenePrimitiveRendererView));
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));g_MainRuntime.d3dDevice=&device;g_RenderBatch=b;
    base=reinterpret_cast<ScenePrimitiveVertex *>(reinterpret_cast<unsigned char *>(a)+0x8356b0);
    Buffer(a).next=base;Buffer(b).next=reinterpret_cast<ScenePrimitiveVertex *>(reinterpret_cast<unsigned char *>(b)+0x8356b0);
    eventCount=draws=0;redirectFlush=flipGlobal=false;
}
HRESULT WINAPI SetState(IDirect3DDevice9 *,D3DRENDERSTATETYPE key,DWORD value)
{assert(key==D3DRS_ZWRITEENABLE && value==FALSE);Log('Z');return E_FAIL;}
HRESULT WINAPI SetStage(IDirect3DDevice9 *,DWORD stage,D3DTEXTURESTAGESTATETYPE key,DWORD value)
{assert(!stage);Log('G',0,key,value);if(flipGlobal && key==D3DTSS_ALPHAOP)g_RenderBatch=a;return E_FAIL;}
HRESULT WINAPI SetFvf(IDirect3DDevice9 *,DWORD value){assert(value==0x44);Log('V');return E_FAIL;}
HRESULT WINAPI DrawUp(IDirect3DDevice9 *,D3DPRIMITIVETYPE type,UINT count,const void *vertices,UINT stride)
{
    assert(draws<4 && stride==20);Submission &s=submissions[draws++];s.type=type;s.count=count;s.pointer=vertices;
    unsigned int length=type==D3DPT_LINESTRIP?count+1:count+2;
    assert(length<=10);memcpy(s.vertices,vertices,length*sizeof(ScenePrimitiveVertex));Log('D',vertices,type,count);return E_FAIL;
}
void Vertex(const ScenePrimitiveVertex &v,float x,float y,unsigned int color)
{Near(v.position.x,x);Near(v.position.y,y);assert(v.z==0 && v.rhw==1 && v.color==color);}
void Rectangles()
{
    Reset();b->textureStageMode=7;a->textureStageMode=9;State(a).geometry=3;
    assert(DrawScenePrimitive14(a,0x80402010,100,200,8,4,0)==0);
    assert(draws==1 && submissions[0].type==D3DPT_TRIANGLESTRIP && submissions[0].count==2 && submissions[0].pointer==base);
    Vertex(base[0],104,202,0x80402010);Vertex(base[1],96,202,0x80402010);
    Vertex(base[2],104,198,0x80402010);Vertex(base[3],96,198,0x80402010);
    assert(Buffer(a).next==base+4 && a->drawCalls==1 && !b->drawCalls && b->textureStageMode==0 && a->textureStageMode==9 && State(a).geometry==1);
    assert(eventCount==8 && events[0].kind=='F' && events[0].receiver==b && events[1].kind=='Z');
    assert(events[2].key==D3DTSS_ALPHAOP && events[2].value==D3DTOP_SELECTARG2 && events[3].key==D3DTSS_COLOROP);
    assert(events[4].key==D3DTSS_ALPHAARG2 && events[4].value==D3DTA_DIFFUSE && events[5].key==D3DTSS_COLORARG2 && events[6].kind=='V');
    eventCount=0;DrawScenePrimitive18(a,0x11112222,0x33334444,0,0,8,4,1.5707963267948966f);
    assert(eventCount==4 && draws==2 && events[0].kind=='F' && events[1].kind=='Z' && events[2].kind=='V');
    Vertex(base[4],-2,4,0x11112222);Vertex(base[5],-2,-4,0x33334444);
    Vertex(base[6],2,4,0x11112222);Vertex(base[7],2,-4,0x33334444);
    Reset();DrawScenePrimitive19(a,0x83123456,0,0,8,4,0);
    assert(draws==2 && a->drawCalls==2 && Buffer(a).next==base+8);
    Vertex(submissions[0].vertices[0],4.5f,2.5f,0x41123456);Vertex(submissions[1].vertices[0],4,2,0x83123456);
    Reset();DrawScenePrimitive20(a,0x81123456,0xff654321,0,0,8,4,0);
    assert(draws==2);assert(submissions[0].vertices[0].color==0x40123456 && submissions[0].vertices[1].color==0x7f654321);
    assert(submissions[1].vertices[0].color==0x81123456 && submissions[1].vertices[1].color==0xff654321);
    Reset();redirectFlush=true;DrawScenePrimitive14(a,7,0,0,8,4,0);
    assert(base[0].color==7 && submissions[0].pointer==base+8 && Buffer(a).next==base+12);
    Reset();flipGlobal=true;b->textureStageMode=7;a->textureStageMode=9;DrawScenePrimitive14(a,7,0,0,8,4,0);
    assert(g_RenderBatch==a && a->textureStageMode==0 && b->textureStageMode==7);
}
void Circles()
{
    Reset();DrawScenePrimitive15(a,0x11223344,10,20,2,0,4,0x55667788);
    assert(draws==1 && submissions[0].type==D3DPT_TRIANGLEFAN && submissions[0].count==4 && Buffer(a).next==base+6 && a->drawCalls==1);
    Vertex(base[0],10,20,0x11223344);Vertex(base[1],12,20,0x55667788);Vertex(base[2],10,22,0x55667788);
    Vertex(base[3],8,20,0x55667788);Vertex(base[4],10,18,0x55667788);Vertex(base[5],12,20,0x55667788);
    assert(events[0].kind=='F' && events[1].kind=='Z');
    Reset();DrawScenePrimitive16(a,10,20,2,0,4,0x12345678);
    assert(draws==1 && submissions[0].type==D3DPT_LINESTRIP && submissions[0].count==4 && Buffer(a).next==base+5 && a->drawCalls==1);
    Vertex(base[0],12,20,0x12345678);Vertex(base[1],10,22,0x12345678);Vertex(base[4],12,20,0x12345678);
    for(int i=0;i<eventCount;++i)assert(events[i].kind!='F' && events[i].kind!='Z');
    Reset();ScenePrimitiveVertex *end=reinterpret_cast<ScenePrimitiveVertex *>(&Buffer(a).next);Buffer(a).next=end-5;
    assert(DrawScenePrimitive16(a,0,0,1,0,4,7)==0 && !draws && !eventCount && Buffer(a).next==end-5 && !a->drawCalls);
    Buffer(a).next=end-6;DrawScenePrimitive16(a,0,0,1,0,4,7);assert(draws==1 && Buffer(a).next==end-1);
    const int counts[]={1,2,3,7,9};
    for(unsigned int i=0;i<sizeof(counts)/sizeof(counts[0]);++i)
    {
        Reset();
        int count=counts[i];
        float angle=0.375f;
        float step=static_cast<float>(static_cast<double>(6.28318530717958647692f)/count);
        memset(base,0xa5,(count+2)*sizeof(*base));
        ScenePrimitiveVertex guard;memcpy(&guard,base+count+1,sizeof(guard));
        assert(DrawScenePrimitive16(a,7.25f,-2.5f,3.0f,angle,count,0xaabbccdd)==0);
        assert(draws==1 && submissions[0].count==static_cast<unsigned int>(count));
        assert(submissions[0].pointer==base && Buffer(a).next==base+count+1 && a->drawCalls==1);
        for(int j=0;j<=count;++j)
        {
            ScenePrimitivePoint expected;expected.SetPolar(angle,3.0f);
            Vertex(base[j],7.25f+expected.x,expected.y-2.5f,0xaabbccdd);
            angle=AddAngles(angle,step);
        }
        assert(!memcmp(base+count+1,&guard,sizeof(guard)));
    }
    ScenePrimitivePoint point;point.SetPolar(0,-3);Near(point.x,-3);Near(point.y,0);
    point.SetPolar(1.5707963267948966f,3);Near(point.x,0);Near(point.y,3);
}
void Polylines()
{
    ScenePrimitivePoint points[]={{1,2},{3,4},{5,6}};unsigned int colors[]={0x11223344,0x55667788,0x99aabbcc};
    Reset();ScenePrimitiveVertex *start=Buffer(b).next;b->textureStageMode=4;
    assert(DrawScenePolyline(points,colors,3)==0 && draws==1 && submissions[0].type==D3DPT_LINESTRIP && submissions[0].count==2);
    for(int i=0;i<3;++i)Vertex(start[i],points[i].x,points[i].y,colors[i]);
    assert(Buffer(b).next==start+3 && b->drawCalls==1 && !a->drawCalls && !b->textureStageMode && State(b).geometry==1);
    for(int j=0;j<eventCount;++j)assert(events[j].kind!='F' && events[j].kind!='Z');
    Reset();ScenePrimitiveVertex *end=reinterpret_cast<ScenePrimitiveVertex *>(&Buffer(b).next);Buffer(b).next=end-4;
    DrawScenePolyline(points,colors,3);assert(!draws && !eventCount && !b->drawCalls);
    Reset();DrawScenePolyline(0,0,0);assert(draws==1 && submissions[0].count==0xffffffffu && b->drawCalls==1);
    Reset();flipGlobal=true;b->textureStageMode=7;a->textureStageMode=9;
    DrawScenePolyline(points,colors,3);assert(g_RenderBatch==a && !a->textureStageMode && b->textureStageMode==7 && b->drawCalls==1 && State(b).geometry==1);
}
}
void __stdcall FlushRenderBatch(RenderBatchView *renderer)
{Log('F',renderer);if(redirectFlush)Buffer(a).next=base+8;}
int main()
{
    a=static_cast<RenderBatchView *>(calloc(1,sizeof(ScenePrimitiveRendererView)));b=static_cast<RenderBatchView *>(calloc(1,sizeof(ScenePrimitiveRendererView)));assert(a && b);
    device.methods=methods;methods[57]=reinterpret_cast<void *>(SetState);methods[67]=reinterpret_cast<void *>(SetStage);
    methods[89]=reinterpret_cast<void *>(SetFvf);methods[83]=reinterpret_cast<void *>(DrawUp);
    Rectangles();Circles();Polylines();free(a);free(b);return 0;
}
