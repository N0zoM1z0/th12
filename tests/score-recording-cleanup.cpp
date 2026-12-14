#include "ScoreRecordingCleanup.hpp"
#include <assert.h>
#include <stdlib.h>
#include <new>

ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;

namespace
{
struct GuardedWorkspace
{
    unsigned int before;
    ReplayRecordingWorkspacePrefixView workspace;
    unsigned int after;
};
GuardedWorkspace *allocation;
ReplayRecordingWorkspacePrefixView *expectedDelete;
unsigned int deleted;
bool deletingGlobal;

void Initialize(GuardedWorkspace &storage, unsigned int mask)
{
    storage.before = 0x11223344u;
    storage.after = 0x55667788u;
    storage.workspace.header = mask & 1 ? malloc(24) : 0;
    storage.workspace.payload = mask & 2 ? malloc(448) : 0;
    assert(!(mask & 1) || storage.workspace.header);
    assert(!(mask & 2) || storage.workspace.payload);
}
void Check(const GuardedWorkspace &storage)
{
    assert(storage.before == 0x11223344u && storage.after == 0x55667788u);
    assert(!storage.workspace.header && !storage.workspace.payload);
}
}

void operator delete(void *pointer)
{
    if (pointer == expectedDelete && allocation)
    {
        Check(*allocation);
        if (deletingGlobal)
            assert(g_ReplayRecordingWorkspace == expectedDelete);
        ++deleted;
        GuardedWorkspace *storage = allocation;
        allocation = 0;
        free(storage);
    }
    else
        free(pointer);
}

int main()
{
    GuardedWorkspace other;
    Initialize(other, 0);
    for (unsigned int mask = 0; mask < 4; ++mask)
    {
        GuardedWorkspace local;
        Initialize(local, mask);
        g_ReplayRecordingWorkspace = &other.workspace;
        ReleaseScoreRecordingBuffers(&local.workspace);
        Check(local);
        ReleaseScoreRecordingBuffers(&local.workspace);
        Check(local);
        assert(g_ReplayRecordingWorkspace == &other.workspace);

        allocation = static_cast<GuardedWorkspace *>(malloc(sizeof(GuardedWorkspace)));
        assert(allocation);
        Initialize(*allocation, mask);
        expectedDelete = &allocation->workspace;
        deletingGlobal = false;
        size_t address = reinterpret_cast<size_t>(expectedDelete);
        assert(reinterpret_cast<size_t>(DeleteScoreRecordingWorkspace(expectedDelete)) == address);
        assert(!allocation && deleted == mask * 2 + 1);
        assert(g_ReplayRecordingWorkspace == &other.workspace);

        allocation = static_cast<GuardedWorkspace *>(malloc(sizeof(GuardedWorkspace)));
        assert(allocation);
        Initialize(*allocation, mask);
        expectedDelete = &allocation->workspace;
        deletingGlobal = true;
        g_ReplayRecordingWorkspace = expectedDelete;
        DestroyScoreRecordingWorkspace();
        assert(!allocation && deleted == mask * 2 + 2);
        assert(!g_ReplayRecordingWorkspace);
        DestroyScoreRecordingWorkspace();
        assert(deleted == mask * 2 + 2 && !g_ReplayRecordingWorkspace);
        expectedDelete = 0;
    }
    Check(other);
    return 0;
}
