#pragma once
#include "MainRuntime.hpp"

int __cdecl InitializeRuntimeScene();
int __fastcall InitializeRuntimeSceneResources(void *context);
int __fastcall UpdateRuntimeSceneCallback(void *context);
int __cdecl OpenRuntimeGameArchive();
void __cdecl UpdateRuntimeMusicFade();
void __cdecl LoadRuntimeSoundEffectResources();

void __stdcall InitializeRuntimeCameras(MainRuntimeView *runtime);
struct PauseRecordTimingView;
PauseRecordTimingView *__cdecl CreatePauseRecordTiming();

int __stdcall AdvanceRuntimeMode(MainRuntimeView *runtime);
