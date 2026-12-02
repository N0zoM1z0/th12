#pragma once
#include "TitleSceneLifetime.hpp"

// Native RTTI identifies AsciiInf : TaskInf. Unreviewed fields stay opaque.
struct AsciiSceneView : RuntimeTaskView
{
    ChainElement *updateChain, *drawChain;
    SceneAnimationVmView primaryVm, secondaryVm;
    unsigned char unknown0097c[0x18f80 - 0x97c];
    int selectedIndex;
    float scaleX, scaleY;
    unsigned int unknown18f8c;
    unsigned int unknown18f90;
    unsigned char unknown18f94[0x10];
    int mode, alignment, digits;
    unsigned int unknown18fb0;
    void *transitionFile;
    unsigned int unknown18fb8, transitionVmId;
    ChainElement *overlayChain;
    AsciiSceneView();
    ~AsciiSceneView();
    int Initialize();
    virtual unsigned int AllocationSize();
    void QueueText(const CameraVector *position, const char *text);
    void QueueTextFormat(const CameraVector *position, const char *format, ...);
    void QueueSmallTextFormat(const CameraVector *position, const char *format, ...);
    void DrawTextFormat(const CameraVector *position, const char *format, ...);
};
typedef char AsciiSceneLayout[(sizeof(AsciiSceneView) == 0x18fc4 &&
    offsetof(AsciiSceneView, primaryVm) == 0x14 &&
    offsetof(AsciiSceneView, secondaryVm) == 0x4c8 &&
    offsetof(AsciiSceneView, selectedIndex) == 0x18f80 &&
    offsetof(AsciiSceneView, mode) == 0x18fa4 &&
    offsetof(AsciiSceneView, overlayChain) == 0x18fc0) ? 1 : -1];
extern AsciiSceneView *g_AsciiScene;
AsciiSceneView *CreateAsciiScene();
