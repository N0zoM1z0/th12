#pragma once
#include "HintData.hpp"
#include "CameraVector.hpp"

HintDataView *__stdcall CreateRecordedHint(HintOwnerView *owner, const CameraVector *position, const char *text);
