#pragma once
#include "SecondaryReferenceState.hpp"

// Independent projection of the already reviewed reference movement field.
struct SessionReferenceMovementScaleView
{
    unsigned char unknown000[0x825c];
    float movementScale;
};
typedef char SessionReferenceMovementScaleLayout[
    offsetof(SessionReferenceMovementScaleView, movementScale) == 0x825c ? 1 : -1];

int __cdecl HasSessionBombSelectionGate();
void __stdcall SetSecondaryReferenceMovementScale(float scale);

struct AnimationFileView;
AnimationFileView *__cdecl GetSecondaryReferenceAnimationFile();

struct AnimationDocumentView;
AnimationDocumentView *__cdecl GetSessionHostAttachedAnimationFile();

AnimationFileView *__cdecl GetSecondaryHostAnimationFile();
