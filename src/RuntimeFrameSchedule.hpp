#pragma once
#include "RuntimeFramePresent.hpp"

int __stdcall ScheduleRuntimeFrameAdaptive(RuntimeFramePacingView *self);
int __stdcall ScheduleRuntimeFrameFixed(RuntimeFramePacingView *self);
int __stdcall ScheduleRuntimeFramePaced(RuntimeFramePacingView *self);
