#include "Chain.hpp"

// Independent logical manager input; the draw owner reads its own live global.
extern "C" int __stdcall ChainExecutionProbe(int kind, ChainManagerView *manager)
{
    if (kind == 0) return manager->ExecuteUpdateChain();
    return ExecuteDrawChain();
}
