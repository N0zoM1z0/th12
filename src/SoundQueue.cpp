#include "SoundQueue.hpp"
#include "MainRuntime.hpp"
#include <string.h>

// External dependencies of the borrowed producer graph; separate TH12 owners.
void __cdecl TraceSoundQueue(const char *format, ...);
void __stdcall ClosePreparedMusic(SoundManagerQueueView *self);
int __stdcall LoadPreparedMusic(int index, const char *name);
int __stdcall StartPreparedMusic(int index);
int __stdcall FindSoundTrack(const char *name, SoundManagerQueueView *self);
HRESULT __stdcall RecreateMusicBuffers(MusicControllerView *self);
HRESULT __stdcall ConfigureMusicDecoder(MusicDecoderView *self, SoundTrackRecord *record, int offset);
HRESULT __stdcall RefillMusicBuffer(MusicSoundBaseView *self, SoundBufferView *buffer, int loop);
HRESULT __stdcall ResetMusicPosition(MusicControllerView *self);
HRESULT __stdcall PlayMusicStream(MusicControllerView *self);
HRESULT __stdcall StopMusicStream(MusicControllerView *self, int closeFile);
HRESULT __stdcall PauseMusicStream(MusicControllerView *self);
HRESULT __stdcall ResumeMusicStream(MusicControllerView *self);
HRESULT __stdcall UpdateMusicStream(MusicControllerView *self);

namespace
{
__forceinline unsigned char RuntimeByte(unsigned int offset)
{
    return reinterpret_cast<const unsigned char *>(&g_MainRuntime)[offset];
}
__forceinline void EnterSoundSection()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[11]);
        ++g_MainRuntime.criticalDepth[11];
    }
}
__forceinline void LeaveSoundSection()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[11]);
        --g_MainRuntime.criticalDepth[11];
    }
}
}

