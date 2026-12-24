#include "SessionHostState.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include <string.h>

namespace
{
__forceinline void SetSessionHostFilename(const char *name)
{
    g_SecondaryProgramFilename[0] = 0;
    strcat(g_SecondaryProgramFilename, name);
}
}

int __stdcall LoadSessionHostState(SessionHostStorageView *self)
{
    self->retainedFile = reinterpret_cast<AnimationFileView *>(
        AcquireAnimationDocument(27, g_SessionHostAssetTable[12]));
    if (!self->retainedFile)
    {
        AppendLog(&g_RuntimeLog.buffer, g_SessionHostAnimationError);
        return -1;
    }
    if (g_SessionRetainedHostData)
    {
        self->data = g_SessionRetainedHostData;
        TraceSessionHostState(g_SessionHostCachedStateTrace,
            g_SessionHostAssetTable[g_SessionHostSecondarySelection + 2*g_SessionHostPrimarySelection + 6]);
        g_SessionRetainedHostData = 0;
    }
    else
    {
        SetSessionHostFilename(g_SessionHostAssetTable[g_SessionHostSecondarySelection + 2*g_SessionHostPrimarySelection + 6]);
        self->data = LoadResourceFile(g_SecondaryProgramFilename, 0, 0);
        if (!self->data)
        {
            AppendLog(&g_RuntimeLog.buffer, g_SessionHostAnimationError);
            return -1;
        }
    }
    self->transitionTime.SetFrame(-1);
    SessionHostLoadedFieldsView *state = reinterpret_cast<SessionHostLoadedFieldsView *>(self);
    state->stateIndex0 = -1;
    state->stateIndex1 = -1;
    state->score = g_SecondaryActorScore;
    return 0;
}
