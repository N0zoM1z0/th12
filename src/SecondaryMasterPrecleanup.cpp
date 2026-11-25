#include "SecondaryMasterLifecycle.hpp"
#include "AnimationDocument.hpp"

namespace
{
struct MasterDocumentVmView
{
    unsigned char unknown000[0x3f8];
    AnimationFileView *file;
    unsigned char unknown3fc[0x47c - 0x3fc];
    unsigned int flags;
};
struct MasterDocumentVmNode
{
    MasterDocumentVmView *vm;
    MasterDocumentVmNode *next;
};
struct MasterDocumentVmLists
{
    unsigned char unknown000[0x8856b8];
    MasterDocumentVmNode *first;
    unsigned int unknown8856bc;
    MasterDocumentVmNode *second;
};
typedef char MasterVmFileOffset[(offsetof(MasterDocumentVmView, file) == 0x3f8) ? 1 : -1];
typedef char MasterVmFlagsOffset[(offsetof(MasterDocumentVmView, flags) == 0x47c) ? 1 : -1];
}

void __stdcall PrepareSecondaryMasterDestruction(SecondaryMasterView *self)
{
    MasterDocumentVmLists *lists = reinterpret_cast<MasterDocumentVmLists *>(g_RenderBatch);
    AnimationDocumentSlotsView *slots = reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch);
    AnimationDocumentView **slot = &slots->files[8];
    int remaining = 4;
    do
    {
        AnimationDocumentView *file = *slot;
        {
            MasterDocumentVmNode *node = lists->first;
            while (node)
            {
                MasterDocumentVmNode *next = node->next;
                MasterDocumentVmView *vm = node->vm;
                if (reinterpret_cast<void *>(vm->file) == file)
                    vm->flags |= 0x10000000;
                node = next;
            }
        }
        {
            MasterDocumentVmNode *node = lists->second;
            while (node)
            {
                MasterDocumentVmNode *next = node->next;
                MasterDocumentVmView *vm = node->vm;
                if (reinterpret_cast<void *>(vm->file) == file)
                    vm->flags |= 0x10000000;
                node = next;
            }
        }
        ++slot;
        --remaining;
    } while (remaining);

    for (SecondaryMasterActorNodeView *node = self->first; node; )
    {
        SecondaryMasterActorNodeView *next = node->next;
        SecondaryActorDeleteView *actor = node->actor;
        if (actor)
            delete actor;
        node = next;
    }
    self->unknown074 = 0;
    self->slot01c = 0;
    ChainElement *update = self->updateChain;
    if (update)
        update->flags &= ~2u;
    ChainElement *draw = self->drawChain;
    if (draw)
        draw->flags &= ~2u;
}
