#include "SceneAnimationVm.hpp"
#include <string.h>

namespace
{
__forceinline void Identity(D3DMATRIX &m)
{
    m._12 = m._13 = m._14 = m._21 = m._23 = m._24 =
    m._31 = m._32 = m._34 = m._41 = m._42 = m._43 = 0.0f;
    m._11 = m._22 = m._33 = m._44 = 1.0f;
}
}
SceneAnimationVmView::SceneAnimationVmView()
{
    memset(this, 0, sizeof(*this));
    spriteId = -1;
}

void SceneAnimationVmView::Reset()
{
    CameraVector savedOffset = offset;
    int savedLayer = layer;
    memset(this, 0, sizeof(*this));
    scaleX = 1.0f;
    scaleY = 1.0f;
    scale050 = 1.0f;
    scale054 = 1.0f;
    layer = savedLayer;
    offset = savedOffset;
    color = 0xffffffffu;
    Identity(transform);
    flags.words.low = 7;
    time.Clear();
    tween0.Clear(); tween1.Clear(); tween2.Clear(); tween3.Clear(); tween4.Clear();
    tween5.Clear(); tween6.Clear(); tween7.Clear(); tween8.Clear(); tween9.Clear();
    updateNode.Reset(this);
    drawNode.Reset(this);
}
