#include "SessionRetainedPoolLifetime.hpp"
#include "SessionHostLifetime.hpp"

extern "C" unsigned int __stdcall SessionRetainedPoolProbe(int,SessionRetainedPoolStorageView *);

// Both actual factories use the VM constructor. Host construction also takes
// its address for native C++ array construction. This diagnostic is never run
// and makes no claim about an original combined production entry point.
extern "C" unsigned int __stdcall SessionRetainedPoolRecordHostProbe(int operation,SessionRetainedPoolStorageView *self)
{
    if(operation==4)return reinterpret_cast<unsigned int>(CreateSessionHost());
    return SessionRetainedPoolProbe(operation,self);
}
