#include "SessionRetention.hpp"
#include "AnimationVmBindings.hpp"
#include "AnimationDocument.hpp"
#include <new>
#include <stdlib.h>

void DestroySessionRetentionAnimations(SessionRetentionAnimationsPrefixView *self)
{
    ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[0])); self->animationIds[0] = 0;
    ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[1])); self->animationIds[1] = 0;
    ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[2])); self->animationIds[2] = 0;
    ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[3])); self->animationIds[3] = 0;
    ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[4])); self->animationIds[4] = 0;
    ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[5])); self->animationIds[5] = 0;
    ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[6])); self->animationIds[6] = 0;
    ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[7])); self->animationIds[7] = 0;
}
void __cdecl PrepareSessionRetention()
{
    SessionRetainedHostPrefixView *host = static_cast<SessionRetainedHostPrefixView *>(g_SessionOwner43e4);
    SessionRetentionAnimationsPrefixView *animations = host->animations;
    if (animations)
    {
        DestroySessionRetentionAnimations(animations);
        operator delete(animations);
        host->animations = 0;
    }
    if (!(g_StageResourceFlags & 9))
    {
        AnimationDocumentView **slot = &reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[27];
        AnimationDocumentView *file = *slot;
        if (file)
        {
            DestroyAnimationDocument(file);
            operator delete(*slot);
            *slot = 0;
        }
        host->retainedFile = 0;
        if (host->data)
        {
            free(host->data);
            host->data = 0;
        }
        host->data = 0;
    }
}
