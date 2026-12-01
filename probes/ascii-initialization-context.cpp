#include "AsciiSceneLifetime.hpp"
#include "AnimationSpriteBinding.hpp"
#include "ChainRegistration.hpp"
#include "LogBuffer.hpp"
#include "SessionHostLifetime.hpp"
#include <new>

// Actual factory plus independent owner, renderer, VM, log and chain inputs.
// This address-anchor diagnostic image is never executed.
extern "C" int __stdcall AsciiInitializationProbe(int operation, AsciiSceneView *scene,
    SceneAnimationVmView *vm, AnimationDocumentView *file, RenderBatchView *renderer,
    int index, const char *name, LogBufferView *log, ChainElement *element,
    ChainManagerView *manager)
{
    switch (operation)
    {
    case 0: return reinterpret_cast<int>(CreateAsciiScene());
    case 1: return scene->Initialize();
    case 2: return reinterpret_cast<int>(AcquireAnimationDocument(index, name));
    case 3: return reinterpret_cast<int>(BeginLoadAnimationDocument(renderer, name, index));
    case 4: vm->Reset(); break;
    case 5: return BindAnimationSprite(file, index, reinterpret_cast<AnimationVmView *>(vm));
    case 6: return AppendLog(log, name, index) != 0;
    case 7: return AddToUpdateChain(element, index);
    case 8: return AddToDrawChain(element, index);
    case 9: new (scene) AsciiSceneView; break;
    case 10: scene->~AsciiSceneView(); break;
    case 11: UnregisterChainElement(manager, element); break;
    case 12: return reinterpret_cast<int>(CreateSessionHost());
    }
    return 0;
}