int __cdecl ProcessSoundQueue()
{
    EnterSoundSection();
    if (!g_SoundManagerQueue.enabled)
    {
        LeaveSoundSection();
        return 0;
    }
    SoundCommand *command = &g_SoundManagerQueue.commands[0];
    for (;;)
    {
        int repeat = 0;
        switch (command->opcode)
        {
        case 1:
            if (RuntimeByte(0x200) & 0x10)
            {
                if (command->step) goto AdvanceCommand;
                ClosePreparedMusic(&g_SoundManagerQueue);
            }
            LoadPreparedMusic(command->value, command->text);
            repeat = 1;
            goto RemoveCommand;
        case 2:
            if ((RuntimeByte(0x200) & 0x10) && command->value >= 0)
            {
                if (!command->step)
                {
                    if (StartPreparedMusic(command->value))
                        goto RemoveCommand;
                }
                else if (command->step == 2)
                {
                    if (g_SoundManagerQueue.musicController && FAILED(ResetMusicPosition(g_SoundManagerQueue.musicController)))
                        goto RemoveCommand;
                }
                else if (command->step == 5)
                {
                    SoundBufferView *buffer = g_SoundManagerQueue.musicController->GetBuffer(0);
                    command->value = g_SoundManagerQueue.musicController->decoder->record->dataSize != 0;
                    if (FAILED(RefillMusicBuffer(g_SoundManagerQueue.musicController, buffer, command->value)))
                        goto RemoveCommand;
                }
                else if (command->step == 7)
                    PlayMusicStream(g_SoundManagerQueue.musicController);
                else if (command->step >= 20)
                    goto RemoveCommand;
                goto AdvanceCommand;
            }
            if (!g_SoundManagerQueue.musicController) goto RemoveCommand;
            if (!command->step)
                StopMusicStream(g_SoundManagerQueue.musicController, 0);
            else if (command->step == 1)
            {
                if (g_SoundManagerQueue.musicController->busy) goto FinishedCommands;
                RecreateMusicBuffers(g_SoundManagerQueue.musicController);
            }
            else if (command->step == 2)
            {
                const char *name = command->value < 0 ? command->text :
                    g_SoundManagerQueue.filenames[command->value];
                int track = FindSoundTrack(name, &g_SoundManagerQueue);
                ConfigureMusicDecoder(g_SoundManagerQueue.musicController->decoder,
                    g_SoundManagerQueue.records + track, 0);
            }
            else if (command->step == 3)
            {
                SoundBufferView *buffer = g_SoundManagerQueue.musicController->GetBuffer(0);
                ResetMusicPosition(g_SoundManagerQueue.musicController);
                command->value = g_SoundManagerQueue.musicController->decoder->record->dataSize != 0;
                if (FAILED(RefillMusicBuffer(g_SoundManagerQueue.musicController, buffer, command->value)))
                    goto RemoveCommand;
            }
            else if (command->step == 4)
                PlayMusicStream(g_SoundManagerQueue.musicController);
            else if (command->step >= 7)
                goto RemoveCommand;
            goto AdvanceCommand;
        case 3:
            if (!g_SoundManagerQueue.musicController) goto RemoveCommand;
            if (!command->step) StopMusicStream(g_SoundManagerQueue.musicController, 1);
            else if (command->step == 1) goto RemoveCommand;
            goto AdvanceCommand;
        case 4:
            if (!g_SoundManagerQueue.musicController) goto RemoveCommand;
            if (!command->step) StopMusicStream(g_SoundManagerQueue.musicController, 1);
            else if (command->step == 1)
            {
                if (!g_SoundManagerQueue.thread) goto RemoveCommand;
                PostThreadMessageA(g_SoundManagerQueue.threadId, WM_QUIT, 0, 0);
            }
            else if (command->step == 2)
            {
                if (WaitForSingleObject(g_SoundManagerQueue.thread, 256))
                {
                    PostThreadMessageA(g_SoundManagerQueue.threadId, WM_QUIT, 0, 0);
                    --command->step;
                }
                else g_SoundManagerQueue.thread = 0;
            }
            else if (command->step == 3)
            {
                CloseHandle(g_SoundManagerQueue.thread);
                CloseHandle(g_SoundManagerQueue.musicEvent);
                g_SoundManagerQueue.thread = 0;
                delete g_SoundManagerQueue.musicController;
                g_SoundManagerQueue.musicController = 0;
            }
            else if (command->step == 10) goto RemoveCommand;
            goto AdvanceCommand;
        case 5:
        {
            TraceSoundQueue(g_SoundFadeTrace, command->value);
            float frames = static_cast<float>(command->value);
            MusicControllerView *controller = g_SoundManagerQueue.musicController;
            if (controller)
            {
                controller->fadeEnabled = 1;
                int duration = static_cast<int>(frames * 60.0);
                controller->fadeRemaining = duration;
                controller->fadeInitial = duration;
            }
            goto RemoveCommand;
        }
        case 6:
            if (RuntimeByte(0x1e3) == 1)
            {
                if (g_SoundManagerQueue.musicController->busy) goto FinishedCommands;
                PauseMusicStream(g_SoundManagerQueue.musicController);
            }
            goto RemoveCommand;
        case 7:
            if (RuntimeByte(0x1e3) == 1)
            {
                if (g_SoundManagerQueue.musicController->busy) goto FinishedCommands;
                ResumeMusicStream(g_SoundManagerQueue.musicController);
            }
            goto RemoveCommand;
        case 8:
            if (g_SoundManagerQueue.musicController) SetMusicBufferVolume(g_SoundManagerQueue.musicController, g_MusicVolume);
            goto RemoveCommand;
        default:
            goto FinishedCommands;
        }
RemoveCommand:
        // The native cursor advances along with the shift; repeat does not reset it.
        for (int moved = 0; moved < 31 && command->opcode; ++moved, ++command)
            *command = command[1];
        if (repeat) continue;
        break;
AdvanceCommand:
        ++command->step;
        break;
    }
FinishedCommands:
    if (RuntimeByte(0x1e4))
    {
        for (int i = 0; i < 12; ++i)
        {
            int sound = g_SoundManagerQueue.effects.ids[i];
            if (sound < 0) break;
            g_SoundManagerQueue.effects.ids[i] = -1;
            int samples = g_SoundManagerQueue.effects.counts[i];
            if (samples < 0)
            {
                SoundEffectRuntimeView *effect = reinterpret_cast<SoundEffectRuntimeView *>(
                    g_SoundManagerQueue.unknown1988) + sound;
                SoundBufferView *buffer = effect->buffer;
                effect->wasPlaying = 0;
                if (buffer)
                {
                    DWORD status;
                    buffer->GetStatus(&status);
                    effect->wasPlaying = status & 1;
                    effect->buffer->Stop();
                }
                g_SoundManagerQueue.effects.counts[i] = 0;
                continue;
            }
            int pan = 0;
            const int *cursor = g_SoundManagerQueue.effects.pans[i];
            for (int remaining = samples; remaining > 0; --remaining)
                pan = static_cast<int>(static_cast<unsigned int>(pan) +
                    static_cast<unsigned int>(*cursor++));
            if (samples > 0) pan /= samples;
            g_SoundManagerQueue.effects.counts[i] = 0;
            SoundEffectRuntimeView *effect = reinterpret_cast<SoundEffectRuntimeView *>(
                g_SoundManagerQueue.unknown1988) + sound;
            PlayQueuedSoundEffect(effect, pan);
        }
    }
    LeaveSoundSection();
    return g_SoundManagerQueue.commands[0].opcode;
}

