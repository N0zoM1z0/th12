#include "Chain.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <string.h>

MainRuntimeView g_MainRuntime = {0};
ChainManagerView *g_ChainManager;
namespace
{
ChainManagerView manager, replacement;
ChainElement elements[3];
struct Input
{
    ChainElement *element;
    int id,codes[3],length,calls,auxiliary,mutation;
} inputs[3];
int trace[16],traceSize;
bool update;
int Run() { return update ? manager.ExecuteUpdateChain() : ExecuteDrawChain(); }
int __fastcall Callback(void *opaque)
{
    Input *input=static_cast<Input *>(opaque);
    assert(g_MainRuntime.criticalDepth[0]==0);
    trace[traceSize++]=input->id;
    int index=input->calls++;
    if(input->mutation==1)input->element->flags&=~2u;
    if(input->mutation==2)input->element->link.next=0;
    if(input->mutation==3)g_MainRuntime.flags^=0x8000;
    if(input->mutation==4)g_ChainManager=&replacement;
    return index<input->length ? input->codes[index] : 1;
}
int __fastcall Auxiliary(void *opaque)
{
    Input *input=static_cast<Input *>(opaque);
    ++input->auxiliary;
    if(input->mutation==5)
    {
        assert(g_MainRuntime.criticalDepth[0]==1);
        g_MainRuntime.flags=0;
    }
    return 5; // Auxiliary return is ignored.
}
void Reset(bool isUpdate,bool locking)
{
    assert(!g_MainRuntime.criticalDepth[0]);
    memset(&manager,0,sizeof(manager));memset(&replacement,0,sizeof(replacement));
    memset(elements,0,sizeof(elements));memset(inputs,0,sizeof(inputs));
    update=isUpdate;traceSize=0;g_ChainManager=&manager;
    g_MainRuntime.flags=locking?0x8000:0;
    ChainNode *previous=update?&manager.updateHead.link:&manager.drawHead.link;
    for(int i=0;i<3;++i)
    {
        elements[i].flags=2;elements[i].callback=Callback;elements[i].auxiliaryCallback=Auxiliary;
        elements[i].context=&inputs[i];elements[i].link.element=&elements[i];
        elements[i].link.previous=previous;previous->next=&elements[i].link;previous=&elements[i].link;
        inputs[i].element=&elements[i];inputs[i].id=i+1;inputs[i].codes[0]=1;inputs[i].length=1;
    }
}
void Matrix(bool isUpdate,bool locking)
{
    for(int code=-1;code<=9;++code)
    {
        Reset(isUpdate,locking);inputs[0].codes[0]=code;
        int result=Run();
        int expected=code==3?1:code==4?0:code==5?-1:isUpdate&&code==8?0:3;
        assert(result==expected && !g_MainRuntime.criticalDepth[0]);
        if(code==0)
        {
            ChainNode *head=update?&manager.updateHead.link:&manager.drawHead.link;
            assert(head->next==&elements[1].link && !elements[0].callback);
            assert(!elements[0].link.next && !elements[0].link.previous);
        }
        if(code==2 || (isUpdate && code==6))
        {
            assert(traceSize==4 && trace[0]==1 && trace[1]==1 && trace[2]==2 && trace[3]==3);
        }
        else if(code==3 || code==4 || code==5 || (isUpdate && code==8))assert(traceSize==1);
        else assert(traceSize==3);
        assert(inputs[0].auxiliary==(isUpdate && code==7?1:0));
    }
    Reset(isUpdate,locking);elements[1].callback=0;elements[2].flags=0;
    assert(Run()==2 && traceSize==1 && !inputs[2].calls);
    Reset(isUpdate,locking);inputs[0].codes[0]=2;inputs[0].mutation=1;
    assert(Run()==3 && inputs[0].calls==1);
    Reset(isUpdate,locking);inputs[0].mutation=2;
    assert(Run()==3 && traceSize==3 && !elements[0].link.next); // Saved next cursor.
    Reset(isUpdate,locking);inputs[0].mutation=3;
    assert(Run()==3 && !g_MainRuntime.criticalDepth[0]); // Live flag checks balance main callbacks.
    Reset(isUpdate,locking);manager.updatesPaused=1;
    assert(Run()==3);
    for(int i=0;i<3;++i)assert(inputs[i].calls==(isUpdate?0:1) && inputs[i].auxiliary==(isUpdate?1:0));
}
void RestartAndManagers()
{
    Reset(true,true);inputs[1].codes[0]=6;
    assert(Run()==3 && traceSize==5);
    const int restarted[]={1,2,1,2,3};
    for(int i=0;i<5;++i)assert(trace[i]==restarted[i]);
    Reset(true,false);g_ChainManager=&replacement;
    assert(Run()==3); // Update uses its actual receiver, not the global.
    Reset(false,true);inputs[0].codes[0]=0;inputs[0].mutation=4;
    assert(Run()==3 && g_ChainManager==&replacement);
    assert(manager.drawHead.link.next==&elements[1].link && !replacement.drawHead.link.next);
    assert(!elements[0].callback); // Draw removal retains its captured manager.
    Reset(true,true);manager.updatesPaused=1;inputs[0].mutation=5;
    elements[0].link.next=0;
    assert(Run()==1 && !traceSize && inputs[0].auxiliary==1);
    // Auxiliary runs under the held lock. Clearing the live flag suppresses
    // the native exit release; do not hide this behavior with an RAII guard.
    assert(!g_MainRuntime.flags && g_MainRuntime.criticalDepth[0]==1);
    LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);g_MainRuntime.criticalDepth[0]=0;
}
}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);
    Matrix(true,false);Matrix(true,true);Matrix(false,false);Matrix(false,true);
    RestartAndManagers();
    DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);return 0;
}
