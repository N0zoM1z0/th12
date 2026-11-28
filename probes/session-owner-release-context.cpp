// Adds the actual singleton release callers to the lower-cleanup receivers.
// This diagnostic address-anchor image is never run.
void __cdecl ReleaseSessionOwner43c4();
void __cdecl ReleaseSessionOwner4524();
extern "C" int __stdcall SessionLowerCleanupProbe(int operation, void *self, int amount);
extern "C" int __stdcall SessionOwnerReleaseProbe(int operation, void *self, int amount)
{
    if (operation == 10) ReleaseSessionOwner43c4();
    else if (operation == 11) ReleaseSessionOwner4524();
    else return SessionLowerCleanupProbe(operation, self, amount);
    return 0;
}
