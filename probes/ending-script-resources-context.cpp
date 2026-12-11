#include "EndingSceneCreation.hpp"
#include "ResourceFile.hpp"
#include "AnimationDocument.hpp"
#include "AnimationVmEvents.hpp"
extern "C" int __stdcall EndingScriptResourcesProbe(int operation, EndingSceneAnimationsView *self,
    const char *filename, unsigned int *size, int index, AnimationVmId id, short event, RenderBatchView *renderer)
{
    switch (operation)
    {
    case 0: return reinterpret_cast<int>(ReloadEndingScript(filename));
    case 1: return LoadEndingAnimationDocumentForOwner(self);
    case 2: return LoadEndingAnimationDocument();
    case 3: return EndingAnimationLoadWorker();
    case 4: return reinterpret_cast<int>(&EndingAnimationLoadWorker);
    case 5: return reinterpret_cast<int>(LoadResourceFile(filename,size,index));
    case 6: return reinterpret_cast<int>(AcquireAnimationDocument(index,filename));
    case 7: return reinterpret_cast<int>(BeginLoadAnimationDocument(renderer,filename,index));
    case 8: return reinterpret_cast<int>(FindAnimationVmById(renderer,id));
    default: SignalSecondaryAnimationEvent(id,event); return 0;
    }
}
