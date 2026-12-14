#include "RuntimeLoadingPresentationStart.hpp"
#include "RuntimeSessionWorkerLaunch.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

AnimationVmId g_RuntimeLoadingAnimations[3]={AnimationVmId(0),AnimationVmId(0),AnimationVmId(0)};
RenderBatchView *g_RenderBatch;

namespace
{
RuntimeLoadingPresentationView loading;
AnimationBindingListsView *lists;
AnimationBindingVmView vms[3];
AnimationBindingNodeView nodes[3];
int files[3], calls, missing;
const CameraVector offset={3.5f,-7.25f,13.0f};
MainRuntimeView *Runtime(){return reinterpret_cast<MainRuntimeView *>(&loading);}
void *&File(){return *reinterpret_cast<void **>(loading.unknown000+0x58c);}
RuntimeWorkerView &Worker()
{
    return reinterpret_cast<RuntimeSessionWorkerFieldsView *>(&loading)->worker;
}
void Reset()
{
    memset(&loading,0,sizeof(loading));
    memset(vms,0,sizeof(vms));memset(nodes,0,sizeof(nodes));
    memset(lists,0,sizeof(*lists));
    for(int i=0;i<3;++i)
    {
        g_RuntimeLoadingAnimations[i].value=0x100+i;
        vms[i].id=41+i;
        vms[i].offset.x=vms[i].offset.y=vms[i].offset.z=-99.0f;
        nodes[i].vm=&vms[i];
    }
    File()=&files[0];calls=0;missing=-1;
}
typedef void (__stdcall *StartOwner)(MainRuntimeView *, const CameraVector *);
void CheckStart(StartOwner start, int omitted)
{
    Reset();missing=omitted;
    start(Runtime(),&offset);
    assert(calls==3 && loading.state==1);
    for(int i=0;i<3;++i)
    {
        assert(g_RuntimeLoadingAnimations[i].value==41u+i);
        if(i==omitted)assert(vms[i].offset.x==-99.0f && vms[i].offset.y==-99.0f && vms[i].offset.z==-99.0f);
        else assert(!memcmp(&vms[i].offset,&offset,sizeof(offset)));
    }
    start(Runtime(),0);
    assert(calls==3 && loading.state==1);
}
}

// Observe the factory boundary; actual lookup and Stop are linked in this
// executable, and the selected native comparison also links the factory body.
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file,int script,int layer,
    const CameraVector *position,unsigned int flags)
{
    assert(calls==script && script<3 && file==&files[script]);
    assert(layer==23 && !position && !flags && loading.state==0);
    for(int i=0;i<script;++i)assert(g_RuntimeLoadingAnimations[i].value==41u+i);
    for(int i=script;i<3;++i)assert(g_RuntimeLoadingAnimations[i].value==0x100u+i);
    if(script!=missing)
    {
        AnimationBindingNodeView **head=script==1?&lists->second:&lists->first;
        nodes[script].next=*head;
        *head=&nodes[script];
    }
    ++calls;
    if(calls<3)File()=&files[calls];
    return AnimationVmId(41+script);
}

int main()
{
    lists=static_cast<AnimationBindingListsView *>(calloc(1,sizeof(*lists)));
    assert(lists);g_RenderBatch=reinterpret_cast<RenderBatchView *>(lists);
    const StartOwner starts[] = {StartRuntimeLoadingPresentation, StartRuntimeLoadingPresentationB};
    for (unsigned int j=0;j<sizeof(starts)/sizeof(starts[0]);++j)
    {
        for(int i=-1;i<3;++i)CheckStart(starts[j],i);
        Reset();loading.state=-1;
        starts[j](Runtime(),0);
        assert(!calls && loading.state==-1 && g_RuntimeLoadingAnimations[0].value==0x100);
    }

    Reset();
    HANDLE old=CreateEventA(0,TRUE,TRUE,0);
    assert(old);Worker().thread=old;Worker().active=1;Worker().entry=reinterpret_cast<void *>(0x12345678);
    StopRuntimeSessionWorker(Runtime());
    assert(!Worker().thread && !Worker().entry && !Worker().active && Worker().stopRequested==1);
    DWORD info;
    assert(!GetHandleInformation(old,&info) && GetLastError()==ERROR_INVALID_HANDLE);
    StopRuntimeSessionWorker(Runtime());
    assert(!Worker().thread && Worker().stopRequested==1);
    free(lists);return 0;
}
