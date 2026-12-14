#include "StagePresentationControl.hpp"

// Generic Stage inputs and the actual related-animation release provider.
extern "C" void __stdcall StagePresentationControlProbe(int operation,
    StageSceneStorageView *stage, const CameraVector *first, const CameraVector *second)
{
    switch (operation)
    {
    case 0: SetStagePresentationAccentVectors(stage, first, second); break;
    case 1: BeginStagePresentationCount(stage); break;
    default: EndStagePresentationCount(stage); break;
    }
}
