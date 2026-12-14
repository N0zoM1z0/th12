#include "SceneVmIndependentGeometry.hpp"

void __stdcall InitializeSceneVmMatrix(D3DMATRIX *matrix)
{
    D3DMATRIX &m = *matrix;
    m._12 = m._13 = m._14 = m._21 = m._23 = m._24 =
    m._31 = m._32 = m._34 = m._41 = m._42 = m._43 = 0.0f;
    m._11 = m._22 = m._33 = m._44 = 1.0f;
}

void __stdcall ClearSceneVmPairTween(SceneVmTweenView<0x20> *tween)
{
    tween->Clear();
}

AnimationSpriteView *__stdcall GetSceneVmDocumentSprite(AnimationDocumentView *document, int index)
{
    return &document->sprites[index];
}
