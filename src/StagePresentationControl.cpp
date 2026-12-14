#include "StagePresentationControl.hpp"

namespace
{
__forceinline StagePresentationControlView &Presentation(StageSceneStorageView *self)
{ return *reinterpret_cast<StagePresentationControlView *>(self); }
}

void __stdcall SetStagePresentationAccentVectors(StageSceneStorageView *self,
    const CameraVector *first, const CameraVector *second)
{
    StagePresentationControlView &presentation = Presentation(self);
    presentation.accent = 1;
    presentation.accentFirst = *first;
    presentation.accentSecond = *second;
}

void __stdcall BeginStagePresentationCount(StageSceneStorageView *self)
{
    Presentation(self).drawCount = 1;
}

void __stdcall EndStagePresentationCount(StageSceneStorageView *self)
{
    StagePresentationControlView &presentation = Presentation(self);
    AnimationVmId first(presentation.retainedAnimationIds[0]);
    presentation.drawCount = 0;
    ReleaseSecondaryAnimation(first);
    ReleaseSecondaryAnimation(AnimationVmId(presentation.retainedAnimationIds[1]));
}
