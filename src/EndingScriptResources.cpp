#include "EndingSceneCreation.hpp"
#include "ResourceFile.hpp"
#include "SecondaryProgramFile.hpp"
#include "AnimationDocument.hpp"
#include "AnimationVmEvents.hpp"
#include "AsciiSceneLifetime.hpp"
#include <stdlib.h>
#include <string.h>

unsigned char *__stdcall ReloadEndingScript(const char *filename)
{
    EndingSceneView *owner = g_EndingScene;
    g_SecondaryProgramFilename[0] = 0;
    strcat(g_SecondaryProgramFilename, filename);
    unsigned char *data = LoadResourceFile(g_SecondaryProgramFilename, 0, 0);
    if (owner->scriptData)
    {
        free(owner->scriptData);
        owner->scriptData = 0;
    }
    owner->scriptData = data;
    return data;
}

namespace
{
__forceinline int FinishAnimationLoad(EndingSceneAnimationsView *self)
{
    AnimationDocumentView *file = AcquireAnimationDocument(self->pendingFileSlot + 28, self->pendingFilename);
    self->files[self->pendingFileSlot] = file;
    self->stateFlags &= ~4u;
    AsciiSceneView *ascii = g_AsciiScene;
    SignalSecondaryAnimationEvent(AnimationVmId(ascii->transitionVmId), 1);
    ascii->transitionVmId = 0;
    return 0;
}
}

int __stdcall LoadEndingAnimationDocumentForOwner(EndingSceneAnimationsView *self)
{
    return FinishAnimationLoad(self);
}

int __cdecl LoadEndingAnimationDocument()
{
    return FinishAnimationLoad(g_EndingScene->animations);
}

unsigned __cdecl EndingAnimationLoadWorker()
{
    LoadEndingAnimationDocument();
    return 0;
}
