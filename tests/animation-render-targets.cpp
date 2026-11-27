#include "AnimationRenderTargets.hpp"
#include "AnimationDocument.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
namespace
{
AnimationDocumentSlotsView *a,*b;
AnimationDocumentView first,replacement,last;
AnimationDocumentTextureView rows[3],other[3],tail[1];
void *deviceMethods[119],*textureMethods[3];
struct Device {void **methods;} device;
struct Texture {void **methods;int id;} textures[4];
enum Action {None,ReplaceFile,ReplaceTable,Shrink,CreateMutation};
Action action;
int releases,creates;
D3DPRESENT_PARAMETERS &Presentation()
{return *reinterpret_cast<D3DPRESENT_PARAMETERS *>(g_MainRuntime.unknown00c+0xe8);}
IDirect3DTexture9 *TextureAt(int i){return reinterpret_cast<IDirect3DTexture9 *>(textures+i);}
void Reset()
{
    memset(a,0,sizeof(*a));memset(b,0,sizeof(*b));
    memset(&first,0,sizeof(first));memset(&replacement,0,sizeof(replacement));memset(&last,0,sizeof(last));
    memset(rows,0,sizeof(rows));memset(other,0,sizeof(other));memset(tail,0,sizeof(tail));
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));g_MainRuntime.d3dDevice=&device;g_RenderBatch=reinterpret_cast<RenderBatchView *>(a);
    a->files[0]=&first;first.textures=rows;first.textureCount=3;
    rows[0].flags=0x21;rows[0].texture=TextureAt(0);rows[0].bytesPerPixel=99;
    rows[1].flags=0x20;rows[1].texture=TextureAt(1);rows[1].bytesPerPixel=99;
    rows[2].flags=1;rows[2].bytesPerPixel=99;
    b->files[0]=&replacement;replacement.textures=other;replacement.textureCount=1;
    other[0].flags=1;other[0].texture=TextureAt(2);other[0].bytesPerPixel=77;
    Presentation().BackBufferWidth=640;Presentation().BackBufferHeight=480;Presentation().BackBufferFormat=D3DFMT_X8R8G8B8;
    action=None;releases=creates=0;
}
ULONG WINAPI Release(IDirect3DTexture9 *self)
{
    assert(self==TextureAt(0) || self==TextureAt(3));++releases;
    if(action==ReplaceFile){a->files[0]=&replacement;g_RenderBatch=reinterpret_cast<RenderBatchView *>(b);}
    if(action==ReplaceTable)first.textures=other;
    if(action==Shrink)first.textureCount=1;
    return 9;
}
HRESULT WINAPI Create(IDirect3DDevice9 *self,UINT width,UINT height,UINT levels,DWORD usage,D3DFORMAT format,D3DPOOL pool,IDirect3DTexture9 **out,HANDLE *shared)
{
    assert(self==reinterpret_cast<IDirect3DDevice9 *>(&device) && levels==1 && usage==D3DUSAGE_RENDERTARGET && pool==D3DPOOL_DEFAULT && !shared);
    if(action==CreateMutation)
    {
        assert(width==(creates?800:640) && height==(creates?600:480));
        assert(format==(creates?D3DFMT_A8R8G8B8:D3DFMT_X8R8G8B8));
        assert(out==(creates?&other[1].texture:&rows[0].texture));
        first.textures=other;first.textureCount=2;g_RenderBatch=reinterpret_cast<RenderBatchView *>(b);
        Presentation().BackBufferWidth=800;Presentation().BackBufferHeight=600;
        Presentation().BackBufferFormat=creates?D3DFMT_X8R8G8B8:D3DFMT_A8R8G8B8;
    }
    else assert(width==640 && height==480 && format==Presentation().BackBufferFormat);
    *out=TextureAt(creates++%4);return E_FAIL;
}
void ReleaseExamples()
{
    Reset();a->files[31]=&last;last.textures=tail;last.textureCount=1;tail[0].flags=1;tail[0].texture=TextureAt(3);
    ReleaseAnimationRenderTargets();
    assert(releases==2 && !rows[0].texture && !tail[0].texture && rows[1].texture==TextureAt(1));
    assert(rows[0].flags==0x21 && rows[0].bytesPerPixel==99);
    ReleaseAnimationRenderTargets();assert(releases==2);
    Reset();first.textureCount=1;action=ReplaceFile;ReleaseAnimationRenderTargets();
    assert(releases==1 && rows[0].texture==TextureAt(0) && !other[0].texture && g_RenderBatch==reinterpret_cast<RenderBatchView *>(b));
    Reset();first.textureCount=1;action=ReplaceTable;ReleaseAnimationRenderTargets();
    assert(releases==1 && rows[0].texture==TextureAt(0) && !other[0].texture);
    Reset();rows[2].texture=TextureAt(3);action=Shrink;ReleaseAnimationRenderTargets();
    assert(releases==1 && rows[2].texture==TextureAt(3));
    Reset();first.textureCount=-1;ReleaseAnimationRenderTargets();assert(!releases);
    first.textureCount=0;ReleaseAnimationRenderTargets();assert(!releases);
}
void RecreateExamples()
{
    Reset();a->files[31]=&last;last.textures=tail;last.textureCount=1;tail[0].flags=1;
    RecreateAnimationRenderTargets();
    assert(creates==3 && !releases && rows[0].texture==TextureAt(0) && rows[2].texture==TextureAt(1) && tail[0].texture==TextureAt(2));
    assert(rows[0].bytesPerPixel==4 && rows[2].bytesPerPixel==4 && tail[0].bytesPerPixel==4);
    assert(rows[1].texture==TextureAt(1) && rows[1].bytesPerPixel==99 && rows[0].flags==0x21);
    Reset();Presentation().BackBufferFormat=D3DFMT_A8R8G8B8;RecreateAnimationRenderTargets();
    assert(creates==2 && rows[0].bytesPerPixel==2 && rows[2].bytesPerPixel==2);
    Reset();action=CreateMutation;other[1].flags=0x41;RecreateAnimationRenderTargets();
    assert(creates==2 && !releases && rows[0].bytesPerPixel==2 && other[1].bytesPerPixel==4);
    assert(other[0].bytesPerPixel==77 && other[1].texture==TextureAt(1) && other[1].flags==0x41);
    assert(g_RenderBatch==reinterpret_cast<RenderBatchView *>(b));
    Reset();first.textureCount=-1;RecreateAnimationRenderTargets();assert(!creates);
    first.textureCount=0;RecreateAnimationRenderTargets();assert(!creates);
}
}
int main()
{
    a=static_cast<AnimationDocumentSlotsView *>(calloc(1,sizeof(*a)));b=static_cast<AnimationDocumentSlotsView *>(calloc(1,sizeof(*b)));assert(a && b);
    device.methods=deviceMethods;deviceMethods[23]=reinterpret_cast<void *>(Create);
    textureMethods[2]=reinterpret_cast<void *>(Release);
    for(int i=0;i<4;++i){textures[i].methods=textureMethods;textures[i].id=i;}
    ReleaseExamples();RecreateExamples();free(a);free(b);return 0;
}
