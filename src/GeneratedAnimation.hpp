#pragma once
#include "CameraVector.hpp"
#include "Random.hpp"
#include <stddef.h>

struct AnimationVmPolarPair
{
    float x, y;
    void SetPolar(float angle, float radius);
};
struct GeneratedAnimationPolarPair
{
    float x, y;
    void SetPolar(float angle, float radius);
};
struct GeneratedAnimationVertex
{
    GeneratedAnimationPolarPair position;
    float z, rhw;
    unsigned int color;
    float u, v;
};
struct GeneratedAnimationStorage
{
    GeneratedAnimationVertex vertices[33];
    unsigned char unknown39c[4];
    float radii[33], radiusChanges[32];
    float textureDrift, secondaryTextureDrift;
    unsigned char unknown4ac[4];
};
struct GeneratedAnimationVmView;
typedef int (GeneratedAnimationVmView::*GeneratedAnimationCallback)();
struct GeneratedAnimationVmView
{
    unsigned char unknown000[0x3bc];
    unsigned int color;
    unsigned char unknown3c0[0x424 - 0x3c0];
    CameraVector position, offset;
    unsigned char unknown43c[0x478 - 0x43c];
    GeneratedAnimationStorage *generated;
    unsigned char unknown47c[0x488 - 0x47c];
    GeneratedAnimationCallback updateCallback, drawCallback;
    int UpdateGeneratedVertices();
    int DrawGeneratedVertices();
};
typedef char GeneratedAnimationLayout[
    (sizeof(GeneratedAnimationVertex) == 0x1c &&
     sizeof(GeneratedAnimationStorage) == 0x4b0 &&
     offsetof(GeneratedAnimationStorage, radii) == 0x3a0 &&
     offsetof(GeneratedAnimationStorage, radiusChanges) == 0x424 &&
     offsetof(GeneratedAnimationStorage, textureDrift) == 0x4a4 &&
     offsetof(GeneratedAnimationVmView, generated) == 0x478 &&
     offsetof(GeneratedAnimationVmView, updateCallback) == 0x488 &&
     offsetof(GeneratedAnimationVmView, drawCallback) == 0x48c &&
     sizeof(GeneratedAnimationCallback) == 4) ? 1 : -1];

extern RandomStateView g_TextRandomState;
int __stdcall CreateGeneratedAnimation(GeneratedAnimationVmView *self);
