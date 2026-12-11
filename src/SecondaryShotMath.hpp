#pragma once

struct SecondaryMotionPair;
struct SecondaryMotionView;

// Separate physical helpers beside the shot callback family. Nominal original
// types and caller ownership remain open where no incoming reference is known.
float __stdcall SecondaryShotPairLength(const SecondaryMotionPair *pair);
float __stdcall SecondaryShotVelocityLength(const SecondaryMotionView *motion);
float __stdcall SecondaryShotPairAngle(const SecondaryMotionPair *pair);
