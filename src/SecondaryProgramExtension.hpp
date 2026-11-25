#pragma once
#include "SecondaryProgramFile.hpp"
#include "Chain.hpp"
#include "StageScript.hpp"

struct AnimationFileView;
struct AnimationDocumentView;

// Reviewed prefix only. Document pointer stores at +44 and timer/program
// accesses at +50/+64 do not establish a complete master allocation or arrays.
struct SecondaryMasterView
{
    unsigned char unknown000[8];
    ChainElement *updateChain, *drawChain;
    unsigned char unknown010[0x3c - 0x10];
    unsigned int flags;
    AnimationFileView *actorFile;
};
struct SecondaryHostFilesView
{
    unsigned char unknown000[0x4debdc];
    AnimationFileView *file;
};

typedef char SecondaryMasterUpdateChainOffset[
    (offsetof(SecondaryMasterView, updateChain) == 8) ? 1 : -1];
typedef char SecondaryMasterDrawChainOffset[
    (offsetof(SecondaryMasterView, drawChain) == 12) ? 1 : -1];
typedef char SecondaryMasterFlagsOffset[
    (offsetof(SecondaryMasterView, flags) == 0x3c) ? 1 : -1];
typedef char SecondaryMasterFileOffset[
    (offsetof(SecondaryMasterView, actorFile) == 0x40) ? 1 : -1];
typedef char SecondaryHostFilesOffset[
    (offsetof(SecondaryHostFilesView, file) == 0x4debdc) ? 1 : -1];

extern SecondaryMasterView *g_SecondaryMaster;
extern SecondaryHostFilesView *g_SecondaryActorFiles;
extern const char g_SecondaryAnimationLoadError[];

void __cdecl PauseSecondaryMasterChains();
int __stdcall InitializeSecondaryHost(SecondaryMasterView *self, const char *filename);
