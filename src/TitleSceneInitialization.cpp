#include "TitleSceneLifetime.hpp"
#include "ChainRegistration.hpp"
#include "AnimationDocument.hpp"
#include "ErrorLog.hpp"
#include <new>

extern const char g_TitleAnimationFilename[], g_TitleVerticalAnimationFilename[];
extern const char g_TitleAnimationLoadError[];
extern unsigned int g_EndingAuxiliary;
int __fastcall TitleSceneUpdateCallback(void *);
int __fastcall TitleSceneDrawCallback(void *);

namespace
{
struct TitleChainElement : ChainElement
{
    TitleChainElement()
    {
        flags &= ~1u;
        callback = 0; unknown0c = 0; auxiliaryCallback = 0;
        priority = 0; link.element = this; link.next = 0; link.previous = 0;
    }
};
struct TitleAnimationFilesView
{
    unsigned char unknown000[0x14];
    AnimationDocumentView *first, *second;
};
typedef char TitleAnimationFilesLayout[(
    offsetof(TitleAnimationFilesView, first) == 0x14 &&
    offsetof(TitleAnimationFilesView, second) == 0x18) ? 1 : -1];

__forceinline ChainElement *MakeTitleChain(ChainCallback callback, void *context)
{
    ChainElement *element = new TitleChainElement;
    element->SetCallback(callback);
    element->context = context;
    element->flags = (element->flags & ~2u) | 1u;
    return element;
}
}

int __cdecl InitializeTitleScene()
{
    TitleSceneView *scene = g_TitleScene;
    ChainElement *element = MakeTitleChain(TitleSceneUpdateCallback, scene);
    AddToUpdateChain(element, 6);
    scene->updateChain = element;
    element = MakeTitleChain(TitleSceneDrawCallback, scene);
    AddToDrawChain(element, 0x38);
    scene->drawChain = element;
    TitleAnimationFilesView *files = reinterpret_cast<TitleAnimationFilesView *>(scene);
    files->first = AcquireAnimationDocument(24, g_TitleAnimationFilename);
    if (!files->first)
    {
        AppendLog(&g_RuntimeLog.buffer, g_TitleAnimationLoadError);
        return -1;
    }
    files->second = AcquireAnimationDocument(25, g_TitleVerticalAnimationFilename);
    if (!files->second)
    {
        AppendLog(&g_RuntimeLog.buffer, g_TitleAnimationLoadError);
        return -1;
    }
    scene->selection.wrapEnabled = 1;
    g_EndingAuxiliary = 0;
    return 0;
}
