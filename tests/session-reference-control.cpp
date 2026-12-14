#include "SessionReferenceControl.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionHostLifetime.hpp"
#include "SecondaryProgramExtension.hpp"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

void *g_SessionOwner43c4, *g_SessionOwner43e4;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryHostFilesView *g_SecondaryActorFiles;

int main()
{
    SessionVmOwner43c4View *bomb = static_cast<SessionVmOwner43c4View *>(calloc(1, sizeof(*bomb)));
    assert(bomb);
    g_SessionOwner43c4 = bomb;
    const int gates[] = {0, 1, -1, INT_MIN, INT_MAX};
    for (unsigned int i = 0; i < sizeof(gates) / sizeof(gates[0]); ++i)
    {
        bomb->selectionGate = gates[i];
        assert(HasSessionBombSelectionGate() == (gates[i] != 0));
        assert(bomb->selectionGate == gates[i]);
    }
    free(bomb);

    const size_t bytes = sizeof(SessionReferenceMovementScaleView) + 8;
    unsigned char *memory = static_cast<unsigned char *>(malloc(bytes));
    unsigned char *expected = static_cast<unsigned char *>(malloc(bytes));
    assert(memory && expected);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(memory);
    const unsigned int values[] = {0, 0x80000000u, 0x3f000000u, 0xbf800000u, 0x7f800000u, 0x7fc12345u};
    for (unsigned int i = 0; i < sizeof(values) / sizeof(values[0]); ++i)
    {
        float scale;
        memcpy(&scale, &values[i], sizeof(scale));
        memset(memory, 0xa5, bytes);
        memcpy(expected, memory, bytes);
        memcpy(expected + offsetof(SessionReferenceMovementScaleView, movementScale), &values[i], sizeof(scale));
        SetSecondaryReferenceMovementScale(scale);
        assert(memcmp(memory, expected, bytes) == 0);
    }
    // The file getter follows the current owner, not cached file storage.
    unsigned char *second = static_cast<unsigned char *>(calloc(1, bytes));
    assert(second);
    SessionReferencesLifetimePrefixView *firstOwner = reinterpret_cast<SessionReferencesLifetimePrefixView *>(memory);
    SessionReferencesLifetimePrefixView *secondOwner = reinterpret_cast<SessionReferencesLifetimePrefixView *>(second);
    firstOwner->file = reinterpret_cast<AnimationFileView *>(memory + 0x100);
    secondOwner->file = reinterpret_cast<AnimationFileView *>(second + 0x200);
    assert(GetSecondaryReferenceAnimationFile() == firstOwner->file);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(second);
    assert(GetSecondaryReferenceAnimationFile() == secondOwner->file);
    secondOwner->file = 0;
    assert(GetSecondaryReferenceAnimationFile() == 0);
    free(second);
    // Host attached-file storage is distinct from its retained file and the reference file.
    SessionHostStorageView *host = static_cast<SessionHostStorageView *>(calloc(1, sizeof(*host)));
    SessionHostStorageView *other = static_cast<SessionHostStorageView *>(calloc(1, sizeof(*other)));
    assert(host && other);
    host->attachedFile = reinterpret_cast<AnimationDocumentView *>(memory + 0x300);
    host->retainedFile = reinterpret_cast<AnimationFileView *>(memory + 0x400);
    other->attachedFile = reinterpret_cast<AnimationDocumentView *>(memory + 0x500);
    g_SessionOwner43e4 = host;
    assert(GetSessionHostAttachedAnimationFile() == host->attachedFile);
    g_SessionOwner43e4 = other;
    assert(GetSessionHostAttachedAnimationFile() == other->attachedFile);
    other->attachedFile = 0;
    assert(GetSessionHostAttachedAnimationFile() == 0);
    // The separate actor-files owner is live and distinct from both reference files.
    SecondaryHostFilesView *files = static_cast<SecondaryHostFilesView *>(calloc(1, sizeof(*files)));
    SecondaryHostFilesView *newFiles = static_cast<SecondaryHostFilesView *>(calloc(1, sizeof(*newFiles)));
    assert(files && newFiles);
    files->file = reinterpret_cast<AnimationFileView *>(memory + 0x600);
    newFiles->file = reinterpret_cast<AnimationFileView *>(memory + 0x700);
    g_SecondaryActorFiles = files;
    assert(GetSecondaryHostAnimationFile() == files->file);
    g_SecondaryActorFiles = newFiles;
    assert(GetSecondaryHostAnimationFile() == newFiles->file);
    newFiles->file = 0;
    assert(GetSecondaryHostAnimationFile() == 0);
    free(files); free(newFiles);
    free(host); free(other);
    free(memory);
    free(expected);
    return 0;
}
