#pragma once
#include "SessionLowerCleanup.hpp"
#include "CameraVector.hpp"

struct SessionTransitionNodeView
{
    CameraVector position;
    unsigned char unknown00c[8];
};

// Observed common physical fields of the three session-object families. The
// original nominal hierarchy and the remaining constructor fields are unproved.
struct SessionObjectTransitionView : SessionOwnedNodeView
{
    int transitionState;
    unsigned char unknown010[0x50 - 0x10];
    CameraVector position;
    unsigned char unknown05c[0xc];
    float angle, length;
    unsigned char unknown070[0x44c - 0x70];
    int protection;
    unsigned char unknown450[0x46e - 0x450];
    short nodeScript;
    int nodeCount;
    unsigned char unknown474[6];
    short lineScript;
    unsigned char unknown47c[0x4a6 - 0x47c];
    short clippedLineScript;
    unsigned char unknown4a8[0xf9c - 0x4a8];
    SessionTransitionNodeView *nodes;

    int TransitionLine(int emitItems, int respectProtection);
    int TransitionClippedLine(int emitItems, int respectProtection);
    int TransitionNodes(int emitItems, int respectProtection);
};
typedef char SessionObjectTransitionLayout[(
    sizeof(SessionTransitionNodeView) == 0x14 &&
    offsetof(SessionObjectTransitionView, transitionState) == 0xc &&
    offsetof(SessionObjectTransitionView, position) == 0x50 &&
    offsetof(SessionObjectTransitionView, angle) == 0x68 &&
    offsetof(SessionObjectTransitionView, length) == 0x6c &&
    offsetof(SessionObjectTransitionView, protection) == 0x44c &&
    offsetof(SessionObjectTransitionView, nodeScript) == 0x46e &&
    offsetof(SessionObjectTransitionView, nodeCount) == 0x470 &&
    offsetof(SessionObjectTransitionView, lineScript) == 0x47a &&
    offsetof(SessionObjectTransitionView, clippedLineScript) == 0x4a6 &&
    offsetof(SessionObjectTransitionView, nodes) == 0xf9c) ? 1 : -1];
