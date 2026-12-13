#include "SoundTestMenuLifetime.hpp"
#include "ChainRegistration.hpp"
#include "AsciiTextQueue.hpp"

extern "C" int __stdcall SoundTestMenuProbe(SoundTestMenuView *, ChainElement *,
    AsciiSceneView *, const CameraVector *, const char *, int, int);

// The factory is the original constructor/registration caller; independent
// lifetime and provider contexts preserve the real cleanup services.
extern "C" void *__stdcall SoundTestMenuLifetimeProbe(int operation, SoundTestMenuView *menu,
    RuntimeWorkerView *worker, ChainElement *element, AsciiSceneView *ascii,
    const CameraVector *position, const char *text, int value)
{
    if (operation == 0) return CreateSoundTestMenu();
    if (operation == 1) menu->~SoundTestMenuView();
    else if (operation == 2) delete menu;
    else if (operation == 3) worker->Stop();
    else if (operation == 4) menu->RegisterTasks();
    else if (operation == 5) AddToUpdateChain(element, value);
    else if (operation == 6) AddToDrawChain(element, value);
    else SoundTestMenuProbe(menu, element, ascii, position, text, value, operation - 7);
    return menu;
}
