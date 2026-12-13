#pragma once
#include "SessionLowerCleanup.hpp"
#include "StageSceneObjects.hpp"

// Physical tail projection of the existing owner, without changing its
// accepted lifetime declaration or introducing another allocation.
struct SessionOwner43c4SweepFields
{
    unsigned char unknown000[0x504];
    StageMeshView *mesh;
    CameraVector position;
    float value514, value518;
};
typedef char SessionOwnerSweepLayout[(offsetof(SessionOwner43c4SweepFields,mesh)==0x504 &&
    offsetof(SessionOwner43c4SweepFields,position)==0x508 &&
    offsetof(SessionOwner43c4SweepFields,value518)==0x518)?1:-1];
int __stdcall InitializeSessionOwner43c4Sweep(SessionVmOwner43c4View *owner);
int __stdcall UpdateSessionOwner43c4Sweep(SessionVmOwner43c4View *owner);
