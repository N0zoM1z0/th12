#pragma once
#include "SceneAnimationVm.hpp"

void __stdcall InitializeSceneVmMatrix(D3DMATRIX *matrix);
void __stdcall ClearSceneVmPairTween(SceneVmTweenView<0x20> *tween);
AnimationSpriteView *__stdcall GetSceneVmDocumentSprite(AnimationDocumentView *document, int index);
