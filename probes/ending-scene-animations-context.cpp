#include "EndingSceneCreation.hpp"
#include "SceneAnimationFactory.hpp"
#include <new>
extern "C" int __stdcall EndingSceneAnimationsProbe(int operation, EndingSceneAnimationsView *owner,
    unsigned char *script, void *file, int index, int layer, const CameraVector *position, unsigned int flags)
{
    if (operation == 0) return reinterpret_cast<int>(new (owner) EndingSceneAnimationsView(script));
    if (operation == 1) { owner->~EndingSceneAnimationsView(); return 0; }
    return CreateSceneAnimationVmId(file,index,layer,position,flags).value;
}
