#pragma once
#include "ReplaySessionPreparation.hpp"

struct ReplayPlaybackHeaderView
{
    unsigned int unknown000;
    int recordCount;
};
struct ReplayPlaybackCursorView
{
    ReplayInputRecordView *recordStart,*record;
    unsigned char *sampleStart,*sample;
    ReplayPlaybackHeaderView *header;
    int index;
    ReplayLinkView<ReplayFrameCursorView> link;
};
struct ReplayInputPlaybackView
{
    unsigned char unknown000[0xa8];
    ReplayPlaybackCursorView cursors[8];
    unsigned char unknown1c8[4];
    unsigned char fps,unknown1cd[3];
    int frameCounter;
    ChainElement *auxiliaryChain;
    int activeStage;
    int ReadFrame();
};
typedef char ReplayInputPlaybackLayout[(
    sizeof(ReplayPlaybackCursorView)==sizeof(ReplayFrameCursorView) &&
    offsetof(ReplayPlaybackCursorView,record)==4 &&
    offsetof(ReplayPlaybackCursorView,sample)==0x0c &&
    offsetof(ReplayPlaybackCursorView,header)==0x10 &&
    offsetof(ReplayPlaybackCursorView,index)==0x14 &&
    offsetof(ReplayInputPlaybackView,cursors)==0xa8 &&
    offsetof(ReplayInputPlaybackView,fps)==0x1cc &&
    offsetof(ReplayInputPlaybackView,frameCounter)==0x1d0 &&
    offsetof(ReplayInputPlaybackView,activeStage)==0x1d8)?1:-1];

int __fastcall ReplayInputPlaybackCallback(void *context);
void __cdecl ShowReplayEndMenu();
