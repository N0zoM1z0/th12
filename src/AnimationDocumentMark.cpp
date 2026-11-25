#include "AnimationDocument.hpp"

// Partial physical views for document invalidation. Unobserved fields remain
// opaque; these do not establish complete renderer/VM allocation layouts.
namespace
{
struct DocumentVmView
{
    unsigned char unknown000[0x3f8];
    AnimationFileView *file;
    unsigned char unknown3fc[0x47c - 0x3fc];
    unsigned int flags;
};
struct DocumentVmNode
{
    DocumentVmView *vm;
    DocumentVmNode *next;
};
struct DocumentVmLists
{
    unsigned char unknown000[0x8856b8];
    DocumentVmNode *first;
    unsigned int unknown8856bc;
    DocumentVmNode *second;
};
typedef char DocumentVmFileOffset[(offsetof(DocumentVmView, file) == 0x3f8) ? 1 : -1];
typedef char DocumentVmFlagsOffset[(offsetof(DocumentVmView, flags) == 0x47c) ? 1 : -1];
typedef char DocumentVmFirstListOffset[(offsetof(DocumentVmLists, first) == 0x8856b8) ? 1 : -1];
typedef char DocumentVmSecondListOffset[(offsetof(DocumentVmLists, second) == 0x8856c0) ? 1 : -1];
}

void __stdcall MarkMenuFileAnimations(RenderBatchView *renderer, AnimationFileView *file)
{
    DocumentVmLists *lists = reinterpret_cast<DocumentVmLists *>(renderer);
    for (DocumentVmNode *node = lists->first; node; )
    {
        DocumentVmNode *next = node->next;
        DocumentVmView *vm = node->vm;
        if (vm->file == file) vm->flags |= 0x10000000;
        node = next;
    }
    for (DocumentVmNode *node = lists->second; node; )
    {
        DocumentVmNode *next = node->next;
        DocumentVmView *vm = node->vm;
        if (vm->file == file) vm->flags |= 0x10000000;
        node = next;
    }
}
