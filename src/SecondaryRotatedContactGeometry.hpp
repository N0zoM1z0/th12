#pragma once
#include "CameraVector.hpp"

struct SecondaryActorReferencesView;

// Geometry-only test of a segment rectangle rooted at the supplied point.
int __stdcall ClassifyRotatedSecondaryContactGeometry(const CameraVector *position,
    float angle, float width, float length);
// Centered rectangle test against the explicit reference owner, with contact
// state transition on an eligible inner hit.
int __stdcall ClassifyCenteredSecondaryContact(SecondaryActorReferencesView *owner,
    const CameraVector *position, float angle, float width, float length);
