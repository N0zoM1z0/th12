#include "SessionActorFilesLifetime.hpp"
#include <new>

// Compile-only dynamic inputs. This address-anchor image is never executed.
extern "C" unsigned int __stdcall SessionActorFilesProbe(int operation,SessionActorFilesStorageView *self)
{
    if (operation==0) return reinterpret_cast<unsigned int>(CreateSessionActorFiles());
    if (operation==1) return reinterpret_cast<unsigned int>(new (self) SessionActorFilesStorageView);
    if (operation==2) return InitializeSessionActorFiles(self);
    if (operation==3) { self->~SessionActorFilesStorageView(); return 0; }
    if (operation==4) ResetSessionActorFiles();
    else ReleaseSessionActorFiles();
    return 0;
}
