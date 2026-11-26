#pragma once
#include <stddef.h>
struct AnimationFileView;

// Prefixes observed through 41DBC0 and 41CD90; full allocations are unknown.
struct SessionRetentionAnimationsPrefixView
{
    unsigned char unknown000[0x40];
    unsigned int animationIds[8];
};
struct SessionRetainedHostPrefixView
{
    unsigned char unknown000[0x6ce4];
    AnimationFileView *retainedFile;
    unsigned char unknown6ce8[0x48];
    SessionRetentionAnimationsPrefixView *animations;
    void *data;
};
typedef char SessionRetentionLayout[(offsetof(SessionRetainedHostPrefixView,animations)==0x6d30 &&
    offsetof(SessionRetainedHostPrefixView,data)==0x6d34 &&
    offsetof(SessionRetentionAnimationsPrefixView,animationIds)==0x40) ? 1 : -1];
extern void *g_SessionOwner43e4;
extern unsigned int g_StageResourceFlags;
void DestroySessionRetentionAnimations(SessionRetentionAnimationsPrefixView *);
void __cdecl PrepareSessionRetention();
