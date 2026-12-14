#include "SessionReferenceControl.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionHostLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SecondaryProgramExtension.hpp"

int __cdecl HasSessionBombSelectionGate()
{
    const SessionVmOwner43c4View *owner = static_cast<const SessionVmOwner43c4View *>(g_SessionOwner43c4);
    return owner->selectionGate != 0;
}

void __stdcall SetSecondaryReferenceMovementScale(float scale)
{
    reinterpret_cast<SessionReferenceMovementScaleView *>(g_SecondaryActorReferences)->movementScale = scale;
}

AnimationFileView *__cdecl GetSecondaryReferenceAnimationFile()
{
    return reinterpret_cast<SessionReferencesLifetimePrefixView *>(g_SecondaryActorReferences)->file;
}

AnimationDocumentView *__cdecl GetSessionHostAttachedAnimationFile()
{
    return static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->attachedFile;
}

AnimationFileView *__cdecl GetSecondaryHostAnimationFile()
{
    return g_SecondaryActorFiles->file;
}
