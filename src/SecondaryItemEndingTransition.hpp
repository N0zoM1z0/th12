#pragma once
#include "SecondaryItemFactory.hpp"

// Transition to the ending-controller item state, when the controller permits it.
int __stdcall TrySecondaryItemEndingTransition(SecondaryItemView *item);
