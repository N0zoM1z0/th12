#include "SessionValueQueue.hpp"
#include "ReplaySettingsSnapshot.hpp"
#include "AnimationVmEvents.hpp"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <new>
#include <limits.h>

JoystickBindingsView g_JoystickBindings;
void *g_SessionOwner43e4;
namespace
{
struct Slot {AnimationEventVmView vm;unsigned char tail[0x4b4-0x498];};
struct Host {unsigned char head[0x54b8];Slot slots[4];int cursor;};
typedef char HostLayout[(offsetof(Host,cursor)==0x6788 && sizeof(Slot)==0x4b4)?1:-1];
Host hosts[2],expected[2];SessionValueQueueView queue,wantedQueue;
struct Operation {char kind;int index,event;} operations[12];
int count,cases,failEvent,failExecute,mutateCursor,executions;
bool changeHost,changeQueue,disableNext,callbacks;
int Index(AnimationEventVmView *vm)
{for(int i=0;i<4;++i)if(vm==&hosts[0].slots[i].vm)return i;assert(false);return -1;}
void Add(char kind,int index,int event)
{assert(count<12);operations[count].kind=kind;operations[count].index=index;operations[count++].event=event;}
void __fastcall Callback(AnimationEventVmView *vm,int event)
{
    int index=Index(vm);Add('C',index,event);
    if(event==9)
    {
        if(changeHost){g_SessionOwner43e4=&hosts[1];hosts[0].cursor=mutateCursor;}
        if(disableNext){int next=index+1;if(next>=4)next=1;hosts[0].slots[next].vm.callback=0;}
    }
    if(event==failEvent)throw event;
}
void Setup(int cursor=0)
{
    memset(hosts,0xa5,sizeof(hosts));memset(&queue,0xa5,sizeof(queue));
    for(int i=0;i<4;++i)hosts[0].slots[i].vm.callback=Callback;
    hosts[0].cursor=cursor;g_SessionOwner43e4=&hosts[0];
    count=executions=failEvent=failExecute=0;mutateCursor=7;
    changeHost=changeQueue=disableNext=false;callbacks=true;
}
void Snapshot(){memcpy(expected,hosts,sizeof(hosts));wantedQueue=queue;}
void Check(){assert(!memcmp(expected,hosts,sizeof(hosts)) && !memcmp(&queue,&wantedQueue,sizeof(queue)));}
void ExpectRing(int cursor,bool change=false,bool skip=false,int cbFailure=0,int execFailure=0)
{
    int slot=cursor+1;int event=9;
    for(int i=0;i<3;++i)
    {
        if(event==cbFailure)break;
        expected[0].slots[slot].vm.event=static_cast<short>(event);
        if(skip && i==0){int next=slot+1;if(next>=4)next=1;expected[0].slots[next].vm.callback=0;}
        if(i+1==execFailure)break;
        ++slot;if(slot>=4)slot=1;event=i==0?7:8;
    }
    if(change)expected[0].cursor=mutateCursor;
    if(!cbFailure && !execFailure)expected[0].cursor=(change?mutateCursor+1:cursor+1)%3;
}
void Order(int cursor,bool skip=false,int cbFailure=0,int execFailure=0)
{
    int op=0,slot=cursor+1,event=9;
    for(int i=0;i<3;++i)
    {
        if(callbacks && !(skip && i==1))
        {assert(operations[op].kind=='C' && operations[op].index==slot && operations[op++].event==event);}
        if(event==cbFailure)break;
        assert(operations[op].kind=='E' && operations[op].index==slot && operations[op++].event==event);
        if(i+1==execFailure)break;
        ++slot;if(slot>=4)slot=1;event=i==0?7:8;
    }
    assert(count==op);
}
void Rotation(int cursor,bool noCallbacks=false,bool change=false,bool skip=false,int cbFailure=0,int execFailure=0,int finalCursor=7)
{
    Setup(cursor);callbacks=!noCallbacks;
    if(noCallbacks)for(int i=0;i<4;++i)hosts[0].slots[i].vm.callback=0;
    changeHost=change;disableNext=skip;failEvent=cbFailure;failExecute=execFailure;mutateCursor=finalCursor;
    Snapshot();ExpectRing(cursor,change,skip,cbFailure,execFailure);
    ++cases;bool caught=false;try{RotateSessionValueAnimations();}catch(int code){assert(code==(cbFailure?cbFailure:100+execFailure));caught=true;}
    assert(caught==(cbFailure!=0 || execFailure!=0));Check();Order(cursor,skip,cbFailure,execFailure);
    assert(g_SessionOwner43e4==&hosts[change?1:0]);
}
void Push(int a,int b,int c,int value,int result,bool animate=false,bool mutate=false,int cbFailure=0,int execFailure=0)
{
    Setup(1);queue.values[0]=a;queue.values[1]=b;queue.values[2]=c;changeQueue=mutate;failEvent=cbFailure;failExecute=execFailure;
    Snapshot();
    if(value>0)
    {
        wantedQueue.reset=0;
        if(!c)
        {
            if(!a){wantedQueue.values[0]=value;wantedQueue.count=wantedQueue.phase=1;}
            else if(!b){wantedQueue.values[1]=value;wantedQueue.count=wantedQueue.phase=2;}
            else
            {
                wantedQueue.values[2]=value;wantedQueue.count=wantedQueue.phase=3;
                if(animate)
                {
                    ExpectRing(1,false,false,cbFailure,execFailure);
                    if(mutate){wantedQueue.values[1]=99;wantedQueue.lastMatch=123;}
                    if(!cbFailure && !execFailure)
                    {wantedQueue.values[0]=mutate?99:b;wantedQueue.values[1]=value;wantedQueue.values[2]=0;wantedQueue.count=2;wantedQueue.phase=4;}
                }
                else wantedQueue.lastMatch=result;
            }
        }
    }
    ++cases;bool caught=false;int returned=INT_MIN;
    try{returned=queue.Push(value);}catch(int code){assert(code==(cbFailure?cbFailure:100+execFailure));caught=true;}
    assert(caught==(cbFailure!=0 || execFailure!=0));if(!caught)assert(returned==result);
    Check();if(animate)Order(1,false,cbFailure,execFailure);else assert(!count);
}
void SnapshotCase(unsigned char pattern)
{
    union Storage {double align;unsigned char bytes[64];} storage;
    unsigned char wanted[64];memset(&storage,0xa5,sizeof(storage));memset(wanted,0xa5,sizeof(wanted));
    for(int i=0;i<sizeof(g_JoystickBindings);++i)reinterpret_cast<unsigned char *>(&g_JoystickBindings)[i]=static_cast<unsigned char>(pattern+i);
    memset(wanted,0,0x3c);
    *reinterpret_cast<unsigned short *>(wanted)=1;*reinterpret_cast<unsigned short *>(wanted+2)=18;
    memcpy(wanted+4,&g_JoystickBindings,18);
    *reinterpret_cast<short *>(wanted+0x16)=600;*reinterpret_cast<short *>(wanted+0x18)=600;
    wanted[0x1b]=wanted[0x1c]=1;wanted[0x1f]=wanted[0x23]=2;wanted[0x20]=100;wanted[0x21]=80;
    *reinterpret_cast<int *>(wanted+0x28)=INT_MIN;*reinterpret_cast<int *>(wanted+0x2c)=INT_MIN;
    *reinterpret_cast<unsigned int *>(wanted+0x38)=0x100;
    ++cases;new(storage.bytes) ReplaySettingsSnapshotView;
    assert(!memcmp(&storage,wanted,sizeof(wanted)));
}
}
// Explicit interpreter observation boundary. The native producer links the
// actual interpreter; these bounded queue tests observe only its invocation.
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{
    AnimationEventVmView *eventVm=reinterpret_cast<AnimationEventVmView *>(vm);int index=Index(eventVm);
    ++executions;Add('E',index,eventVm->event);
    if(changeQueue && executions==3){queue.values[1]=99;queue.lastMatch=123;}
    if(executions==failExecute)throw 100+executions;
    return -7;
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    SnapshotCase(0);SnapshotCase(0x80);SnapshotCase(0xf0);
    for(int i=0;i<3;++i){Rotation(i);Rotation(i,true);}
    Rotation(0,false,true);Rotation(2,false,true,false,0,0,-2);Rotation(1,false,false,true);
    Rotation(0,false,false,false,9);Rotation(1,false,false,false,7);Rotation(2,false,false,false,0,2);
    Push(4,5,0,0,0);Push(4,5,0,-1,0);Push(4,5,0,INT_MIN,0);Push(4,5,6,7,0);
    Push(0,0,0,4,0);Push(0,9,0,4,0);Push(4,0,0,5,0);
    Push(4,4,0,4,4);Push(INT_MAX,INT_MAX,0,INT_MAX,INT_MAX);Push(4,5,0,6,-1);
    Push(4,5,0,4,0,true);Push(4,5,0,5,0,true);Push(4,4,0,5,0,true);
    Push(4,5,0,4,0,true,true);Push(4,5,0,4,0,true,false,9);Push(4,5,0,4,0,true,false,0,2);
    printf("Replay startup dependency protocols passed (%d cases)\n",cases);return 0;
}
