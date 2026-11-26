#pragma once
#include "SessionHostLifetime.hpp"

// This projection names two words in the host's existing opaque6CB4 range;
// it does not change the established complete6D50 allocation or other views.
struct SessionHostEventFieldsView
{
    unsigned char unknown000[0x6cb4];
    unsigned int effectId, effectActive;
};
typedef char SessionHostEventLayout[(
    offsetof(SessionHostEventFieldsView,effectId)==0x6cb4 &&
    offsetof(SessionHostEventFieldsView,effectActive)==0x6cb8) ? 1 : -1];

// Native callers supply codes0..6. Private ESI/EAX/stack placement is left
// to actual caller/callee compilation, not imposed through a fake ABI.
void __stdcall DispatchSessionHostEvent(SessionHostStorageView *,int code,int value);
