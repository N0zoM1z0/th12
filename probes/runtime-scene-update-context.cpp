#include "RuntimeSceneStartup.hpp"
extern "C" int __stdcall RuntimeSceneUpdateProbe(int operation, MainRuntimeView *runtime)
{
    if (operation == 0) return UpdateRuntimeSceneCallback(runtime);
    if (operation == 2) return reinterpret_cast<int>(&UpdateRuntimeSceneCallback);
    return AdvanceRuntimeMode(runtime);
}
