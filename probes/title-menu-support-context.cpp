#include "TitleMenuSupport.hpp"
#include "TitleSceneLifetime.hpp"
#include "GameplaySceneLifetime.hpp"
#include "AnimationDocument.hpp"
#include "AnimationVmBindings.hpp"

extern "C" int __stdcall TitleMenuSupportProbe(int operation, TitleSceneView *scene,
    int slot, ReplayRecordingWorkspacePrefixView *workspace, RenderBatchView *renderer,
    AnimationDocumentView *document, unsigned int id)
{
    switch (operation)
    {
    case 0: return HasTitleAnimationSlot(slot, scene);
    case 1: ReleaseTitleAuxiliaryDocument(); break;
    case 2: return ReadTitleStoredClearFlag(workspace, slot);
    case 3: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    case 4: DestroyAnimationDocument(document); break;
    default: MarkMenuFileAnimations(renderer, reinterpret_cast<AnimationFileView *>(document)); break;
    }
    return 0;
}
