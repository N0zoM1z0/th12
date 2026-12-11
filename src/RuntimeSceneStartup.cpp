#include "RuntimeSceneStartup.hpp"
#include "RuntimeSceneDraw.hpp"
#include "ChainRegistration.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <new>

namespace
{
struct RuntimeSceneChainElement : ChainElement
{
    RuntimeSceneChainElement()
    {
        flags &= ~1u;
        callback = 0;
        unknown0c = 0;
        auxiliaryCallback = 0;
        priority = 0;
        link.element = this;
        link.next = 0;
        link.previous = 0;
    }
};
struct RuntimeSceneModeFields
{
    unsigned char unknown000[0x554];
    int previousMode, mode;
    unsigned int unknown55c, unknown560;
};
typedef char RuntimeSceneModeLayout[(offsetof(RuntimeSceneModeFields,previousMode)==0x554 &&
    offsetof(RuntimeSceneModeFields,mode)==0x558 && offsetof(RuntimeSceneModeFields,unknown560)==0x560)?1:-1];
__forceinline ChainElement *CreateDrawElement(ChainCallback callback)
{
    ChainElement *element = new RuntimeSceneChainElement;
    element->flags |= 3;
    element->SetCallback(callback);
    element->context = &g_MainRuntime;
    return element;
}
}

int __cdecl InitializeRuntimeScene()
{
    RuntimeSceneModeFields &state = *reinterpret_cast<RuntimeSceneModeFields *>(&g_MainRuntime);
    state.previousMode = -2;
    state.mode = 0;
    state.unknown560 = 0;
    ChainElement *element = new RuntimeSceneChainElement;
    element->flags |= 3;
    element->callback = UpdateRuntimeSceneCallback;
    element->auxiliaryCallback = 0;
    element->context = &g_MainRuntime;
    element->unknown0c = InitializeRuntimeSceneResources;
    int result = AddToUpdateChain(element, 1);
    if (result != 0) return result;
    AddToDrawChain(CreateDrawElement(PrepareRuntimeSceneDraw), 1);
    AddToDrawChain(CreateDrawElement(SelectSecondaryRuntimeTarget), 12);
    AddToDrawChain(CreateDrawElement(DrawRuntimePrimaryComposite), 14);
    AddToDrawChain(CreateDrawElement(SelectPrimaryRuntimeTarget), 37);
    AddToDrawChain(CreateDrawElement(DrawRuntimeSecondaryComposite), 39);
    AddToDrawChain(CreateDrawElement(RestoreRuntimeBackBuffer), 48);
    AddToDrawChain(CreateDrawElement(DrawRuntimeOverlayComposite), 49);
    AddToDrawChain(CreateDrawElement(FinishRuntimeSceneDraw), 71);
    return 0;
}
