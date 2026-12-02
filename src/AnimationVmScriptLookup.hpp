#pragma once
#include "AnimationVmBindings.hpp"

// Search starts at the VM's embedded draw node, including the VM itself.
AnimationVmId __stdcall FindSecondaryAnimationByScript(unsigned int *id,int script);
