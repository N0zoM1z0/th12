#pragma once
#include "StageSceneDrawing.hpp"
#include "AnimationDrawingViews.hpp"
#include "RuntimeFog.hpp"

struct SceneVmGeometryView
{
    unsigned char unknown000[0x3fc];
    int pointCount;
    unsigned char unknown400[0x78];
    RenderVertex *vertices;
};
typedef char SceneVmGeometryLayout[(offsetof(SceneVmGeometryView,vertices)==0x478)?1:-1];
CameraVector *__stdcall GetSceneAnimationPosition(CameraVector *, const SceneAnimationVmView *);
HRESULT __stdcall EnableRuntimeFog(MainRuntimeView *);
int __stdcall DrawSceneAnimationVertexStrip(RenderBatchView *,SceneAnimationVmView *,const RenderVertex *,unsigned int);
int __stdcall DrawSceneAnimationVertexFan(RenderBatchView *,SceneAnimationVmView *,const RenderVertex *,unsigned int);

// Genuine logical helper inputs; private register assignments remain open.
int __stdcall DrawAdaptiveAnimationVm(RenderBatchView *,AnimationVmView *);
int __stdcall DrawAdaptiveUnroundedAnimationVm(RenderBatchView *,AnimationVmView *);
int __stdcall DrawBillboardAnimationVm(RenderBatchView *,AnimationVmView *);
int __stdcall DrawProjectedAnimationVm(RenderBatchView *,AnimationVmView *);
int __stdcall DrawFoggedBillboardAnimationVm(RenderBatchView *,AnimationVmView *);
int __stdcall DrawFoggedProjectedAnimationVm(RenderBatchView *,AnimationVmView *);
int __stdcall DrawWorldAnimationVm(RenderBatchView *,AnimationVmView *);
int __stdcall DrawScenePrimitive14(RenderBatchView *,unsigned int,float,float,float,float,float);
int __stdcall DrawScenePrimitive18(RenderBatchView *,unsigned int,unsigned int,float,float,float,float,float);
int __stdcall DrawScenePrimitive19(RenderBatchView *,unsigned int,float,float,float,float,float);
int __stdcall DrawScenePrimitive20(RenderBatchView *,unsigned int,unsigned int,float,float,float,float,float);
int __stdcall DrawScenePrimitive15(RenderBatchView *,unsigned int,float,float,float,float,int,unsigned int);
int __stdcall DrawScenePrimitive16(RenderBatchView *,float,float,float,float,int,unsigned int);
