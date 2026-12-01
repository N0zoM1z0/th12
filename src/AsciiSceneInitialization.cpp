#include "AsciiSceneLifetime.hpp"
#include "AsciiSceneCallbacks.hpp"
#include "AnimationSpriteBinding.hpp"
#include "ChainRegistration.hpp"
#include "ErrorLog.hpp"
#include <new>

extern const char g_AsciiAnimationFilename[], g_AsciiAnimationLoadError[];

namespace
{
struct AsciiChainElement : ChainElement
{
    AsciiChainElement()
    {
        flags &= ~1u;
        callback = 0; unknown0c = 0; auxiliaryCallback = 0;
        priority = 0; link.element = this; link.next = 0; link.previous = 0;
    }
};

__forceinline ChainElement *MakeAsciiChain(ChainCallback callback, void *context)
{
    ChainElement *element = new AsciiChainElement;
    element->SetCallback(callback);
    element->context = context;
    element->flags = (element->flags & ~2u) | 1u;
    return element;
}
}

int AsciiSceneView::Initialize()
{
    transitionFile = AcquireAnimationDocument(2, g_AsciiAnimationFilename);
    if (!transitionFile)
    {
        AppendLog(&g_RuntimeLog.buffer, g_AsciiAnimationLoadError);
        return -1;
    }

    ChainElement *element = MakeAsciiChain(AsciiTextQueueUpdateCallback, this);
    AddToUpdateChain(element, 4);
    updateChain = element;
    element = MakeAsciiChain(AsciiTextDrawCallback, this);
    AddToDrawChain(element, 69);
    drawChain = element;
    element = MakeAsciiChain(AsciiTextOverlayDrawCallback, this);
    AddToDrawChain(element, 45);
    overlayChain = element;

    {
        AnimationDocumentView *file = static_cast<AnimationDocumentView *>(transitionFile);
        SceneAnimationVmView *vm = &primaryVm;
        vm->Reset();
        vm->file = file;
        BindAnimationSprite(file, 0, reinterpret_cast<AnimationVmView *>(vm));
    }
    {
        SceneAnimationVmView *vm = &secondaryVm;
        AnimationDocumentView *file = static_cast<AnimationDocumentView *>(transitionFile);
        vm->Reset();
        vm->file = file;
        BindAnimationSprite(file, 0x62, reinterpret_cast<AnimationVmView *>(vm));
    }
    return 0;
}

AsciiSceneView *CreateAsciiScene()
{
    AsciiSceneView *scene = new AsciiSceneView;
    if (scene->Initialize())
    {
        delete scene;
        return 0;
    }
    return scene;
}
