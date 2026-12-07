#pragma once
#include "SecondaryProgramFile.hpp"
#include "Chain.hpp"
#include "StageScript.hpp"

struct AnimationFileView;
struct AnimationDocumentView;
struct SecondaryActorDeleteView;
struct SecondaryMasterActorNodeView;

// Observed 7Ch allocation. Unknown bytes and overlapping/indexed accesses do
// not establish original member names, array capacity or actor ownership.
struct SecondaryMasterView
{
    SecondaryMasterView();
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain, *drawChain;
    unsigned char unknown010[8];
    unsigned int value018;
    SecondaryActorDeleteView *slot01c;
    unsigned char unknown020[0x3c - 0x20];
    unsigned int flags;
    AnimationFileView *actorFile;
    AnimationDocumentView *firstExtensionDocument;
    unsigned char unknown048[0x50 - 0x48];
    StageTimerView time;
    SecondaryProgramView *program;
    SecondaryMasterActorNodeView *first, *last;
    int count;
    unsigned int unknown074, unknown078;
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
typedef char SecondaryMasterFirstExtensionDocumentOffset[
    (offsetof(SecondaryMasterView, firstExtensionDocument) == 0x44) ? 1 : -1];
typedef char SecondaryMasterSize[(sizeof(SecondaryMasterView) == 0x7c) ? 1 : -1];
typedef char SecondaryMasterTimerOffset[
    (offsetof(SecondaryMasterView, time) == 0x50) ? 1 : -1];
typedef char SecondaryMasterProgramOffset[
    (offsetof(SecondaryMasterView, program) == 0x64) ? 1 : -1];
typedef char SecondaryMasterActorsOffset[
    (offsetof(SecondaryMasterView, first) == 0x68) ? 1 : -1];
typedef char SecondaryMasterSlotOffset[
    (offsetof(SecondaryMasterView, slot01c) == 0x1c) ? 1 : -1];
typedef char SecondaryHostFilesOffset[
    (offsetof(SecondaryHostFilesView, file) == 0x4debdc) ? 1 : -1];

extern SecondaryMasterView *g_SecondaryMaster;
extern SecondaryHostFilesView *g_SecondaryActorFiles;
extern const char g_SecondaryAnimationLoadError[];

inline SecondaryMasterView::SecondaryMasterView()
{
    time.flags &= ~1u;
    memset(this, 0, sizeof(*this));
    stateFlags |= 2u;
    g_SecondaryMaster = this;
}

void __cdecl PauseSecondaryMasterChains();
void __stdcall SetSecondaryHostFlag03C(unsigned int bit);
int __stdcall InitializeSecondaryHost(SecondaryMasterView *self, const char *filename);
