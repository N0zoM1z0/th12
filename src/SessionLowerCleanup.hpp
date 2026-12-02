#pragma once
#include "RuntimeSessionLifetime.hpp"
#include "SceneAnimationVm.hpp"
#include "SecondaryInstructionUi.hpp"
#include "VmBindings.hpp"
#include <string.h>

struct SessionOwnedNodeView;
struct SessionOwnedNodeVtableView
{
    void *unknown000[4];
    void (__thiscall *release)(SessionOwnedNodeView *);
};
struct SessionOwnedNodeView
{
    SessionOwnedNodeVtableView *vtable;
    SessionOwnedNodeView *previous,*next;
};
struct SessionListOwner44f4PrefixView
{
    unsigned char unknown000[8];
    ChainElement *updateChain,*drawChain;
    unsigned char unknown010[8];
    SessionOwnedNodeView *first;
};
// Full 80Ch popup allocation recovered at 43DD50. Keep the established type
// name for existing lifetime mappings; original nominal class remains unknown.
struct SessionVmOwner4524PrefixView
{
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain,*drawChain;
    AnimationDocumentView *file;
    int nextPopup;
    SceneAnimationVmView vm;
    ActorInstructionPopup popups[13];
    SessionVmOwner4524PrefixView()
    {
        memset(this, 0, sizeof(*this));
        stateFlags |= 2u;
        g_SessionOwner4524 = this;
    }
    ~SessionVmOwner4524PrefixView();
};
struct SessionThreeChainOwner4534PrefixView
{
    unsigned char unknown000[8];
    ChainElement *updateChain,*drawChain;
    unsigned char unknown010[0x14];
    ChainElement *auxiliaryChain;
    unsigned char unknown028[0x14];
    unsigned int animationId;
};
struct SessionFileOwner43d4PrefixView
{
    unsigned char unknown000[8];
    ChainElement *updateChain,*drawChain;
    AnimationFileView *file;
};
struct SessionVmOwner43c4View
{
    unsigned int stateFlags,unknown004;
    ChainElement *updateChain,*drawChain;
    unsigned int unknown010;
    SceneVmTimer firstTime,secondTime;
    int selectionGate;
    unsigned int animationIds[3];
    SceneAnimationVmView vm;
    void *data;
    VmBindingBlockView *bindings;
    unsigned char unknown508[0x18];
    ChainElement *auxiliaryChain;
    SessionVmOwner43c4View()
    {
        memset(this,0,sizeof(*this));
        stateFlags |= 2u;
        g_SessionOwner43c4=this;
    }
    ~SessionVmOwner43c4View();
};
struct SessionSettingValueFieldsView
{
    unsigned char unknown000[8];
    int current;
    unsigned char unknown00c[0x84];
    int limit,step;
};
typedef char SessionLowerCleanupLayout[(
    offsetof(SessionOwnedNodeVtableView,release)==0x10 &&
    offsetof(SessionOwnedNodeView,next)==8 &&
    offsetof(SessionListOwner44f4PrefixView,first)==0x18 &&
    offsetof(SessionVmOwner4524PrefixView,vm)==0x18 &&
    offsetof(SessionVmOwner4524PrefixView,file)==0x10 &&
    offsetof(SessionVmOwner4524PrefixView,nextPopup)==0x14 &&
    offsetof(SessionVmOwner4524PrefixView,popups)==0x4cc &&
    sizeof(SessionVmOwner4524PrefixView)==0x80c &&
    offsetof(SessionThreeChainOwner4534PrefixView,auxiliaryChain)==0x24 &&
    offsetof(SessionThreeChainOwner4534PrefixView,animationId)==0x3c &&
    offsetof(SessionFileOwner43d4PrefixView,file)==0x10 &&
    offsetof(SessionVmOwner43c4View,selectionGate)==0x3c &&
    offsetof(SessionVmOwner43c4View,vm)==0x4c &&
    offsetof(SessionVmOwner43c4View,data)==0x500 &&
    offsetof(SessionVmOwner43c4View,bindings)==0x504 &&
    offsetof(SessionVmOwner43c4View,auxiliaryChain)==0x520 &&
    sizeof(SessionVmOwner43c4View)==0x524 &&
    offsetof(SessionSettingValueFieldsView,limit)==0x90 &&
    offsetof(SessionSettingValueFieldsView,step)==0x94) ? 1 : -1];

int __stdcall AdjustSessionSettingValue(SessionSettingsPrefixView *,int amount);
