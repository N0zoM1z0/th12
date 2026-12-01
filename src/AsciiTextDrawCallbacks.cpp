#include "AsciiSceneCallbacks.hpp"

int __fastcall AsciiTextDrawCallback(void *context)
{
    return DrawAsciiTextPass(static_cast<AsciiSceneView *>(context), 0);
}

int __fastcall AsciiTextOverlayDrawCallback(void *context)
{
    return DrawAsciiTextOverlay(static_cast<AsciiSceneView *>(context));
}
