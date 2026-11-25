#pragma once
#include "AnimationDrawing.hpp"
#include "AnimationDocument.hpp"

struct AnimationQuadUv { float u, v; };
union AnimationQuadColor
{
    unsigned int value;
    struct { unsigned char blue, green, red, alpha; } bytes;
};

// TH12 physical fields accessed by the complete drawing owners. These partial
// views leave allocation extents and unobserved native members open.
struct AnimationDrawVmView
{
    unsigned char unknown000[0x3c];
    AnimationDrawVmView *parent;
    float scaleX, scaleY;
    unsigned char unknown048[0x58 - 0x48];
    float width, height, offsetU, offsetV;
    unsigned char unknown068[0x7c - 0x68];
    AnimationQuadUv corners[4];
    unsigned char unknown09c[0x3bc - 0x9c];
    AnimationQuadColor color, alternateColor;
    unsigned char unknown3c4[0x3f4 - 0x3c4];
    AnimationSpriteView *sprite;
    unsigned char unknown3f8[0x424 - 0x3f8];
    CameraVector position, offset, extraOffset;
    CameraVector drawnCorners[4];
    unsigned int unknown478, flags, flags2;
};
struct AnimationDrawRendererView
{
    unsigned char unknown000[0xa8];
    unsigned int applications;
    unsigned char unknown0ac[0x4b563c - 0xac];
    AnimationDocumentTextureView *texture;
    unsigned char blend, unknown4b5641, geometry;
    unsigned char unknown4b5643[3];
    unsigned char pointFilter;
    unsigned char unknown4b5647[0x88ed4c - 0x4b5647];
    AnimationQuadColor tint;
    int tintEnabled;
};

typedef char DrawVmScaleOffset[(offsetof(AnimationDrawVmView, scaleX) == 0x40) ? 1 : -1];
typedef char DrawVmUvOffset[(offsetof(AnimationDrawVmView, corners) == 0x7c) ? 1 : -1];
typedef char DrawVmColorOffset[(offsetof(AnimationDrawVmView, color) == 0x3bc) ? 1 : -1];
typedef char DrawVmSpriteOffset[(offsetof(AnimationDrawVmView, sprite) == 0x3f4) ? 1 : -1];
typedef char DrawVmPositionOffset[(offsetof(AnimationDrawVmView, position) == 0x424) ? 1 : -1];
typedef char DrawVmCornerOffset[(offsetof(AnimationDrawVmView, drawnCorners) == 0x448) ? 1 : -1];
typedef char DrawVmFlagsOffset[(offsetof(AnimationDrawVmView, flags) == 0x47c) ? 1 : -1];
typedef char DrawRendererTextureOffset[(offsetof(AnimationDrawRendererView, texture) == 0x4b563c) ? 1 : -1];
typedef char DrawRendererFilterOffset[(offsetof(AnimationDrawRendererView, pointFilter) == 0x4b5646) ? 1 : -1];
typedef char DrawRendererTintOffset[(offsetof(AnimationDrawRendererView, tint) == 0x88ed4c) ? 1 : -1];
