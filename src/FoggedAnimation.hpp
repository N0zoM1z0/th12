#pragma once
#include "ProjectedAnimation.hpp"
#include "StageTween.hpp"

struct FogTransformVector {float x,y,z,w;};
struct FogWorldVertex {CameraVector position;float u,v;};
struct FogRendererView
{
    unsigned char unknown000[0x4b5140];
    D3DMATRIX world;
    unsigned char unknown4b5180[0x4b5650-0x4b5180];
    FogWorldVertex vertices[4];
};
typedef char FogRendererLayout[(offsetof(FogRendererView,world)==0x4b5140 &&
    offsetof(FogRendererView,vertices)==0x4b5650 && sizeof(FogWorldVertex)==20 &&
    sizeof(FogTransformVector)==16)?1:-1];
extern "C" FogTransformVector *WINAPI D3DXVec3Transform(FogTransformVector *,const CameraVector *,const D3DMATRIX *);

namespace FoggedAnimation
{
__forceinline StagePerspectiveCameraView &ActiveCamera()
{return *reinterpret_cast<StagePerspectiveCameraView *>(StageRuntime(&g_MainRuntime).activeCamera);}
__forceinline CameraVector &CameraPosition(CameraView *camera)
{return reinterpret_cast<StageCameraVectorsView *>(camera)->position;}
__forceinline StageFogView &Fog()
{return *reinterpret_cast<StageFogView *>(&StageRuntime(&g_MainRuntime).cameras[0].fogStart);}
__forceinline unsigned int Scale(unsigned char value,unsigned char tint)
{unsigned int result=(static_cast<unsigned int>(value)*tint)>>7;return result>=256?255:result;}
}
