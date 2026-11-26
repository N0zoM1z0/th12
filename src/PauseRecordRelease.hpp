#pragma once
struct PauseRecordTimingView;
extern PauseRecordTimingView *g_PauseRecordTiming;
void __stdcall ReleasePauseRecordTiming(PauseRecordTimingView *self);
