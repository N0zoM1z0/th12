#pragma once
#include "StageSceneStorage.hpp"

// Existing stage/global cells and the filename workspace shared with ECL loads.
extern StageResourceView *g_StageSecondary;
extern unsigned int g_StageVariant, g_StageResourceFlags;
extern char g_SecondaryProgramFilename[];
extern const char g_StageResourceLoadError[], g_StageAnimationLoadError[];

int __stdcall LoadStageSceneStorage(StageSceneStorageView *, const char *filename);
int __fastcall StageSceneUpdateCallback(void *context);
int __fastcall StageSceneDrawCallback(void *context);
int __fastcall StageSceneOverlayCallback(void *context);
// Observed callback targets; full update/drawing implementations remain open.
int __stdcall UpdateStageSceneStorage(StageSceneStorageView *);
int __stdcall DrawStageSceneStorage(StageSceneStorageView *);
int __stdcall DrawStageSceneOverlay(StageSceneStorageView *);
