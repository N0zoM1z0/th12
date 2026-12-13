#pragma once
#include "AnimationDrawingViews.hpp"
#include "RenderBatch.hpp"

// Independent native strip-texture writers. Positions are supplied by the
// caller and are left untouched. Original call-site ownership remains open.
int __stdcall FillAnimationStripAlongU(AnimationDrawVmView *vm, RenderVertex *vertices, int count);
int __stdcall FillAnimationStripAlongV(AnimationDrawVmView *vm, RenderVertex *vertices, int count);
