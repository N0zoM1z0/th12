#include "SoundTestMenu.hpp"
#include "AsciiTextQueue.hpp"

extern const char g_SoundTestHeading[] = "Sound Test\n";
extern const char g_SoundTestEffectFormat[] = "S.E. %d";
extern const char g_ScriptViewerQuit[], g_ScriptViewerCursor[];

int __stdcall DrawSoundTestMenu(SoundTestMenuView *self)
{
    CameraVector position = {0.0f, 0.0f, 0.0f};
    g_AsciiScene->QueueSmallTextFormat(&position, g_SoundTestHeading);
    switch (self->state)
    {
    case 1:
    {
        CameraVector position = {42.0f, 16.0f, 0.0f};
        g_AsciiScene->QueueSmallTextFormat(&position, g_SoundTestEffectFormat,
            self->sounds.position.current);
        position.y = 26.0f;
        g_AsciiScene->QueueSmallTextFormat(&position, g_ScriptViewerQuit);
        position.x = 32.0f;
        position.y = static_cast<float>(self->choices.position.current * 10.0 + 16.0);
        g_AsciiScene->QueueSmallTextFormat(&position, g_ScriptViewerCursor);
        g_AsciiScene->selectedIndex = -1;
        break;
    }
    }
    return 1;
}
