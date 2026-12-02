#include "ScriptViewerStartup.hpp"
#include "SessionReferencesInitialization.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionOwner43c4Initialization.hpp"
#include "SessionRetainedPoolLifetime.hpp"
#include "ActorPopupCreation.hpp"
#include "SessionHostLifetime.hpp"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <new>

ScriptViewerStartupView *g_ScriptViewer;
SecondaryMasterView *g_SecondaryMaster;

namespace
{
ScriptViewerStartupView viewer,other;
SecondaryProgramView programA,programB;
SecondaryMasterView masterA,masterB;
const char *firstNames[]={"old0","old1","old2"};
const char *lateNames[]={"late0","late1","late2"};
int step,throwAt,expectedCount;
bool nullReturns;

void Step(int which)
{
    assert(which==++step);
    assert(viewer.state==99 && viewer.entries.position.count==-77);
    assert(other.state==66 && other.entries.position.count==-88);
    if (which==throwAt) throw std::bad_alloc();
}
void Example(int count,int current,bool wrap,int excluded,int expected,
             int failure,bool facade,bool nulls)
{
    memset(&viewer,0,sizeof(viewer));memset(&other,0,sizeof(other));
    viewer.state=99;other.state=66;
    viewer.scriptNames=firstNames;viewer.files.position.current=0;
    viewer.entries.position.current=current;viewer.entries.position.count=-77;
    viewer.entries.wrapEnabled=wrap;
    if (excluded>=0) { viewer.entries.excluded[0]=excluded;viewer.entries.excludedCount=1; }
    other.entries.position.count=-88;
    g_ScriptViewer=&viewer;g_SecondaryMaster=&masterA;
    masterA.program=&programA;masterB.program=&programB;
    programA.subroutineCount=123;programB.subroutineCount=count;
    step=0;throwAt=failure;expectedCount=count;nullReturns=nulls;
    bool caught=false;
    try
    {
        int result=facade ? LoadScriptViewerManagers() : InitializeScriptViewerManagers();
        assert(!failure && result==0 && step==7);
        assert(viewer.state==1 && viewer.entries.position.count==count);
        assert(viewer.entries.position.current==expected);
        assert(g_SecondaryMaster==&masterB);
    }
    catch (const std::bad_alloc &)
    {
        caught=true;assert(failure && step==failure);
        assert(viewer.state==99 && viewer.entries.position.count==-77);
        assert(viewer.entries.position.current==current);
    }
    assert(caught==(failure!=0));
    // The source snapshots the viewer before factory callbacks. A replacement
    // global does not redirect its filename/menu/state operations.
    assert(g_ScriptViewer==&other && other.state==66);
    assert(other.entries.position.count==-88 && !other.entries.position.current);
    assert(viewer.files.position.current==(failure && failure<=5 ? 0 : 2));
}
}

SessionReferencesLifetimePrefixView *CreateSessionReferences()
{
    Step(1);g_ScriptViewer=&other;
    return nullReturns ? 0 : reinterpret_cast<SessionReferencesLifetimePrefixView *>(1);
}
SessionActorFilesStorageView *__cdecl CreateSessionActorFiles()
{Step(2);return nullReturns ? 0 : reinterpret_cast<SessionActorFilesStorageView *>(2);}
SessionVmOwner43c4View *__cdecl CreateSessionOwner43c4()
{Step(3);return nullReturns ? 0 : reinterpret_cast<SessionVmOwner43c4View *>(3);}
SessionRetainedPoolStorageView *__cdecl CreateSessionRetainedPool()
{Step(4);return nullReturns ? 0 : reinterpret_cast<SessionRetainedPoolStorageView *>(4);}
ActorPopupDrawingOwner *CreateActorInstructionPopups()
{
    Step(5);viewer.scriptNames=lateNames;viewer.files.position.current=2;
    return nullReturns ? 0 : reinterpret_cast<ActorPopupDrawingOwner *>(5);
}
SecondaryMasterView *__stdcall CreateSecondaryMaster(const char *filename)
{
    Step(6);assert(filename==lateNames[2]);g_SecondaryMaster=&masterA;
    return &masterA;
}
SessionHostStorageView *__cdecl CreateSessionHost()
{
    Step(7);assert(g_SecondaryMaster==&masterA && masterA.program->subroutineCount==123);
    g_SecondaryMaster=&masterB;assert(programB.subroutineCount==expectedCount);
    return nullReturns ? 0 : reinterpret_cast<SessionHostStorageView *>(7);
}

// Factory fixtures publish actual header-constructed physical objects. The
// virtual script loading services below are never called by this protocol.
int SecondaryProgramView::Install(void *) { assert(false);return 0; }
int SecondaryProgramView::ProcessExtension(void *) { assert(false);return 0; }

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Example(5,0,false,-1,0,0,false,false);
    Example(5,4,false,-1,3,0,true,true);
    Example(5,4,false,3,2,0,false,false);
    Example(5,4,true,4,3,0,true,false);
    Example(0,11,false,-1,11,0,false,true);
    Example(-3,-8,true,-1,-8,0,true,false);
    Example(5,0,false,-1,0,3,false,false);
    Example(5,4,true,-1,4,6,true,false);
    Example(5,4,false,-1,3,7,true,false);
    puts("Script viewer startup order/reload/selection/exception examples passed");
    return 0;
}
