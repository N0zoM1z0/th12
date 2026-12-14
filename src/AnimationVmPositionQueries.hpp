#pragma once
#include "AnimationVmBindings.hpp"

struct SceneAnimationVmView;

// Separate native entries with the same physical offset operations as
// existing owners; original nominal names and standalone callers are open.
void __stdcall CopyAnimationVmOffsetFromIdB(const unsigned int *id, const CameraVector *position);
void __stdcall PositionSecondaryAnimationVmB(AnimationVmView *vm, const CameraVector *position);
SceneAnimationVmView *__stdcall FindRelatedAnimationVmFromId(unsigned int *id, int script);
