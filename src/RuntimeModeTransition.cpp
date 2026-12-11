#include "RuntimeModeTransition.hpp"
#include "RuntimeSceneOwners.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "RuntimeSessionRelease.hpp"
#include "RuntimeSessionStart.hpp"
#include "SessionHostState.hpp"
#include "RuntimeCritical.hpp"

extern TitleSceneView *__cdecl CreateTitleScene();
extern void __cdecl ReleaseEndingScene();
extern void __cdecl TraceRuntimeScene(const char *, ...);
extern const char *g_SessionHostAssetTables[8][16];
// The native mode-16 arm writes this independent global word at 4CE8B0.
extern int g_RuntimeTitleEntrySelection;

namespace
{
struct RuntimeModeFields
{
    unsigned char unknown000[0x554];
    int previous, current, departed, unknown560, newSession;
    unsigned char unknown568[0x9a8-0x568];
    GameplaySceneView *gameplay;
    unsigned char unknown9ac[0x14];
    unsigned int clearColor;
};
typedef char RuntimeModeLayout[(offsetof(RuntimeModeFields,previous)==0x554 &&
    offsetof(RuntimeModeFields,departed)==0x55c && offsetof(RuntimeModeFields,newSession)==0x564 &&
    offsetof(RuntimeModeFields,gameplay)==0x9a8 && offsetof(RuntimeModeFields,clearColor)==0x9c0)?1:-1];
}

int __stdcall AdvanceRuntimeMode(MainRuntimeView *runtime)
{
    RuntimeModeFields &self = *reinterpret_cast<RuntimeModeFields *>(runtime);
    if (self.previous == self.current) return 1;
    if (runtime->flags & 0x8000)
    {
        EnterCriticalSection(&runtime->criticalSections[5]);
        ++runtime->criticalDepth[5];
    }
    int next = self.current;
    int previous = self.previous;
    self.departed = previous;
    TraceRuntimeScene("scene %d -> %d\r\n", previous, next);
    self.clearColor = 0xff000000u;
    switch (self.current)
    {
    case 0:
        self.current = 1;
        self.gameplay = CreateGameplayScene();
        if (self.gameplay) break;
        self.current = 3;
    case 3:
        ReleaseRuntimeSceneOwners();
        LeaveRuntimeCriticalSection(runtime, 5);
        return 4;
    case 4:
        switch (self.previous)
        {
        case 7: ReleaseSecondarySession(); break;
        case 15: ReleaseEndingScene(); break;
        case 1: case 2: break;
        default: goto finish;
        }
        CreateTitleScene();
        break;
    case 7:
        if (self.previous == 4) ReleaseTitleScene();
        self.newSession = 1;
        CreateSecondarySession(0);
        break;
    case 10:
        ReleaseSecondarySession();
        self.newSession = 1;
        self.current = 7;
        g_StageVariant = g_NextStageVariant;
        g_SessionHostAssetTable = g_SessionHostAssetTables[g_StageVariant];
        CreateSecondarySession(0);
        break;
    case 11:
        ReleaseSecondarySession();
        self.newSession = 1;
        self.current = 7;
        g_StageVariant = g_NextStageVariant;
        g_SessionHostAssetTable = g_SessionHostAssetTables[g_StageVariant];
        CreateSecondarySession(1);
        break;
    case 12:
        {
            int sessionMode = reinterpret_cast<RuntimeSessionStartView *>(g_SecondaryDialogueSession)->mode;
            self.newSession = 0;
            if (self.previous == 7) ReleaseSecondarySession();
            self.current = 7;
            CreateSecondarySession(sessionMode);
        }
        break;
    case 13:
        if (self.previous == 4) ReleaseTitleScene();
        self.current = 7;
        self.newSession = 1;
        CreateSecondarySession(1);
        break;
    case 14:
        ReleaseSecondarySession();
        self.newSession = 1;
        self.current = 7;
        CreateSecondarySession(0);
        break;
    case 15:
        if (self.previous == 7) ReleaseSecondarySession();
        CreateEndingScene();
        break;
    case 16:
        if (self.previous == 7) ReleaseSecondarySession();
        else if (self.previous == 15) ReleaseEndingScene();
        else if (self.previous != 2) break;
        self.current = 4;
        g_RuntimeTitleEntrySelection = 3;
        CreateTitleScene();
        break;
    case 17:
        ReleaseRuntimeSceneOwners();
        LeaveRuntimeCriticalSection(runtime, 5);
        return 5;
    }
finish:
    self.previous = self.current;
    if (runtime->flags & 0x8000)
    {
        LeaveCriticalSection(&runtime->criticalSections[5]);
        --runtime->criticalDepth[5];
    }
    return 1;
}
