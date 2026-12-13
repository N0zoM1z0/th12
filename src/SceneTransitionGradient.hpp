#pragma once
#include "SceneTransitionDrawing.hpp"

// The four colors follow triangle-strip vertex order, not perimeter order.
void __stdcall DrawSceneTransitionGradient(const SceneTransitionRectangle *rectangle,
    unsigned int topLeft, unsigned int topRight, unsigned int bottomLeft, unsigned int bottomRight);