void __stdcall PlayQueuedSoundEffect(SoundEffectRuntimeView *self, int pan)
{
    if (!self->buffer) return;
    self->buffer->Stop();
    self->buffer->SetCurrentPosition(0);
    self->buffer->SetPan(pan);
    self->pan = pan;
    if (g_SoundEffectVolume)
    {
        SoundBufferView *buffer = self->buffer;
        float level = static_cast<float>(g_SoundEffectVolume / 100.0);
        float remaining = static_cast<float>(1.0 - level);
        float cubic = static_cast<float>(static_cast<double>(remaining) * remaining * remaining);
        float gain = static_cast<float>(1.0 - cubic);
        int base = self->definition->volume + 5000;
        buffer->SetVolume(static_cast<int>(gain * base) - 5000);
    }
    else self->buffer->SetVolume(-10000);
    self->buffer->Play(0, 0, self->definition->playFlags);
}

DWORD WINAPI MusicStreamingThread(void *)
{
    BOOL done = FALSE;
    MSG message;
    do
    {
        DWORD wake = MsgWaitForMultipleObjects(1, &g_SoundManagerQueue.musicEvent, FALSE, INFINITE, 0x4bf);
        if (!g_SoundManagerQueue.musicController) done = TRUE;
        switch (wake)
        {
        case WAIT_OBJECT_0:
            if (g_SoundManagerQueue.musicController && g_SoundManagerQueue.musicController->active)
            {
                g_SoundManagerQueue.musicController->busy = 1;
                UpdateMusicStream(g_SoundManagerQueue.musicController);
                g_SoundManagerQueue.musicController->busy = 0;
            }
            break;
        case WAIT_OBJECT_0 + 1:
            while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE))
                if (message.message == WM_QUIT) done = TRUE;
            break;
        }
    } while (!done);
    return 0;
}

void __stdcall EnqueueSoundCommand(SoundManagerQueueView *self, int opcode,
    int value, const char *text)
{
    EnterSoundSection();
    for (int i = 0; i < 31; ++i)
    {
        if (self->commands[i].opcode) continue;
        self->commands[i].opcode = opcode;
        self->commands[i].value = value;
        strcpy(self->commands[i].text, text);
        self->commands[i].step = 0;
        break;
    }
    LeaveSoundSection();
}

SoundBufferView *MusicSoundBaseView::GetBuffer(DWORD index)
{
    if (!buffers) return NULL;
    if (index >= bufferCount) return NULL;
    return buffers[index];
}

void __stdcall SetMusicBufferVolume(MusicControllerView *self, int baseVolume)
{
    SoundBufferView **buffers = self->buffers;
    if (g_MusicVolume)
    {
        SoundBufferView *buffer = buffers[0];
        float level = static_cast<float>(g_MusicVolume / 100.0);
        float remaining = static_cast<float>(1.0 - level);
        float square = static_cast<float>(static_cast<double>(remaining) * remaining);
        float gain = static_cast<float>(1.0 - square);
        buffer->SetVolume(static_cast<int>(gain * (baseVolume + 5000)) - 5000);
    }
    else buffers[0]->SetVolume(-10000);
}
