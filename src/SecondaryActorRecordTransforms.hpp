#pragma once

struct SecondaryActorConstructionState;

// Native standalone state hooks: record conversion and reference/record motion.
int __stdcall TransformSecondaryRecordsInMesh(SecondaryActorConstructionState *state);
int __stdcall AdjustSecondaryRecordMotion(SecondaryActorConstructionState *state);
