#include "SessionOwner43c4Initialization.hpp"
// Keep both registration callbacks reachable as distinct functions.
extern "C" int __stdcall SessionBombDispatchProbe(void *context,int draw)
{
    ChainCallback callback=draw?SessionOwner43c4DrawCallback:SessionOwner43c4UpdateCallback;
    return callback(context);
}
