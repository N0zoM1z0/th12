#include "SecondaryMasterLifecycle.hpp"
#include <new>

SecondaryMasterView *__stdcall CreateSecondaryMaster(const char *filename)
{
    SecondaryMasterView *self = new SecondaryMasterView;
    if (InitializeSecondaryHost(self, filename) != 0)
    {
        if (self)
        {
            DestroySecondaryMaster(self);
            ::operator delete(self);
        }
        return 0;
    }
    return self;
}

void __cdecl DeleteSecondaryMaster()
{
    SecondaryMasterView *self = g_SecondaryMaster;
    if (self)
    {
        DestroySecondaryMaster(self);
        ::operator delete(self);
    }
}
