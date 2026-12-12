#pragma once

struct SessionHostStorageView;
struct CameraVector;

int __stdcall DrawSessionHostHud(SessionHostStorageView *host);
int __stdcall DrawSessionHostOverlay(SessionHostStorageView *host);
void __stdcall QueueAsciiGroupedNumber(const CameraVector *position, int value);
void __stdcall ReadSessionDistortionBestTime(int *seconds, int *hundredths);
