#include "SceneTransition.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <new>
#include <string.h>

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
namespace
{
ChainManagerView manager;
int callbackCalls;
int __fastcall Continue(void *){return 1;}
int __fastcall Finish(void *context)
{
    assert(!g_MainRuntime.criticalDepth[0]);assert(context);++callbackCalls;return 7;
}
void Reset(bool locking)
{
    memset(&manager,0,sizeof(manager));manager.updateHead.link.element=&manager.updateHead;
    manager.drawHead.link.element=&manager.drawHead;g_ChainManager=&manager;
    g_MainRuntime.flags=locking?0x8000:0;callbackCalls=0;
    assert(!g_MainRuntime.criticalDepth[0]);
}
SceneTransitionView *Create()
{
    void *storage=operator new(sizeof(SceneTransitionView));memset(storage,0,sizeof(SceneTransitionView));
    return new(storage) SceneTransitionView;
}
void Element(ChainElement *element,SceneTransitionView *owner)
{
    memset(element,0,sizeof(*element));element->SetCallback(Continue);
    element->link.element=element;element->context=owner;
}
void Direct(bool locking,int selection)
{
    Reset(locking);SceneTransitionView *transition=Create();ChainElement update,draw;
    Element(&update,transition);Element(&draw,transition);
    if(selection&1){transition->updateChain=&update;AddToUpdateChain(&update,14);}
    if(selection&2){transition->drawChain=&draw;AddToDrawChain(&draw,11);}
    transition->~SceneTransitionView();
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next && !g_MainRuntime.criticalDepth[0]);
    if(selection&1)assert(!update.callback && !update.link.next && !update.link.previous);
    if(selection&2)assert(!draw.callback && !draw.link.next && !draw.link.previous);
    // The target removes chains without clearing the dying object's cells.
    ChainElement *stored;memcpy(&stored,reinterpret_cast<unsigned char *>(transition)+8,sizeof(stored));
    assert(stored==((selection&1)?&update:0));
    operator delete(transition);
}
void Auxiliary(bool locking)
{
    Reset(locking);SceneTransitionView *transition=Create();
    transition->updateChain=new ChainElement;transition->drawChain=new ChainElement;
    Element(transition->updateChain,transition);Element(transition->drawChain,transition);
    transition->updateChain->flags=transition->drawChain->flags=3;
    transition->updateChain->callback=Finish;
    transition->updateChain->auxiliaryCallback=ReleaseSceneTransitionCallback;
    AddToUpdateChain(transition->updateChain,14);AddToDrawChain(transition->drawChain,11);
    assert(manager.ExecuteUpdateChain()==1 && callbackCalls==1);
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next && !g_MainRuntime.criticalDepth[0]);
    ChainCallback release=ReleaseSceneTransitionCallback;assert(release(0)==0);
}
}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);
    for(int locking=0;locking<2;++locking)
    {
        for(int selection=0;selection<4;++selection)Direct(locking!=0,selection);
        Auxiliary(locking!=0);
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);return 0;
}
