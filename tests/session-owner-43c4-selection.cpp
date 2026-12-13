#include "SoundQueue.hpp"
#include "SessionHostState.hpp"
#include "SessionLowerCleanup.hpp"
#include <assert.h>
#include <string.h>
void __cdecl UpdateSessionOwner43c4Selection();
void *g_SessionOwner43c4;
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection;
namespace {int visits; SessionVmOwner43c4View *expected;}
int __stdcall EnterSessionOwner43c4Selection(SessionVmOwner43c4View *owner)
{assert(owner==expected);++visits;owner->selectionGate=0;return 0;}
int main()
{
    union {double alignment; unsigned char bytes[sizeof(SessionVmOwner43c4View)];} storage;
    memset(&storage,0,sizeof(storage));expected=reinterpret_cast<SessionVmOwner43c4View *>(storage.bytes);g_SessionOwner43c4=expected;
    for(int gate=0;gate<=2;++gate)for(int primary=-1;primary<=3;++primary)for(int secondary=0;secondary<2;++secondary)
    {
        expected->selectionGate=gate;g_SessionHostPrimarySelection=primary;g_SessionHostSecondarySelection=secondary;visits=0;
        UpdateSessionOwner43c4Selection();int called=gate!=0 && primary*2+secondary==1;
        assert(visits==called && expected->selectionGate==(called?0:gate));
    }
    return 0;
}
// The other normal-COFF members of SessionStateLeaves2 are not exercised.
SoundManagerQueueView g_SoundManagerQueue;
SessionRetainedPoolPrefixView *g_SessionRetainedPool;
void *g_SessionOwner43e4;
SessionSettingsPrefixView g_SessionSettings;
void __stdcall UpdateSessionHostBombs(void *,int,int){assert(false);}
