#pragma once

struct SessionActorFileRecordView;

// Returns zero while the record stays in the active list, or -1 after recycle.
int __stdcall TickSessionActorRecord(SessionActorFileRecordView *record);
void RecycleSessionActorRecord(SessionActorFileRecordView *record);

// Timed control workers, named by the active flag in the tick caller. The
// compiler's private registers are not part of these source declarations.
int StepSessionActorRecordControl01(SessionActorFileRecordView *record);
int StepSessionActorRecordControl04(SessionActorFileRecordView *record);
int StepSessionActorRecordControl20000000(SessionActorFileRecordView *record);
int StepSessionActorRecordControl08(SessionActorFileRecordView *record);
int StepSessionActorRecordControl10(SessionActorFileRecordView *record);
int StepSessionActorRecordControl40(SessionActorFileRecordView *record);
int StepSessionActorRecordControl20(SessionActorFileRecordView *record);
int BounceSessionActorRecord(SessionActorFileRecordView *record);
int StepSessionActorRecordControl800000(SessionActorFileRecordView *record);
int StepSessionActorRecordControl2000000(SessionActorFileRecordView *record);
int StepSessionActorRecordControl8000000(SessionActorFileRecordView *record);
int StepSessionActorRecordControl400(SessionActorFileRecordView *record);
int StepSessionActorRecordControl20000(SessionActorFileRecordView *record);
int StepSessionActorRecordControl40000(SessionActorFileRecordView *record);
