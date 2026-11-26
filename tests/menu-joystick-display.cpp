#include "MenuAnimation.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include <new>
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
JoystickBindingsView g_JoystickBindings;
float g_AnimationTimeScale=1.0f;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];

namespace
{
union TestVm
{
    MenuAnimationVmView menu;
    AnimationEventVmView event;
    AnimationSpriteBindingVmView binding;
    unsigned char storage[0x4b4];
};
struct Graph
{
    TestVm vms[35];
    SceneVmNodeView registry[35];
    AnimationBindingListsView *lists;
};
Graph graphs[2];MenuJoystickView *menu;
AnimationDocumentView file,otherFile;
AnimationChunkHeaderView header;
AnimationSpriteView sprites[96];
unsigned char buttons[128];
struct Execution {unsigned int id;int script,event;};
Execution executions[256];int executionCount,callbackCount;
int hook;
TestVm &Vm(int family,int script){return graphs[family].vms[script-0x2d+1];}
void __fastcall Callback(AnimationEventVmView *vm,int event)
{
    assert(event>=0 && event<0x100);++callbackCount;
    vm->event=-7; // The owner must overwrite this after notifying the callback.
    if(hook==1 && reinterpret_cast<MenuAnimationVmView *>(vm)->scriptId==0x2d)
        menu->selection.position.current=-1,hook=0;
}
void Reset()
{
    memset(menu,0,sizeof(*menu));memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    memset(&g_InputState,0,sizeof(g_InputState));memset(buttons,0,sizeof(buttons));
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int i=0;i<12;++i)g_SoundManagerQueue.effects.ids[i]=-1;
    for(int f=0;f<2;++f)
    {
        Graph &graph=graphs[f];memset(graph.vms,0,sizeof(graph.vms));memset(graph.registry,0,sizeof(graph.registry));
        graph.lists->first=reinterpret_cast<AnimationBindingNodeView *>(graph.registry);graph.lists->second=0;
        for(int i=0;i<35;++i)
        {
            TestVm &vm=graph.vms[i];vm.menu.id=i?100+f*1000+(0x2c+i):f+1;
            vm.menu.scriptId=static_cast<short>(i?0x2c+i:0x17);vm.menu.file=&file;
            vm.menu.drawNode.vm=reinterpret_cast<AnimationBindingVmView *>(&vm);
            vm.menu.drawNode.next=i<34?&graph.vms[i+1].menu.drawNode:0;
            vm.event.callback=Callback;vm.event.event=0x2222;
            graph.registry[i].vm=reinterpret_cast<SceneAnimationVmView *>(&vm);
            graph.registry[i].previous=i?&graph.registry[i-1]:0;
            graph.registry[i].next=i<34?&graph.registry[i+1]:0;
        }
    }
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(graphs[0].lists);
    menu->file=&file;menu->rootVmId=1;menu->page=4;menu->state=2;
    menu->selection.position.count=7;menu->selection.wrapEnabled=1;
    menu->time.flags=1;menu->time.scale=&g_AnimationTimeScale;
    const short bindings[]={0,9,10,31,-1};
    for(int i=0;i<5;++i)menu->joystickBindings[i]=bindings[i];
    executionCount=callbackCount=hook=0;
}
int Row(int script)
{
    if(script<0x34)return script-0x2d;
    if(script<0x3b)return script-0x34;
    return script<0x45?(script-0x3b)/2:(script-0x45)/2;
}
int SpriteFor(int script)
{
    int start=script<0x45?0x3b:0x45;int value=menu->joystickBindings[(script-start)/2];
    return 0x2c+((script-start)%2?value%10:value/10);
}
void CheckDigits()
{
    for(int script=0x3b;script<=0x4e;++script)
    {
        TestVm &vm=Vm(0,script);int index=SpriteFor(script);
        assert(vm.binding.spriteId==index && vm.binding.sprite==&sprites[index] && vm.binding.file==&file);
    }
}
void Matrix(const D3DMATRIX &m,float x,float y)
{
    const float *values=&m._11;
    for(int i=0;i<16;++i)assert(values[i]==(i==0?x:i==5?y:i==10||i==15?1.0f:0.0f));
}
}
int __stdcall ExecuteAnimationVm(AnimationVmView *raw)
{
    SceneAnimationVmView *scene=reinterpret_cast<SceneAnimationVmView *>(raw);
    if(!scene->id && scene->scriptId==2)
    {
        assert(scene->file==&file && scene->layer==0x17 && scene->flags2==0);
        scene->drawNode.next=reinterpret_cast<SceneVmNodeView *>(&graphs[0].vms[1].menu.drawNode);
        scene->callback=Callback;
    }
    TestVm *vm=reinterpret_cast<TestVm *>(raw);assert(executionCount<256 && vm->event.event!=-7);
    executions[executionCount].id=vm->menu.id;executions[executionCount].script=vm->menu.scriptId;
    executions[executionCount++].event=vm->event.event;
    if(hook==2){g_RenderBatch=reinterpret_cast<RenderBatchView *>(graphs[1].lists);hook=0;}
    else if(hook==3){menu->rootVmId=2;hook=0;}
    else if(hook==4 && vm->event.event==0x1f){menu->selection.position.current=4;hook=0;}
    return 0;
}
unsigned char *PollJoystickButtons(){return buttons;}
int main()
{
    menu=static_cast<MenuJoystickView *>(calloc(1,sizeof(*menu)));assert(menu);
    for(int f=0;f<2;++f){graphs[f].lists=static_cast<AnimationBindingListsView *>(calloc(1,sizeof(SceneVmRegistryView)));assert(graphs[f].lists);}
    memset(&file,0,sizeof(file));file.data=&header;file.sprites=sprites;
    unsigned char scriptData=0;unsigned char *scripts[3]={0,0,&scriptData};file.scripts=scripts;
    for(int f=0;f<2;++f)
    {
        SceneVmPoolView *pool=reinterpret_cast<SceneVmPoolView *>(graphs[f].lists);
        for(int i=0;i<4096;++i)new(&pool->vms[i]) SceneAnimationVmView;
    }
    for(int i=0;i<96;++i)
    {
        AnimationSpriteView &s=sprites[i];memset(&s,0,sizeof(s));s.width=64;s.height=32;
        s.textureWidth=256;s.textureHeight=128;s.scaleX=1.5f;s.scaleY=0.5f;
        s.u0=0.25f;s.u1=0.75f;s.v0=0.125f;s.v1=0.875f;
    }
    // Binding changes only the observed fields, with both complete matrices and
    // saved transform. The supplied file is not installed as the VM's owner.
    TestVm standalone,before;memset(&standalone,0xa5,sizeof(standalone));standalone.binding.file=&otherFile;
    before=standalone;file.data=0;
    assert(BindAnimationSprite(&file,3,reinterpret_cast<AnimationVmView *>(&standalone))==-1 && memcmp(&standalone,&before,sizeof(before))==0);
    file.data=&header;file.busy=1;
    assert(BindAnimationSprite(&file,3,reinterpret_cast<AnimationVmView *>(&standalone))==-1 && memcmp(&standalone,&before,sizeof(before))==0);
    file.busy=0;assert(BindAnimationSprite(&file,3,reinterpret_cast<AnimationVmView *>(&standalone))==0);
    assert(standalone.binding.sprite==&sprites[3] && standalone.binding.spriteId==3 && standalone.binding.file==&otherFile);
    assert(standalone.binding.width==64 && standalone.binding.height==32);
    for(int i=0;i<4;++i)
    {
        assert(standalone.binding.corners[i].u==(i&1?0.75f:0.25f));
        assert(standalone.binding.corners[i].v==(i&2?0.875f:0.125f));
    }
    Matrix(standalone.binding.transform,0.25f,0.125f);Matrix(standalone.binding.textureTransform,0.375f,0.125f);
    assert(memcmp(&standalone.binding.transform,&standalone.binding.savedTransform,sizeof(D3DMATRIX))==0);
    assert(standalone.storage[0x57]==0xa5 && standalone.storage[0x60]==0xa5 && standalone.storage[0x3e6]==0xa5);
    Reset();ApplyMenuJoystickBindings(menu);CheckDigits();
    menu->joystickBindings[0]=-12;menu->joystickBindings[1]=127;ApplyMenuJoystickBindings(menu);CheckDigits();
    // Missing digits are skipped even when a VM with that script remains in the
    // global registry. The parent/required highlight children are valid fixtures.
    Reset();Vm(0,0x3b).menu.drawNode.next=&Vm(0,0x3d).menu.drawNode;
    Vm(0,0x3c).binding.spriteId=-123;ApplyMenuJoystickBindings(menu);assert(Vm(0,0x3c).binding.spriteId==-123);
    // The second lookup uses the matched child's ID, not its original pointer.
    Reset();TestVm duplicate=Vm(0,0x3b);duplicate.binding.spriteId=-123;
    AnimationBindingNodeView duplicateNode={reinterpret_cast<AnimationBindingVmView *>(&duplicate),reinterpret_cast<AnimationBindingNodeView *>(graphs[0].registry)};
    graphs[0].lists->first=&duplicateNode;Vm(0,0x3b).binding.spriteId=-124;
    ApplyMenuJoystickBindings(menu);assert(duplicate.binding.spriteId==SpriteFor(0x3b) && Vm(0,0x3b).binding.spriteId==-124);
    Reset();assert(FindMenuAnimationChild(menu,g_RenderBatch,-1)==&Vm(0,0x2d).menu);
    graphs[0].vms[0].menu.scriptId=-1;assert(FindMenuAnimationChild(menu,g_RenderBatch,-1)==&graphs[0].vms[0].menu);
    for(int selected=0;selected<7;++selected)
    {
        Reset();menu->selection.position.current=selected;HighlightMenuJoystickSelection(menu);
        assert(executionCount==(selected<5?28:32) && callbackCount==executionCount);
        for(int script=0x2d;script<=0x4e;++script)
        {
            int row=Row(script);assert(Vm(0,script).event.event==(row==selected?0x2222:row<selected?0x1e:0x1f));
        }
    }
    Reset();menu->selection.position.current=3;Vm(0,0x2d).event.callback=0;HighlightMenuJoystickSelection(menu);
    const int order[]={0x2d,0x34,0x3b,0x3c,0x45,0x46,0x2e,0x35,0x3d,0x3e,0x47,0x48,0x2f,0x36,0x3f,0x40,0x49,0x4a,0x31,0x38,0x32,0x39,0x33,0x3a,0x43,0x44,0x4d,0x4e};
    assert(callbackCount==27 && executionCount==28);
    for(int i=0;i<28;++i)assert(executions[i].script==order[i] && executions[i].event==(i<18?0x1e:0x1f));
    Reset();menu->selection.position.current=3;hook=1;HighlightMenuJoystickSelection(menu);
    assert(menu->selection.position.current==-1 && executionCount==36);
    assert(Vm(0,0x2d).event.event==0x1e && Vm(0,0x2e).event.event==0x2222 && Vm(0,0x3b).event.event==0x1f);
    Reset();menu->selection.position.current=2;hook=4;HighlightMenuJoystickSelection(menu);
    assert(menu->selection.position.current==4 && executionCount==20);
    assert(Vm(0,0x41).event.event==0x2222); // Digit phase reloads current after text execution.
    Reset();menu->selection.position.current=3;graphs[1].vms[0].menu.id=1;hook=2;
    HighlightMenuJoystickSelection(menu);assert(executions[0].id<1000);
    for(int i=1;i<executionCount;++i)assert(executions[i].id>=1000);
    Reset();menu->selection.position.current=3;graphs[0].lists->second=reinterpret_cast<AnimationBindingNodeView *>(graphs[1].registry);hook=3;
    HighlightMenuJoystickSelection(menu);assert(menu->rootVmId==2 && executions[0].id<1000);
    for(int i=1;i<executionCount;++i)assert(executions[i].id>=1000);
    // Full controller path uses real digit/highlight/assignment/navigation,
    // sprite binding, lookup, events and scene creation. Script execution and raw
    // button acquisition remain service fixtures.
    Reset();g_JoystickBindings.fire=0;g_JoystickBindings.bomb=1;g_JoystickBindings.slow=2;g_JoystickBindings.pause=4;g_JoystickBindings.skip=3;
    SceneVmRegistryView *registry=reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    registry->first=&graphs[0].registry[1];registry->first->previous=0;
    registry->firstTail=&graphs[0].registry[34];registry->nextId=0;
    menu->state=0;assert(UpdateMenuJoystickPage(menu)==1 && menu->state==1);CheckDigits();
    SceneAnimationVmView *created=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,AnimationVmId(menu->rootVmId)));
    assert(created==&reinterpret_cast<SceneVmPoolView *>(g_RenderBatch)->vms[0]);
    assert(created->scriptId==2 && registry->executedScripts==1 && file.unknown130==1);
    menu->time.current=7;UpdateMenuJoystickPage(menu);assert(menu->state==2 && Vm(0,0x2d).event.event==0x11 && Vm(0,0x2e).event.event==0x1f);
    executionCount=callbackCount=0;g_InputState.pressed=0x20;UpdateMenuJoystickPage(menu);
    assert(menu->selection.position.current==1 && g_SoundManagerQueue.effects.ids[0]==10 && g_SoundManagerQueue.effects.counts[0]==1 && Vm(0,0x2e).event.event==8 && Vm(0,0x2d).event.event==0x1e);
    g_InputState.pressed=0;buttons[8]=0x80;UpdateMenuJoystickPage(menu);CheckDigits();
    assert(menu->joystickBindings[1]==8 && g_SoundManagerQueue.effects.ids[1]==7 && g_SoundManagerQueue.effects.counts[1]==1);buttons[8]=0;
    menu->selection.position.current=6;g_InputState.pressed=1;UpdateMenuJoystickPage(menu);
    assert(menu->state==4 && g_JoystickBindings.bomb==8 && g_SoundManagerQueue.effects.ids[2]==9 && g_SoundManagerQueue.effects.counts[2]==1);
    assert(memcmp(reinterpret_cast<unsigned char *>(&g_MainRuntime)+0x1cc,&g_JoystickBindings,18)==0);
    assert(created->event==6);
    for(int i=1;i<35;++i)assert(graphs[0].vms[i].event.event==6);
    for(int f=0;f<2;++f)free(graphs[f].lists);free(menu);return 0;
}
