#pragma once
#include "EndingSceneLifetime.hpp"

EndingSceneView *__cdecl CreateEndingScene();
int __stdcall InitializeEndingScene(EndingSceneView *self);
int __stdcall UpdateEndingScene(EndingSceneView *self);
int __fastcall EndingSceneUpdateCallback(void *context);
int __fastcall EndingSceneDrawCallback(void *context);

// Script instructions and actual resource services.
int __stdcall UpdateEndingScript(EndingSceneAnimationsView *self);
char *__stdcall DecodeEndingMessage(const unsigned char *encoded);
unsigned char *__stdcall ReloadEndingScript(const char *filename);
int __stdcall LoadEndingAnimationDocumentForOwner(EndingSceneAnimationsView *self);
int __cdecl LoadEndingAnimationDocument();
unsigned __cdecl EndingAnimationLoadWorker();
