#include "SessionActorFilesLifetime.hpp"
#include "SessionHostLifetime.hpp"

extern "C" unsigned int __stdcall SessionActorFilesProbe(int,SessionActorFilesStorageView *);

// Actual factories retain the shared VM constructor's address use. This is
// a compile-only context, not an original combined production entry point.
extern "C" unsigned int __stdcall SessionActorFilesHostProbe(int operation,SessionActorFilesStorageView *self)
{
    if(operation==5)return reinterpret_cast<unsigned int>(CreateSessionHost());
    return SessionActorFilesProbe(operation,self);
}
