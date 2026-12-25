#include "SecondaryItemFactory.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SceneAnimationFactory.hpp"
#include "StageTween.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"

namespace
{
inline void ClampItemX(CameraVector &position)
{
    if (position.x<=-192.0f) position.x=-192.0f;
    else if (position.x>=192.0f) position.x=192.0f;
}
inline void BindItemVm(SceneAnimationVmView &vm,SceneAnimationFileView *file,int script)
{
    vm.Reset();
    vm.unknown498[5]=0x10;
    vm.unknown498[4]=0x10;
    file->BindScript(&vm,script);
}
__forceinline AnimationVmId SpawnItemMarker(SceneAnimationFileView *file,const CameraVector *position)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    vm->flags2 |= 1;
    vm->layer = 23;
    if (!position)
    {
        CameraVector zero = {0.0f, 0.0f, 0.0f};
        vm->offset = zero;
    }
    else
    {
        vm->offset.x = static_cast<float>(position->x + 32.0 + 192.0);
        vm->offset.y = static_cast<float>(position->y + 16.0);
        vm->offset.z = position->z;
    }
    file->BindScript(vm, 100);
    AnimationVmId id = PublishSceneVmPrimaryBack(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
}

SecondaryItemView *__stdcall CreateSecondaryItem(int type,
    const CameraVector *position,float angle,float speed)
{
    SecondaryItemPoolView *pool=reinterpret_cast<SecondaryItemPoolView *>(g_SessionRetainedPool);
    SecondaryItemView *item;
    int index;
    if (static_cast<unsigned int>(type)-10u<=5u)
    {
        ++pool->specialCursor;
        QueuePositionedSound(55,position->x);
        item=&pool->records[600];
        for(index=0;index<16;++index,++item)
        {
            if(item->state) continue;
            item->state=6;
            item->position=*position;
            ClampItemX(item->position);
            switch(pool->specialCursor&1)
            {
            case 0: angle=0.78539818525314331055f; break;
            case 1: angle=2.35619449615478515625f; break;
            }
            item->velocity.Set(angle,1.5f);
            item->velocityZ=0;
            item->firstTime.SetFrame(-1);
            item->secondTime.SetFrame(-1);
            item->unknown984=0;
            item->animationId=0;
            item->unknown9b8=0;
            item->unknown9c4=0;
            item->type=type;
            SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file);
            BindItemVm(item->primaryVm,file,type+0xa5);
            item->primaryVm.color=0xffffffffu;
            return item;
        }
        return item;
    }
    if(static_cast<unsigned int>(type)-16u<=2u)
    {
        item=&pool->records[600];
        for(index=0;index<16;++index,++item)
        {
            if(item->state) continue;
            item->state=8;
            item->position=*position;
            ClampItemX(item->position);
            if(item->position.y<=0.0f) item->position.y=0.0f;
            item->velocity.Set(angle,0.0f);
            item->velocityZ=0;
            item->firstTime.SetFrame(-1);
            item->unknown984=0;
            item->type=type;
            item->unknown9b8=0;
            const AnimationVmId id=reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file)->CreateVmId(type+0xa5,NULL,23,0);
            item->animationId=id.value;
            item->primaryVm.color=0xffffffffu;
            return item;
        }
        return item;
    }
    if(type==9)
    {
        index=pool->ringIndex;
        ++pool->ringIssues;
        item=&pool->records[616+index];
        if(!item->state)
        {
            if(pool->ringIssues>=1024) item->variant=index%32+16;
            else if(pool->ringIssues>=512) item->variant=index%16+8;
            else if(pool->ringIssues>=256) item->variant=index%8+4;
            else item->variant=index%4;
            item->state=5;
            item->type=9;
            item->unknown9b8=9;
            item->position=*position;
            item->velocity.Set(angle,speed);
            item->velocityZ=0;
            SetStageTimer(&item->firstTime,0);
            item->unknown984=0;
            item->animationId=0;
        }
        pool->ringIndex=(pool->ringIndex+1)%2048;
        return item;
    }
    item=&pool->records[0];
    for(index=0;index<600;++index,++item)
    {
        if(item->state) continue;
        item->state=1;
        item->position=*position;
        ClampItemX(item->position);
        item->velocity.Set(angle,speed);
        item->velocityZ=0;
        item->firstTime.SetFrame(-1);
        item->unknown984=0;
        item->unknown9bc=0;
        item->animationId=0;
        if(type==4 || type==5 || type==6 || type==7)
        {
            SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file);
            SpawnItemMarker(file,&item->position);
            QueueMenuSound(0,50);
        }
        item->unknown9b8=0;
        item->type=type;
        SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file);
        BindItemVm(item->primaryVm,file,type+0xa5);
        file=reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file);
        BindItemVm(item->secondaryVm,file,type+0xb9);
        item->primaryVm.color=0xffffffffu;
        return item;
    }
    return item;
}
