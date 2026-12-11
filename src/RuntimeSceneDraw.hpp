#pragma once

int __fastcall PrepareRuntimeSceneDraw(void *context);
int __fastcall SelectSecondaryRuntimeTarget(void *context);
int __fastcall SelectPrimaryRuntimeTarget(void *context);
int __fastcall RestoreRuntimeBackBuffer(void *context);
int __fastcall DrawRuntimePrimaryComposite(void *context);
int __fastcall DrawRuntimeSecondaryComposite(void *context);
int __fastcall DrawRuntimeOverlayComposite(void *context);
int __fastcall FinishRuntimeSceneDraw(void *context);
