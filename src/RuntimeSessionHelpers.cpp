#include "RuntimeSessionLifetime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundQueue.hpp"

void SessionSettingsPrefixView::RegisterContinue()
{
    ++continueCount;
    if (continueCount >= 10) continueCount = 9;
}

void __stdcall ShowSessionTransitionOverlay(float x, float y)
{
    CameraVector position = {x, y, 0.0f};
    AsciiSceneView *ascii = g_AsciiScene;
    if (!ascii->transitionVmId)
        ascii->transitionVmId = CreateSceneAnimationVmId(
            ascii->transitionFile, 0x12, 0x17, &position, 0).value;
}

void __cdecl StopSessionSoundEffects()
{
    g_SoundManagerQueue.effects.ids[0] = -1;
    SoundEffectRuntimeView *records = reinterpret_cast<SoundEffectRuntimeView *>(
        g_SoundManagerQueue.unknown1988);
    DWORD status;
    for (int i = 0; i < 60; ++i)
    {
        SoundEffectRuntimeView *record = records + i;
        SoundBufferView *buffer = record->buffer;
        record->wasPlaying = 0;
        if (buffer)
        {
            buffer->GetStatus(&status);
            record->wasPlaying = status & 1;
            record->buffer->Stop();
        }
    }
}
