#include "SecondaryMasterScheduling.hpp"

int __fastcall SecondaryMasterUpdateCallback(void *context)
{
    return UpdateSecondaryMasterActors(static_cast<SecondaryMasterView *>(context));
}

int __fastcall SecondaryMasterDrawCallback(void *context)
{
    return 1;
}
