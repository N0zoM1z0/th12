#include "MainRuntimeMode.hpp"

extern "C" void __stdcall MainRuntimeModeProbe(MainRuntimeView *runtime,int mode)
{SetNextRuntimeMode(runtime,mode);}
