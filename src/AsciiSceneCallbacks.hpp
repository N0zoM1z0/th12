#pragma once

struct AsciiSceneView;

int __stdcall DrawAsciiTextPass(AsciiSceneView *self, int pass);
int __stdcall DrawAsciiTextOverlay(AsciiSceneView *self);

int __fastcall AsciiTextQueueUpdateCallback(void *context);
int __fastcall AsciiTextDrawCallback(void *context);
int __fastcall AsciiTextOverlayDrawCallback(void *context);
