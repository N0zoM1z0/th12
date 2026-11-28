#pragma once
#include "CameraVector.hpp"

int __fastcall IsSessionActorPositionOutside(const CameraVector *position,
    float halfWidth, float halfHeight);

struct SessionActorFileRecordView;
int __stdcall BeginSessionActorRecordCleanup(SessionActorFileRecordView *record);
void __stdcall SweepSessionActorRecords(int filter);
