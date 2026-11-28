#include "SecondaryActorInstructionHooks.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SessionScore.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "AsciiTextQueue.hpp"
#include "AnimationVmBindings.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryMasterView *g_SecondaryMaster;
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
SessionSettingsPrefixView g_SessionSettings={0};
// Deliberately synthetic values: these are inputs, not canonical data owners.
const int g_SecondaryHookScoreValues[15]={100,200,300,400,500,600,700,800,900,1000,1100,1200,1300,1400,1500};
const char g_SecondaryHookScoreFormat[]="%d";

namespace
{
template<class T> T &At(void *p,int offset)
{ return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset); }
SecondaryActorConstructionState *state;
SessionActorFilesStorageView *files;
SceneAnimationVmView *vm;
AnimationBindingListsView *lists;
AsciiTextQueueFields *queue;
SessionActorRecordEmissionFields &Record(int index) { return EmissionFields(&files->records[index]); }
float Bits(unsigned int bits) { float f;memcpy(&f,&bits,4);return f; }
void ResetRecords()
{
    memset(files,0,sizeof(*files));memset(state,0,sizeof(*state));
    state->world.position.x=32;state->world.position.y=48;state->world.position.z=123;
}
void Active(int index,float x,float y)
{
    SessionActorRecordEmissionFields &record=Record(index);
    record.flags=1;record.state=1;record.position.x=x;record.position.y=y;
    record.velocity.z=17;record.speed=23;
}
void Pull()
{
    ResetRecords();
    Active(0,32,0);Active(1,32,48);Active(2,160,48);Active(3,159,48);
    Active(4,32,0);Record(4).flags=0;
    Active(5,32,0);Record(5).state=2;
    Active(6,Bits(0x7fc12345),48);
    Active(1999,32,47);Active(2000,32,47);
    SessionActorRecordEmissionFields sentinel=Record(2000);
    SecondaryActorConstructionState::InstructionHook hook=&SecondaryActorConstructionState::PullNearbyRecords;
    assert((state->*hook)()==0);
    assert(Record(0).velocity.x==0 && fabs(Record(0).velocity.y-80.0f/4800.0f)<1e-8);
    assert(fabs(Record(0).angle-1.5707963705062866f)<1e-7);
    assert(Record(1).velocity.x==0 && Record(1).velocity.y==0);
    assert(Record(2).velocity.x==0 && Record(2).velocity.y==0);
    assert(Record(3).velocity.x<0 && Record(3).velocity.y==0);
    assert(Record(4).velocity.y==0 && Record(5).velocity.y==0 && Record(6).velocity.y==0);
    assert(Record(1999).velocity.y>0 && !memcmp(&Record(2000),&sentinel,sizeof(sentinel)));
    for(int i=0;i<7;++i) assert(Record(i).velocity.z==17 && Record(i).speed==23);
}
void Track()
{
    ResetRecords();state->frame.current=19;
    assert(state->TrackRecordScale()==0);
    state->frame.current=20;assert(state->TrackRecordScale()==1);
    state->frame.current=-1;assert(state->TrackRecordScale()==0);
    At<int>(state,0x244)=7;
    Active(0,32,0);Record(0).value50c=8;
    Active(1,32,0);Record(1).value50c=7;Record(1).state=2;
    Active(2,29,44);Record(2).value50c=7;
    Active(3,32,0);Record(3).value50c=7;
    state->animationIds[0]=55;vm->id=55;vm->flags.value=0x200;
    At<float>(vm,0x40)=71;At<float>(vm,0x44)=72;
    assert(state->TrackRecordScale()==0 && At<float>(vm,0x58)==5 && vm->flags.value==0x208);
    assert(At<float>(vm,0x40)==71 && At<float>(vm,0x44)==72);
    Record(2).position.x=Bits(0x7fc12345);
    assert(state->TrackRecordScale()==0 && _isnan(At<float>(vm,0x58)));
    Record(2).flags=0;Record(3).flags=0;
    Active(2000,32,0);Record(2000).value50c=7;
    state->frame.current=20;assert(state->TrackRecordScale()==1);
}
void Score()
{
    SecondaryActorConstructionView *parent=static_cast<SecondaryActorConstructionView *>(calloc(1,sizeof(*parent)));
    g_SecondaryMaster->slot01c=reinterpret_cast<SecondaryActorDeleteView *>(parent);
    for(int mode=0;mode<2;++mode)
    {
        ResetRecords();memset(g_AsciiScene,0xa5,sizeof(*g_AsciiScene));queue->count=0;
        At<int>(state,0x23c)=mode;At<int>(state,0x240)=2;At<int>(&parent->state,0x248)=14;
        SessionScoreView &score=*reinterpret_cast<SessionScoreView *>(&g_SessionSettings);score.score=10;
        assert(state->PublishHookScore()==0 && queue->count==1);
        const AsciiQueuedText &text=queue->requests[0];
        assert(!strcmp(text.text,mode?"1500":"300"));
        assert(text.position.x==256 && text.position.y==64 && text.position.z==123);
        assert(text.color==0xd0ffffff && text.scaleX==2 && text.scaleY==2 && text.mode==0 && text.alignment==0);
        assert(text.font==5 && text.value128==1);
        assert(score.score==(mode?160:10));
        assert(At<int>(&parent->state,0x248)==(mode?0:14));
        assert(g_AsciiScene->selectedIndex==-1 && g_AsciiScene->scaleX==1 && g_AsciiScene->scaleY==1);
        assert(g_AsciiScene->mode==1 && g_AsciiScene->alignment==1);
        assert(At<int>(g_AsciiScene,0x18f98)==0 && At<int>(g_AsciiScene,0x18f9c)==0);
    }
    // Formatting still occurs at full capacity, followed by option restoration.
    queue->count=320;At<int>(state,0x23c)=0;assert(state->PublishHookScore()==0 && queue->count==320);
    free(parent);
}
}
int main()
{
    state=static_cast<SecondaryActorConstructionState *>(calloc(1,sizeof(*state)));
    files=static_cast<SessionActorFilesStorageView *>(calloc(1,sizeof(*files)));
    lists=static_cast<AnimationBindingListsView *>(calloc(1,sizeof(*lists)));
    vm=static_cast<SceneAnimationVmView *>(calloc(1,sizeof(*vm)));
    g_AsciiScene=static_cast<AsciiSceneView *>(calloc(1,sizeof(*g_AsciiScene)));
    g_SecondaryMaster=static_cast<SecondaryMasterView *>(calloc(1,sizeof(*g_SecondaryMaster)));
    assert(state && files && lists && vm && g_AsciiScene && g_SecondaryMaster);
    g_SecondaryActorFiles=reinterpret_cast<SecondaryHostFilesView *>(files);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(lists);
    AnimationBindingNodeView node={reinterpret_cast<AnimationBindingVmView *>(vm),0};lists->second=&node;
    queue=reinterpret_cast<AsciiTextQueueFields *>(g_AsciiScene);
    Pull();Track();Score();
    free(g_SecondaryMaster);free(g_AsciiScene);free(vm);free(lists);free(files);free(state);
    return 0;
}
