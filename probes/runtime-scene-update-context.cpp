#include "RuntimeSceneStartup.hpp"
extern "C" int __stdcall RuntimeSceneUpdateProbe(int operation, MainRuntimeView *runtime)
{
    if (operation == 0) return UpdateRuntimeSceneCallback(runtime);
    return AdvanceRuntimeMode(runtime);
}
