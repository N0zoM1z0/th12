#include "EndingSceneCreation.hpp"
#include "ChainRegistration.hpp"
#include "SceneAnimationFactory.hpp"
#include "ResourceFile.hpp"
extern "C" int __stdcall EndingSceneCreationProbe(int operation, EndingSceneView *scene,
    ChainElement *element, int priority, void *file, const CameraVector *position, unsigned int flags,
    const char *filename, unsigned int *size)
{
    switch (operation)
    {
    case 0: return reinterpret_cast<int>(CreateEndingScene());
    case 1: return InitializeEndingScene(scene);
    case 2: scene->~EndingSceneView(); return 0;
    case 3: return AddToUpdateChain(element, priority);
    case 4: return AddToDrawChain(element, priority);
    case 5: return CreateSceneAnimationVmId(file, priority, priority, position, flags).value;
    default: return reinterpret_cast<int>(LoadResourceFile(filename,size,priority));
    }
}
