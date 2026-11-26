#include "StageSceneObjects.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

struct StageTestRuntimeView
{ MainRuntimeView runtime;unsigned char tail[sizeof(StageRuntimeView)-sizeof(MainRuntimeView)]; };
StageTestRuntimeView g_StageTestRuntime;
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=?g_StageTestRuntime@@3UStageTestRuntimeView@@A")
RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale=1.0f;
namespace
{
StageSceneObjectView object;
StagePerspectiveCameraView camera;
CameraVector offset,outputs[16],inputs[16];
const StagePerspectiveCameraView *expectedCamera;
D3DMATRIX *translation;
int translations,projections,draws,flushes;
void *methods[119];struct Device {void **methods;} device;
float NaN(){union {unsigned int bits;float value;} u;u.bits=0x7fc00000;return u.value;}
void Fill(float x=100,float y=100,float z=0.5f)
{for(int i=0;i<16;++i){outputs[i].x=x;outputs[i].y=y;outputs[i].z=z;}}
void Reset()
{
    memset(&object,0,sizeof(object));memset(&camera,0,sizeof(camera));memset(&offset,0,sizeof(offset));
    memset(&g_StageTestRuntime,0,sizeof(g_StageTestRuntime));g_MainRuntime.d3dDevice=&device;
    expectedCamera=&camera;translations=projections=draws=flushes=0;translation=0;Fill();
}
int Cull(float limit=100000.0f)
{return CullStageSceneObject(&object,&offset,limit,&camera);}
void GeometryExamples()
{
    Reset();object.position.x=20;object.position.y=30;object.position.z=40;
    object.extents.x=8;object.extents.y=12;object.extents.z=20;
    offset.x=1;offset.y=2;offset.z=3;
    camera.view.viewport.X=12;camera.view.viewport.Y=14;
    camera.view.viewport.Width=384;camera.view.viewport.Height=448;
    StageCameraVectorsView &vectors=*reinterpret_cast<StageCameraVectorsView *>(&camera.view);
    vectors.position=object.position;vectors.eyeOffset=offset;
    assert(Cull(0)==0 && translations==1 && projections==1);
    const CameraVector expected[16]={
        {24,36,50},{24,36,30},{24,24,50},{24,24,30},
        {16,36,50},{16,36,30},{16,24,50},{16,24,30},
        {20,24,30},{20,36,30},{20,24,50},{20,36,50},
        {20,24,40},{20,36,40},{20,24,35},{20,36,45}
    };
    assert(memcmp(inputs,expected,sizeof(expected))==0);
}
void DistanceExamples()
{
    Reset();object.position.x=3;object.position.y=4;
    assert(Cull(25)==0 && projections==1);
    translations=projections=0;assert(Cull(24.99f)==1 && !translations && !projections);
    Reset();assert(Cull(-1)==1 && !translations && !projections);
    // The native unordered distance/limit comparison does not reject early.
    Reset();assert(Cull(NaN())==0 && projections==1);
    Reset();object.position.x=NaN();assert(Cull(0)==0 && projections==1);
    // Native stores center and eye coordinates as float before subtracting.
    Reset();object.position.x=16777216.0f;offset.x=1;
    reinterpret_cast<StageCameraVectorsView *>(&camera.view)->position.x=16777216.0f;
    assert(Cull(0)==0 && projections==1);
    Reset();object.position.x=16777216.0f;
    StageCameraVectorsView &v=*reinterpret_cast<StageCameraVectorsView *>(&camera.view);
    v.position.x=16777216.0f;v.eyeOffset.x=1;
    assert(Cull(0)==0 && projections==1);
}
void DepthAndBoundsExamples()
{
    Reset();Fill(100,100,2);assert(Cull()==1);
    // Every sample, including the four added TH12 points, can admit the object.
    for(int i=0;i<16;++i)
    {
        Fill(100,100,2);outputs[i].z=0;
        assert(Cull()==0);outputs[i].z=1;assert(Cull()==0);
        outputs[i].z=-0.01f;assert(Cull()==1);
        outputs[i].z=1.01f;assert(Cull()==1);
        outputs[i].z=NaN();assert(Cull()==1);
    }
    Fill(32,100);assert(Cull()==0);Fill(31.99f,100);assert(Cull()==1);Fill(32.01f,100);assert(Cull()==0);
    Fill(416,100);assert(Cull()==0);Fill(416.01f,100);assert(Cull()==1);Fill(415.99f,100);assert(Cull()==0);
    Fill(100,16);assert(Cull()==0);Fill(100,15.99f);assert(Cull()==1);Fill(100,16.01f);assert(Cull()==0);
    Fill(100,464);assert(Cull()==0);Fill(100,464.01f);assert(Cull()==1);Fill(100,463.99f);assert(Cull()==0);
    // Intersection is with the aggregate box, not individual point membership.
    Fill(100,100,2);outputs[0].x=10;outputs[0].z=0.5f;outputs[1].x=500;outputs[1].z=0.5f;
    assert(Cull()==0);
    // Ordered, independent min/max updates ignore NaNs rather than poisoning min.
    Fill(100,100,2);outputs[0].x=NaN();outputs[0].z=0.5f;outputs[1].z=0.5f;assert(Cull()==0);
    Fill(100,100,2);outputs[0].y=NaN();outputs[0].z=0.5f;outputs[1].z=0.5f;assert(Cull()==0);
    Fill(NaN(),NaN(),0.5f);assert(Cull()==1);
}
HRESULT WINAPI State(IDirect3DDevice9 *,D3DRENDERSTATETYPE,DWORD){return S_OK;}
HRESULT WINAPI Viewport(IDirect3DDevice9 *,const D3DVIEWPORT9 *value)
{assert(value==&StageRuntime(&g_MainRuntime).activeCamera->viewport);return S_OK;}
HRESULT WINAPI Transform(IDirect3DDevice9 *,D3DTRANSFORMSTATETYPE,const D3DMATRIX *){return S_OK;}
void LayerExamples()
{
    Reset();StageSceneStorageView *stage=static_cast<StageSceneStorageView *>(calloc(1,sizeof(StageSceneStorageView)));assert(stage);
    struct ObjectWithCommands {StageSceneObjectView header;StageScenePrimitiveView command;short end;} blob;
    memset(&blob,0,sizeof(blob));blob.header.layer=2;blob.command.byteSize=sizeof(blob.command);blob.end=-1;
    StageSceneObjectView *table[1]={&blob.header};StageSceneInstanceView instances[2];memset(instances,0,sizeof(instances));
    instances[0].offset.x=3;instances[0].offset.y=4;instances[1].objectIndex=-1;
    SceneAnimationVmView vm;vm.Reset();stage->objectVms=&vm;stage->objects=table;
    stage->instances=reinterpret_cast<unsigned char *>(instances);
    StagePerspectiveCameraView &runtime=StageRuntime(&g_MainRuntime).cameras[2];
    StageCameraVectorsView &vectors=*reinterpret_cast<StageCameraVectorsView *>(&runtime.view);
    vectors.targetOffset.z=10;vectors.up.y=1;vectors.fieldOfView=0.8f;
    runtime.view.viewport.Width=384;runtime.view.viewport.Height=448;expectedCamera=&runtime;
    stage->distanceSquared=0;assert(DrawStageSceneLayer(stage,2)==0 && !draws && !projections);
    assert(StageCounters(stage).rejectedObjects==1 && !(instances[0].flags&1));
    stage->distanceSquared=25;assert(DrawStageSceneLayer(stage,2)==0 && draws==1 && projections==1);
    assert(StageCounters(stage).acceptedObjects==1 && StageCounters(stage).drawnPrimitives==1 && (instances[0].flags&1));
    Fill(32,100);DrawStageSceneLayer(stage,2);assert(draws==2 && StageCounters(stage).acceptedObjects==2);
    Fill(31.99f,100);DrawStageSceneLayer(stage,2);assert(draws==2 && StageCounters(stage).rejectedObjects==2);
    assert(reinterpret_cast<StageLayerRenderFlagView *>(g_RenderBatch)->enabled==1 && flushes>0);free(stage);
}
}
extern "C" D3DMATRIX *WINAPI D3DXMatrixTranslation(D3DMATRIX *out,float x,float y,float z)
{
    for(int row=0;row<4;++row)for(int col=0;col<4;++col)assert(out->m[row][col]==(row==col?1.0f:0.0f));
    ++translations;translation=out;out->_41=x;out->_42=y;out->_43=z;return out;
}
extern "C" CameraVector *WINAPI D3DXVec3ProjectArray(CameraVector *out,unsigned int outputStride,
    const CameraVector *source,unsigned int sourceStride,const D3DVIEWPORT9 *viewport,
    const D3DMATRIX *projection,const D3DMATRIX *view,const D3DMATRIX *world,unsigned int count)
{
    assert(count==16 && outputStride==sizeof(CameraVector) && sourceStride==sizeof(CameraVector));
    assert(viewport==&expectedCamera->view.viewport && projection==&expectedCamera->view.projection && view==&expectedCamera->view.view && world==translation);
    ++projections;memcpy(inputs,source,sizeof(inputs));memcpy(out,outputs,sizeof(outputs));return out;
}
extern "C" D3DMATRIX *WINAPI D3DXMatrixLookAtLH(D3DMATRIX *out,const CameraVector *,const CameraVector *,const CameraVector *)
{memset(out,0,sizeof(*out));return out;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixPerspectiveFovLH(D3DMATRIX *out,float,float,float,float)
{memset(out,0,sizeof(*out));return out;}
extern "C" CameraVector *WINAPI D3DXVec3Normalize(CameraVector *out,const CameraVector *input)
{
    float length=static_cast<float>(sqrt(input->x*input->x+input->y*input->y+input->z*input->z));
    CameraVector value={0,0,0};if(length){value.x=input->x/length;value.y=input->y/length;value.z=input->z/length;}*out=value;return out;
}
void __stdcall FlushRenderBatch(RenderBatchView *){++flushes;}
int __stdcall DrawSceneAnimationVm(RenderBatchView *,SceneAnimationVmView *){++draws;return 1;}
int main()
{
    memset(methods,0,sizeof(methods));methods[44]=reinterpret_cast<void *>(Transform);
    methods[47]=reinterpret_cast<void *>(Viewport);methods[57]=reinterpret_cast<void *>(State);device.methods=methods;
    g_RenderBatch=static_cast<RenderBatchView *>(calloc(1,sizeof(StageRenderTintView)));assert(g_RenderBatch);
    GeometryExamples();DistanceExamples();DepthAndBoundsExamples();LayerExamples();free(g_RenderBatch);return 0;
}
