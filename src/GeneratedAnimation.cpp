#include "GeneratedAnimation.hpp"
#include "SceneAnimationVmDrawing.hpp"
#include <stdlib.h>

namespace
{
__forceinline float SignedRandomUnit()
{
    return static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState)) *
        (1.0 / 2147483648.0) - 1.0);
}
__forceinline void CapturePosition(CameraVector &position, const GeneratedAnimationVmView *vm)
{
    position.x = vm->position.x + vm->offset.x;
    position.y = vm->offset.y + vm->position.y;
    position.z = vm->offset.z + vm->position.z;
}
__forceinline void ShiftTextureU(GeneratedAnimationStorage *storage)
{
    for (int i = 0; i < 33; ++i) storage->vertices[i].u += 1.0f;
}
__forceinline void ShiftTextureV(GeneratedAnimationStorage *storage)
{
    for (int i = 0; i < 33; ++i) storage->vertices[i].v += 1.0f;
}
}

int __stdcall CreateGeneratedAnimation(GeneratedAnimationVmView *self)
{
    if (self->generated)
    {
        free(self->generated);
        self->generated = NULL;
    }
    GeneratedAnimationStorage *storage = static_cast<GeneratedAnimationStorage *>(
        malloc(sizeof(GeneratedAnimationStorage)));
    self->generated = storage;
    self->updateCallback = &GeneratedAnimationVmView::UpdateGeneratedVertices;
    self->drawCallback = &GeneratedAnimationVmView::DrawGeneratedVertices;
    storage->textureDrift = static_cast<float>(SignedRandomUnit() *
        static_cast<double>(1.0f / 120.0f));
    storage->secondaryTextureDrift = static_cast<float>(SignedRandomUnit() *
        static_cast<double>(1.0f / 120.0f));
    float angle = -3.1415927410125732f;
    CameraVector position;
    CapturePosition(position, self);
    storage->vertices[0].position.x = position.x;
    storage->vertices[0].position.y = position.y;
    storage->vertices[0].z = position.z;
    storage->vertices[0].rhw = 1.0f;
    storage->vertices[0].u = storage->vertices[0].v = 0.5f;
    float radiusChange = static_cast<float>(SignedRandomUnit() *
        static_cast<double>(1.0f / 15.0f));
    for (int i = 0; i < 31; ++i)
    {
        if (angle >= 3.1415927410125732)
            angle = static_cast<float>(angle - 6.2831854820251465);
        GeneratedAnimationVertex &vertex = storage->vertices[i + 1];
        vertex.rhw = 1.0f;
        GeneratedAnimationPolarPair texture;
        texture.SetPolar(angle, 0.5f);
        vertex.u = static_cast<float>(texture.x + 0.5);
        vertex.v = static_cast<float>(texture.y + 0.5);
        vertex.z = 0.0f;
        storage->radii[i] = static_cast<float>(
            static_cast<float>(SignedRandomUnit() * 8.0) + 80.0);
        storage->radiusChanges[i] = radiusChange;
        float randomChange = static_cast<float>(SignedRandomUnit() *
            static_cast<double>(1.0f / 30.0f));
        radiusChange += randomChange;
        if (radiusChange < -1.0f / 15.0f) radiusChange = -1.0f / 15.0f;
        else if (radiusChange > 1.0f / 15.0f) radiusChange = 1.0f / 15.0f;
        vertex.position.SetPolar(angle, storage->radii[i]);
        CapturePosition(position, self);
        vertex.position.x += position.x;
        vertex.position.y += position.y;
        vertex.z += position.z;
        angle = static_cast<float>(angle + static_cast<double>(6.2831854820251465f / 31));
    }
    return 0;
}

int GeneratedAnimationVmView::UpdateGeneratedVertices()
{
    float angle = -3.1415927410125732f;
    GeneratedAnimationStorage *storage = generated;
    CameraVector currentPosition;
    CapturePosition(currentPosition, this);
    storage->vertices[0].position.x = currentPosition.x;
    storage->vertices[0].position.y = currentPosition.y;
    storage->vertices[0].z = currentPosition.z;
    storage->vertices[0].u += storage->textureDrift;
    if (storage->vertices[0].u < 0.0f) ShiftTextureU(storage);
    storage->vertices[0].v += storage->textureDrift;
    if (storage->vertices[0].v < 0.0f) ShiftTextureV(storage);
    storage->vertices[0].color = color;
    for (int i = 0; i < 31; ++i)
    {
        GeneratedAnimationVertex &vertex = storage->vertices[i + 1];
        vertex.u += storage->textureDrift;
        if (vertex.u < 0.0f) ShiftTextureU(storage);
        vertex.v += storage->textureDrift;
        if (vertex.v < 0.0f) ShiftTextureV(storage);
        vertex.color = color;
        reinterpret_cast<unsigned char *>(&vertex.color)[3] = 0;
        storage->radii[i] += storage->radiusChanges[i];
        vertex.position.SetPolar(angle, storage->radii[i]);
        CapturePosition(currentPosition, this);
        vertex.position.x += currentPosition.x;
        vertex.position.y += currentPosition.y;
        vertex.z += currentPosition.z;
        angle = static_cast<float>(angle + static_cast<double>(6.2831854820251465f / 31));
    }
    storage->vertices[32] = storage->vertices[1];
    return 0;
}

int GeneratedAnimationVmView::DrawGeneratedVertices()
{
    DrawSceneAnimationVertexFan(g_RenderBatch, reinterpret_cast<SceneAnimationVmView *>(this),
        reinterpret_cast<const RenderVertex *>(generated->vertices), 33);
    return 0;
}
