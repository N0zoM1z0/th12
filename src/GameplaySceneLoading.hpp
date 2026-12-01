#pragma once
#include "GameplaySceneLifetime.hpp"

struct GameplaySceneLoadFieldsView
{
    unsigned char unknown000[0x4e4];
    AnimationVmId signVm;
    void *signFile;
    int signStage, textStage, frame;
};
typedef char GameplaySceneLoadLayout[(sizeof(GameplaySceneLoadFieldsView) == sizeof(GameplaySceneView) &&
    offsetof(GameplaySceneLoadFieldsView, signFile) == 0x4e8 &&
    offsetof(GameplaySceneLoadFieldsView, signStage) == 0x4ec &&
    offsetof(GameplaySceneLoadFieldsView, textStage) == 0x4f0) ? 1 : -1];

struct GameplayLoaderRuntimeView
{
    unsigned char unknown000[0x200];
    unsigned int settings;
    unsigned char unknown204[0x558 - 0x204];
    int mode;
    unsigned char unknown55c[0x588 - 0x55c];
    AnimationDocumentView *textFile;
};
typedef char GameplayLoaderRuntimeLayout[(
    offsetof(GameplayLoaderRuntimeView, settings) == 0x200 &&
    offsetof(GameplayLoaderRuntimeView, mode) == 0x558 &&
    offsetof(GameplayLoaderRuntimeView, textFile) == 0x588) ? 1 : -1];

unsigned __stdcall GameplaySceneLoadThread();
