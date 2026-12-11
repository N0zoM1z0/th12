#pragma once
#include "MainRuntime.hpp"

int __cdecl InitializeRuntimeScene();
int __fastcall InitializeRuntimeSceneResources(void *context);
int __fastcall UpdateRuntimeSceneCallback(void *context);
int __cdecl OpenRuntimeGameArchive();
void __cdecl UpdateRuntimeMusicFade();
void __cdecl LoadRuntimeSoundEffectResources();

// Remaining directly observed, not yet reconstructed owners.
void __stdcall InitializeRuntimeCameras(MainRuntimeView *runtime); // 430BE0
int __stdcall AdvanceRuntimeMode(MainRuntimeView *runtime); // 4311E0
struct PauseRecordTimingView;
PauseRecordTimingView *__cdecl CreatePauseRecordTiming(); // 41CAD0
