#pragma once
#include "AnimationVmBindings.hpp"

// Bit 1 of the VM's flags word at47C, including related VMs when marker018
// permits traversal. The ID itself is never cleared by these operations.
void __stdcall SetSecondaryAnimationFlagBit1(const unsigned int *id);
void __stdcall ClearSecondaryAnimationFlagBit1(const unsigned int *id);
