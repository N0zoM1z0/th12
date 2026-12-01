#include "TitleSceneLifetime.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntime.hpp"
#include "AnimationDocument.hpp"

int __cdecl InitializeTitleScene();
extern unsigned int g_RuntimeSceneLoading;

namespace
{
struct GameplaySceneLoadingFrame
{
    unsigned char unknown000[0x4f4];
    int frame;
};
typedef char LoadingFrameLayout[(
    sizeof(GameplaySceneLoadingFrame) == sizeof(GameplaySceneView)) ? 1 : -1];
}

unsigned __cdecl TitleSceneLoadThread()
{
    if (InitializeTitleScene())
    {
        reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode =
            (g_MainRuntime.flags & 0x2000) ? 2 : 3;
        return 0;
    }
    if (g_GameplayScene)
    {
        while (reinterpret_cast<GameplaySceneLoadingFrame *>(g_GameplayScene)->frame < 180)
        {
            if (g_MainRuntime.flags & 0x180) break;
            Sleep(16);
        }
        AnimationDocumentView *&file =
            reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[1];
        if (file)
        {
            DestroyAnimationDocument(file);
            operator delete(file);
            file = 0;
        }
    }
    g_TitleScene->updateChain->flags |= 2;
    g_RuntimeSceneLoading = 1;
    return 0;
}
