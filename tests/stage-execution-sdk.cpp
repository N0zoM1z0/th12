// SDK boundary only: forward to the same DLL name imported by the canonical PE.
// Wine's implementation supplies test math; this is not native runtime parity.
#include "StageSceneDrawing.hpp"
#include "FoggedAnimation.hpp"
#include "AnimationTexture.hpp"
#include <assert.h>

namespace
{
FARPROC Math(const char *name)
{
    static HMODULE module=LoadLibraryA("d3dx9_40.dll");assert(module);
    FARPROC proc=GetProcAddress(module,name);assert(proc);return proc;
}
}
#define SDK(name,result,params,args) \
extern "C" result WINAPI name params \
{typedef result (WINAPI *Function) params;static Function function=reinterpret_cast<Function>(Math(#name));return function args;}
SDK(D3DXVec3Normalize,CameraVector *,(CameraVector *out,const CameraVector *value),(out,value))
SDK(D3DXMatrixLookAtLH,D3DMATRIX *,(D3DMATRIX *out,const CameraVector *eye,const CameraVector *at,const CameraVector *up),(out,eye,at,up))
SDK(D3DXMatrixPerspectiveFovLH,D3DMATRIX *,(D3DMATRIX *out,float fov,float aspect,float nearZ,float farZ),(out,fov,aspect,nearZ,farZ))
SDK(D3DXMatrixRotationX,D3DMATRIX *,(D3DMATRIX *out,float angle),(out,angle))
SDK(D3DXMatrixRotationY,D3DMATRIX *,(D3DMATRIX *out,float angle),(out,angle))
SDK(D3DXMatrixRotationZ,D3DMATRIX *,(D3DMATRIX *out,float angle),(out,angle))
SDK(D3DXMatrixMultiply,D3DMATRIX *,(D3DMATRIX *out,const D3DMATRIX *left,const D3DMATRIX *right),(out,left,right))
SDK(D3DXVec3Project,CameraVector *,(CameraVector *out,const CameraVector *value,const D3DVIEWPORT9 *viewport,const D3DMATRIX *projection,const D3DMATRIX *view,const D3DMATRIX *world),(out,value,viewport,projection,view,world))
SDK(D3DXVec3Transform,FogTransformVector *,(FogTransformVector *out,const CameraVector *value,const D3DMATRIX *matrix),(out,value,matrix))
SDK(D3DXMatrixTranslation,D3DMATRIX *,(D3DMATRIX *out,float x,float y,float z),(out,x,y,z))
SDK(D3DXVec3ProjectArray,CameraVector *,(CameraVector *out,unsigned int outStride,const CameraVector *value,unsigned int inStride,const D3DVIEWPORT9 *viewport,const D3DMATRIX *projection,const D3DMATRIX *view,const D3DMATRIX *world,unsigned int count),(out,outStride,value,inStride,viewport,projection,view,world,count))
SDK(D3DXCreateTexture,HRESULT,(IDirect3DDevice9 *device,UINT width,UINT height,UINT levels,DWORD usage,D3DFORMAT format,D3DPOOL pool,IDirect3DTexture9 **texture),(device,width,height,levels,usage,format,pool,texture))
SDK(D3DXCreateTextureFromFileInMemoryEx,HRESULT,(IDirect3DDevice9 *device,const void *data,UINT size,UINT width,UINT height,UINT levels,DWORD usage,D3DFORMAT format,D3DPOOL pool,DWORD filter,DWORD mipFilter,D3DCOLOR colorKey,D3DXIMAGE_INFO *info,PALETTEENTRY *palette,IDirect3DTexture9 **texture),(device,data,size,width,height,levels,usage,format,pool,filter,mipFilter,colorKey,info,palette,texture))
SDK(D3DXLoadSurfaceFromSurface,HRESULT,(IDirect3DSurface9 *destination,const PALETTEENTRY *destinationPalette,const RECT *destinationRect,IDirect3DSurface9 *source,const PALETTEENTRY *sourcePalette,const RECT *sourceRect,DWORD filter,D3DCOLOR colorKey),(destination,destinationPalette,destinationRect,source,sourcePalette,sourceRect,filter,colorKey))
SDK(D3DXLoadSurfaceFromMemory,HRESULT,(IDirect3DSurface9 *destination,const PALETTEENTRY *destinationPalette,const RECT *destinationRect,const void *sourceMemory,D3DFORMAT sourceFormat,UINT sourcePitch,const PALETTEENTRY *sourcePalette,const RECT *sourceRect,DWORD filter,D3DCOLOR colorKey),(destination,destinationPalette,destinationRect,sourceMemory,sourceFormat,sourcePitch,sourcePalette,sourceRect,filter,colorKey))
#undef SDK
