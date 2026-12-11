#include "ScriptTestDrawing.hpp"
#include "AsciiTextQueue.hpp"

extern "C" void __stdcall AsciiSmallTextProbe(AsciiSceneView *,
    const CameraVector *, const char *, int, double, const char *, int);

// Independent formatter context and the real state receiver. No allocation or
// original nominal class is implied by this bounded diagnostic image.
extern "C" int __stdcall ScriptTestDrawingProbe(ScriptTestDrawingView *viewer,
    AsciiSceneView *ascii, const CameraVector *position, const char *format,
    int integer, double real, const char *text, int mode)
{
    AsciiSmallTextProbe(ascii, position, format, integer, real, text, mode);
    return DrawScriptTest(viewer);
}
