#pragma once
#include "SceneAnimationWorld.hpp"

struct ProjectedRendererView
{
    unsigned char unknown000[0x4b5140];
    D3DMATRIX world;
};
typedef char ProjectedRendererLayout[(offsetof(ProjectedRendererView,world)==0x4b5140)?1:-1];
extern "C" CameraVector *WINAPI D3DXVec3Project(CameraVector *,const CameraVector *,
    const D3DVIEWPORT9 *,const D3DMATRIX *,const D3DMATRIX *,const D3DMATRIX *);
float __stdcall SecondaryScriptSquareRoot(float);
