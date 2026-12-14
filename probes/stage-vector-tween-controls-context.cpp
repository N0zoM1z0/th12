#include "StageVectorTweenControls.hpp"

extern "C" int __stdcall StageVectorTweenControlsProbe(int operation,
    StageVectorTween *self, const CameraVector *value, int setting)
{
    switch (operation)
    {
    case 0: SetStageVectorTweenInitial(self, value); break;
    case 1: SetStageVectorTweenTarget(self, value); break;
    case 2: SetStageVectorTweenControl1(self, value); break;
    case 3: SetStageVectorTweenControl2(self, value); break;
    case 4: SetStageVectorTweenMode(self, setting); break;
    case 5: SetStageVectorTweenDuration(self, setting); break;
    default: return GetStageVectorTweenDuration(self);
    }
    return 0;
}
