#include "RuntimeSurfaceCapture.hpp"
#include "RuntimeSurfaces.hpp"
#include "RuntimeDeviceState.hpp"
#include "AnimationRenderTargets.hpp"
#include "AnimationVmExecutionState.hpp"
#include "SceneRendererConstruction.hpp"
#include "AsciiSceneLifetime.hpp"
#include "ProjectedAnimation.hpp"
#include "FoggedAnimation.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
RandomStateView g_PrimaryRandomState={0x1234,0,0},g_TextRandomState={0x5678,0,0};
CameraVector g_AnimationExternalVector={0,0,0};
float g_AnimationTimeScale=1;
RenderVertex g_AnimationQuad[4];
static __declspec(noreturn) void UnexpectedMath(){abort();}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *,float){UnexpectedMath();}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *,float){UnexpectedMath();}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *,float){UnexpectedMath();}
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *,const D3DMATRIX *,const D3DMATRIX *){UnexpectedMath();}
extern "C" CameraVector *WINAPI D3DXVec3Project(CameraVector *,const CameraVector *,const D3DVIEWPORT9 *,const D3DMATRIX *,const D3DMATRIX *,const D3DMATRIX *){UnexpectedMath();}
extern "C" FogTransformVector *WINAPI D3DXVec3Transform(FogTransformVector *,const CameraVector *,const D3DMATRIX *){UnexpectedMath();}
namespace
{
RuntimeSurfaceCaptureView localRuntime,*runtime;
SceneRendererView *renderer;
SceneAnimationFileView files[3];AnimationDocumentTextureView rows[3][4];
AnimationChunkHeaderView headers[3];SceneAnimationVmView vms[5];
struct Command {AnimationVmInstruction instruction;AnimationVmOperand args[3];};
Command commands[3][2][2];unsigned char *scripts[3][83];
void *deviceMethods[119],*textureMethods[19],*surfaceMethods[3];
struct Device {void **methods;} devices[2];
struct Texture {void **methods;int id;} textures[4];
struct Surface {void **methods;int id;} surfaces[3];
bool failedPrimary,mutate;
int levels,backs,creates,textureReleases,surfaceReleases,states;
IDirect3DTexture9 *TextureAt(int i){return reinterpret_cast<IDirect3DTexture9 *>(textures+i);}
IDirect3DSurface9 *SurfaceAt(int i){return reinterpret_cast<IDirect3DSurface9 *>(surfaces+i);}
void Reset(bool separate)
{
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));memset(&localRuntime,0,sizeof(localRuntime));
    memset(renderer,0,sizeof(*renderer));memset(files,0,sizeof(files));memset(rows,0,sizeof(rows));
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);g_MainRuntime.d3dDevice=devices;
    runtime=separate?&localRuntime:reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime);
    runtime->device=reinterpret_cast<IDirect3DDevice9 *>(devices);runtime->animation=files;
    runtime->primaryVm=vms;runtime->secondaryVm=vms+1;runtime->overlayVm=vms+2;
    memset(&runtime->cameras[0],0x5a,sizeof(runtime->cameras[0]));
    memset(&runtime->cameras[2],0xa5,sizeof(runtime->cameras[2]));
    for(int f=0;f<3;++f)
    {
        files[f].data=headers+f;files[f].scripts=scripts[f];files[f].textures=rows[f];files[f].textureCount=4;files[f].index=f+1;
        rows[f][2].texture=TextureAt(f?1:0);rows[f][3].texture=TextureAt(f?3:2);
        rows[f][2].flags=rows[f][3].flags=1;
    }
    for(int i=0;i<5;++i)vms[i].Reset();
    failedPrimary=mutate=false;levels=backs=creates=textureReleases=surfaceReleases=states=0;
}
HRESULT WINAPI Level(IDirect3DTexture9 *self,UINT level,IDirect3DSurface9 **out)
{
    assert(!level && levels<2 && !backs);
    if(!levels)
    {
        assert(self==TextureAt(0) && out==&runtime->primarySurface);
        *out=failedPrimary?0:SurfaceAt(0);
        if(mutate)
        {
            runtime->animation=files+1;runtime->primaryVm=vms+3;
            runtime->device=reinterpret_cast<IDirect3DDevice9 *>(devices+1);
            memset(&runtime->cameras[0],0x3c,sizeof(runtime->cameras[0]));
        }
    }
    else
    {
        assert(self==TextureAt(mutate?3:2) && out==&runtime->secondarySurface);
        assert(vms[mutate?3:0].scriptId==81);
        *out=SurfaceAt(1);
        if(mutate){runtime->animation=files+2;runtime->secondaryVm=vms+4;}
    }
    ++levels;return E_FAIL;
}
HRESULT WINAPI Back(IDirect3DDevice9 *self,UINT swap,UINT index,D3DBACKBUFFER_TYPE type,IDirect3DSurface9 **out)
{
    assert(levels==2 && !backs && !swap && !index && type==D3DBACKBUFFER_TYPE_MONO && out==&runtime->backBuffer);
    assert(self==reinterpret_cast<IDirect3DDevice9 *>(devices+(mutate?1:0)));
    assert(vms[mutate?4:1].scriptId==82 && vms[2].scriptId==81);
    *out=SurfaceAt(2);++backs;return E_FAIL;
}
ULONG WINAPI ReleaseTexture(IDirect3DTexture9 *self)
{assert(self==TextureAt(0) || self==TextureAt(2));++textureReleases;return 7;}
ULONG WINAPI ReleaseSurface(IDirect3DSurface9 *self)
{assert(self==SurfaceAt(surfaceReleases));++surfaceReleases;return 9;}
HRESULT WINAPI Create(IDirect3DDevice9 *,UINT w,UINT h,UINT levels,DWORD usage,D3DFORMAT format,D3DPOOL pool,IDirect3DTexture9 **out,HANDLE *shared)
{
    assert(w==640 && h==480 && levels==1 && usage==D3DUSAGE_RENDERTARGET && format==D3DFMT_X8R8G8B8 && pool==D3DPOOL_DEFAULT && !shared && creates<2);
    assert(out==&rows[0][creates+2].texture);*out=TextureAt(creates?2:0);++creates;return E_FAIL;
}
HRESULT WINAPI Render(IDirect3DDevice9 *,D3DRENDERSTATETYPE,DWORD){++states;return E_FAIL;}
HRESULT WINAPI Stage(IDirect3DDevice9 *,DWORD stage,D3DTEXTURESTAGESTATETYPE,DWORD){assert(!stage);++states;return E_FAIL;}
HRESULT WINAPI Sampler(IDirect3DDevice9 *,DWORD stage,D3DSAMPLERSTATETYPE,DWORD){assert(!stage);++states;return E_FAIL;}
void Marker(SceneAnimationVmView *vm,int file,int script)
{
    assert(vm->file==files+file && vm->fileId==file+1 && vm->scriptId==script);
    assert(reinterpret_cast<AnimationVmExecutionView *>(vm)->integers[0]==(file+1)*100+script);
}
void CaptureExamples()
{
    for(int failure=0;failure<2;++failure)
    {
        Reset(true);failedPrimary=failure!=0;CaptureRuntimeSurfaces(runtime);
        assert(levels==2 && backs==1 && reinterpret_cast<SceneVmRegistryView *>(renderer)->executedScripts==3);
        Marker(vms,0,81);Marker(vms+1,0,82);Marker(vms+2,0,81);
        if(failure)assert(!memcmp(&runtime->cameras[0],&runtime->cameras[2],sizeof(runtime->cameras[0])));
        else
        {
            unsigned char untouched[sizeof(StagePerspectiveCameraView)];memset(untouched,0xa5,sizeof(untouched));
            assert(!memcmp(&runtime->cameras[2],untouched,sizeof(untouched)));
            CaptureRuntimeSurfaces(runtime);assert(levels==2 && backs==1);
        }
    }
    Reset(true);failedPrimary=mutate=true;CaptureRuntimeSurfaces(runtime);
    Marker(vms+3,1,81);Marker(vms+4,2,82);Marker(vms+2,2,81);
    assert(!vms[0].scriptStart && !vms[1].scriptStart && levels==2 && backs==1);
    assert(!memcmp(&runtime->cameras[0],&runtime->cameras[2],sizeof(runtime->cameras[0])));
    assert(g_MainRuntime.d3dDevice==devices && runtime->device==reinterpret_cast<IDirect3DDevice9 *>(devices+1));
}
void ResourceIntegration()
{
    Reset(false);renderer->files[0]=files;
    D3DPRESENT_PARAMETERS &p=*reinterpret_cast<D3DPRESENT_PARAMETERS *>(g_MainRuntime.unknown00c+0xe8);
    p.BackBufferWidth=640;p.BackBufferHeight=480;p.BackBufferFormat=D3DFMT_X8R8G8B8;
    ReleaseAnimationRenderTargets();assert(textureReleases==2 && !rows[0][2].texture && !rows[0][3].texture);
    RecreateAnimationRenderTargets();assert(creates==2 && rows[0][2].bytesPerPixel==4 && rows[0][3].bytesPerPixel==4);
    InitializeRuntimeDeviceState();assert(states==34 && renderer->blend==7 && renderer->geometry==0xff);
    CaptureRuntimeSurfaces(runtime);assert(levels==2 && backs==1);Marker(vms,0,81);Marker(vms+1,0,82);Marker(vms+2,0,81);
    ReleaseRuntimeSurfaces();assert(surfaceReleases==3 && !runtime->primarySurface && !runtime->secondarySurface && !runtime->backBuffer);
    ReleaseRuntimeSurfaces();assert(surfaceReleases==3);
}
}
int main()
{
    renderer=static_cast<SceneRendererView *>(calloc(1,sizeof(*renderer)));assert(renderer);
    for(int f=0;f<3;++f)for(int s=0;s<2;++s)
    {
        Command *c=commands[f][s];memset(c,0,2*sizeof(*c));c[0].instruction.opcode=6;c[0].instruction.byteSize=sizeof(*c);c[0].instruction.references=1;
        c[0].args[0].integer=10000;c[0].args[1].integer=(f+1)*100+81+s;
        c[1].instruction.byteSize=sizeof(*c);c[1].instruction.time=32767;
        scripts[f][81+s]=reinterpret_cast<unsigned char *>(c);
    }
    for(int i=0;i<2;++i)devices[i].methods=deviceMethods;
    for(int i=0;i<4;++i){textures[i].methods=textureMethods;textures[i].id=i;}
    for(int i=0;i<3;++i){surfaces[i].methods=surfaceMethods;surfaces[i].id=i;}
    deviceMethods[18]=reinterpret_cast<void *>(Back);deviceMethods[23]=reinterpret_cast<void *>(Create);
    deviceMethods[57]=reinterpret_cast<void *>(Render);deviceMethods[67]=reinterpret_cast<void *>(Stage);deviceMethods[69]=reinterpret_cast<void *>(Sampler);
    textureMethods[18]=reinterpret_cast<void *>(Level);textureMethods[2]=reinterpret_cast<void *>(ReleaseTexture);surfaceMethods[2]=reinterpret_cast<void *>(ReleaseSurface);
    CaptureExamples();ResourceIntegration();free(renderer);return 0;
}
