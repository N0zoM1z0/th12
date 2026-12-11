#include "TitleMenuSupport.hpp"
#include "TitleSceneLifetime.hpp"
#include "GameplaySceneLifetime.hpp"
#include "AnimationDocument.hpp"
#include "AnimationVmBindings.hpp"
#include <new>

namespace
{
struct GameplayFrameView
{
    unsigned char unknown000[0x4f4];
    int frame;
};
struct TitleStoredClearFlagsView
{
    unsigned char unknown000[0x1e9d0];
    signed char clearFlags[6];
};
typedef char GameplayFrameLayout[(sizeof(GameplayFrameView) ==
    sizeof(GameplaySceneView)) ? 1 : -1];
}

int __stdcall HasTitleAnimationSlot(TitleSceneView *scene, int slot)
{
    const unsigned int *ids = reinterpret_cast<const unsigned int *>(scene->unknown2c8);
    return FindAnimationVmById(g_RenderBatch, AnimationVmId(ids[slot])) != 0;
}

void __cdecl ReleaseTitleAuxiliaryDocument()
{
    AnimationDocumentView **slot =
        &reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[1];
    AnimationDocumentView *file = *slot;
    if (file)
    {
        DestroyAnimationDocument(file);
        operator delete(*slot);
        *slot = 0;
    }
}

int __cdecl ReadGameplaySceneFrame()
{
    return reinterpret_cast<GameplayFrameView *>(g_GameplayScene)->frame;
}

int __stdcall ReadTitleStoredClearFlag(ReplayRecordingWorkspacePrefixView *workspace, int index)
{
    return reinterpret_cast<TitleStoredClearFlagsView *>(workspace)->clearFlags[index] & 0x10;
}
