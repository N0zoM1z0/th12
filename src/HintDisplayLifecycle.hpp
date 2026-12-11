#pragma once
#include "HintDisplay.hpp"

int __stdcall InitializeHintDisplayOwner(HintDisplayOwnerView *owner);
void __stdcall DestroyHintDisplayOwner(HintDisplayOwnerView *owner);
HintDisplayOwnerView *__cdecl CreateHintDisplayOwner();
HintDisplayOwnerView *__stdcall DestroyAndFreeHintDisplayOwner(HintDisplayOwnerView *owner);
void __stdcall DeleteHintDisplayOwner(HintDisplayOwnerView *owner);
