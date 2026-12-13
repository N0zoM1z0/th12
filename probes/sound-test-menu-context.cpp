#include "SoundTestMenu.hpp"
#include "AsciiTextQueue.hpp"
#include "SoundEffectEnqueue.hpp"

extern "C" void __stdcall AsciiSmallTextProbe(AsciiSceneView *,
    const CameraVector *, const char *, int, double, const char *, int);

extern "C" int __stdcall SoundTestMenuProbe(SoundTestMenuView *menu, ChainElement *element,
    AsciiSceneView *ascii, const CameraVector *position, const char *text, int value, int operation)
{
    // The registered chain receives both actual callbacks. Keep the
    // independent text and sound provider operands live as well.
    if (operation == 0)
        element->SetCallback(SoundTestUpdateCallback);
    else if (operation == 1)
        element->SetCallback(SoundTestDrawCallback);
    else if (operation == 2)
        AsciiSmallTextProbe(ascii, position, text, value, 1.0, text, value);
    else if (operation == 3)
        QueueMenuSound(value, value);
    else if (operation == 4)
        RequestSoundEffectStop(value);
    else
        MoveMenuSelection(&menu->choices, value);
    element->context = menu;
    return 1;
}
