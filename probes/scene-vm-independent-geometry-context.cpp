#include "SceneVmIndependentGeometry.hpp"

extern "C" AnimationSpriteView *__stdcall SceneVmIndependentGeometryProbe(
    int operation, D3DMATRIX *matrix, SceneVmTweenView<0x20> *tween,
    AnimationDocumentView *document, int index)
{
    if (operation == 0)
        InitializeSceneVmMatrix(matrix);
    else if (operation == 1)
        ClearSceneVmPairTween(tween);
    else
        return GetSceneVmDocumentSprite(document, index);
    return 0;
}
