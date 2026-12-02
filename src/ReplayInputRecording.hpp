#pragma once
#include "ReplaySessionPreparation.hpp"

// Independent physical projection of the existing replay owner.
struct ReplayInputRecordingView
{
    unsigned char unknown000[0xa0];
    ReplayLinkView<ReplayInputChunkView> *currentFrameLink;
    unsigned char unknown0a4[0x1d0-0xa4];
    int frameCounter;
    ChainElement *auxiliaryChain;
    int activeStage;
    int RecordFrame();
};
typedef char ReplayInputRecordingLayout[(
    offsetof(ReplayInputRecordingView,currentFrameLink)==0xa0 &&
    offsetof(ReplayInputRecordingView,frameCounter)==0x1d0 &&
    offsetof(ReplayInputRecordingView,activeStage)==0x1d8)?1:-1];

int __fastcall ReplayInputRecordingCallback(void *context);
