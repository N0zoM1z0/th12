#pragma once
#include "AnimationDocument.hpp"
#include "AnimationVmEvents.hpp"
#include "StageScript.hpp"
#include <stdlib.h>

struct SceneAnimationVmView;
typedef int (__thiscall *SceneVmUpdateCallback)(SceneAnimationVmView *);
typedef void (__thiscall *SceneVmReleaseCallback)(SceneAnimationVmView *);
struct SceneVmNodeView
{
    SceneAnimationVmView *vm;
    SceneVmNodeView *next, *previous;
    __forceinline void Reset(SceneAnimationVmView *owner)
    {
        next = NULL; previous = NULL; vm = owner;
    }
    __forceinline void InsertAfter(SceneVmNodeView *node)
    {
        if (next)
        {
            node->next = next;
            next->previous = node;
        }
        next = node;
        node->previous = this;
    }
};
struct SceneVmTimer : StageTimerView
{
    SceneVmTimer() { flags &= ~1u; }
    __forceinline void Clear()
    {
        current = 0; fraction = 0.0f; previous = -999999;
    }
    __forceinline void SetFrame(int frame)
    {
        if (!(flags & 1))
        {
            fraction = 0.0f; current = 0; previous = -999999;
            scale = &g_AnimationTimeScale; flags |= 1;
        }
        current = 0; fraction = 0.0f; previous = frame;
    }
};
template<int ValueBytes> struct SceneVmTweenView
{
    unsigned char values[ValueBytes];
    SceneVmTimer time;
    int duration, mode;
    __forceinline void Clear() { duration = 0; }
};
union SceneVmFlagsView
{
    unsigned int value;
    struct { unsigned short low, high; } words;
};
// Complete allocation extent attested by both heap allocation and pool stride.
// Unreviewed data retain opaque storage; nominal original class remains open.
struct SceneAnimationVmView
{
    unsigned int id;
    SceneVmNodeView updateNode, drawNode;
    SceneAnimationVmView *nextInDrawLayer;
    int layer;
    CameraVector rotation;
    unsigned char unknown030[0x0c];
    SceneAnimationVmView *parent;
    float scaleX, scaleY;
    unsigned char unknown048[8];
    float scale050, scale054, width, height;
    unsigned char unknown060[8];
    SceneVmTimer time;
    unsigned char corners[0x20];
    SceneVmTweenView<0x30> tween0, tween1;
    SceneVmTweenView<0x10> tween2;
    SceneVmTweenView<0x30> tween3;
    SceneVmTweenView<0x20> tween4, tween5;
    SceneVmTweenView<0x30> tween6;
    SceneVmTweenView<0x10> tween7, tween8, tween9;
    unsigned char unknown2f4[8];
    D3DMATRIX transform, savedTransform, textureTransform;
    unsigned int color, alternateColor;
    short event;
    unsigned char unknown3c6[2];
    SceneVmTimer eventTime;
    unsigned char unknown3dc[8];
    short spriteId;
    unsigned short fileId, unknown3e8;
    short scriptId;
    unsigned char *scriptStart, *instruction;
    AnimationSpriteView *sprite;
    AnimationDocumentView *file;
    unsigned char unknown3fc[0x28];
    CameraVector position, offset, extraOffset;
    CameraVector drawnCorners[4];
    void *generatedVertices;
    SceneVmFlagsView flags;
    unsigned int flags2;
    unsigned int unknown484;
    SceneVmUpdateCallback updateCallback;
    unsigned int unknown48c;
    SceneVmReleaseCallback releaseCallback;
    AnimationVmEventCallback callback;
    unsigned char unknown498[0x1c];
    SceneAnimationVmView();
    ~SceneAnimationVmView()
    {
        if (generatedVertices) free(generatedVertices);
        generatedVertices = NULL;
    }
    void Reset();
    // Notify-only dispatch. Execution of the script is a separate operation.
    void Notify(short eventValue)
    {
        if (callback)
            callback(reinterpret_cast<AnimationEventVmView *>(this), eventValue);
        event = eventValue;
    }
    void __cdecl FormatRightAlignedText(COLORREF foreground, COLORREF shadow,
        int font, unsigned int spacing, const char *format, ...);
    void __cdecl FormatPositionedText(int font, COLORREF foreground, COLORREF shadow,
        int x, unsigned int spacing, const char *format, ...);
    void __cdecl FormatCenteredText(COLORREF foreground, COLORREF shadow,
        int font, unsigned int spacing, const char *format, ...);
};
struct SceneVmRegistryView
{
    unsigned char unknown000[0xa0];
    unsigned int executedScripts;
    unsigned char unknown0a4[0x14];
    unsigned int processedVms;
    unsigned char unknown0bc[0x8856b8 - 0xbc];
    SceneVmNodeView *first, *firstTail, *second, *secondTail;
    SceneAnimationVmView layers[32];
    unsigned int nextId;
};
struct SceneVmPoolView
{
    unsigned char unknown000[0xbc];
    SceneAnimationVmView vms[4096];
    unsigned char used[4096];
    int cursor;
};
struct SceneAnimationFileView : AnimationDocumentView
{
    void BindScript(SceneAnimationVmView *vm, int script);
    void BindScriptAtPosition(SceneAnimationVmView *vm, int script, const CameraVector *position);
    void RebindScript(SceneAnimationVmView *vm, int script);
    AnimationVmId CreateVmId(int script, const CameraVector *position,
        int layer, unsigned int flags);
};
typedef char SceneVmLayout[(sizeof(SceneAnimationVmView) == 0x4b4 &&
    offsetof(SceneAnimationVmView, parent) == 0x3c &&
    offsetof(SceneAnimationVmView, time) == 0x68 &&
    offsetof(SceneAnimationVmView, tween9) == 0x2c8 &&
    offsetof(SceneAnimationVmView, transform) == 0x2fc &&
    offsetof(SceneAnimationVmView, flags2) == 0x480 &&
    offsetof(SceneAnimationVmView, updateCallback) == 0x488 &&
    offsetof(SceneAnimationVmView, releaseCallback) == 0x490 &&
    offsetof(SceneAnimationVmView, callback) == 0x494) ? 1 : -1];
typedef char SceneVmPoolLayout[(offsetof(SceneVmPoolView, vms) == 0xbc &&
    offsetof(SceneVmPoolView, used) == 0x4b40bc &&
    offsetof(SceneVmPoolView, cursor) == 0x4b50bc) ? 1 : -1];
typedef char SceneVmRegistryLayout[(offsetof(SceneVmRegistryView, first) == 0x8856b8 &&
    offsetof(SceneVmRegistryView, secondTail) == 0x8856c4 &&
    offsetof(SceneVmRegistryView, layers) == 0x8856c8 &&
    offsetof(SceneVmRegistryView, nextId) == 0x88ed48) ? 1 : -1];
