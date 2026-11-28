#pragma once

// Separate physical owners of the wrapped angle difference also used by the
// ribbon segments (0042E770); identical code does not merge their callers.
float __stdcall SecondaryDamageAngleDifference(float target, float current);
float __stdcall SessionActorRecordAngleDifference(float target, float current);
float __stdcall SecondaryShotAngleDifference(float target, float current);
