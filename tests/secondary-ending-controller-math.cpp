#include "SecondaryEndingControllerMath.hpp"
#include "SecondaryEndingControllerAngle.hpp"
#include "SecondaryEndingItemPickup.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "AnimationVmEvents.hpp"
#include "SoundEffectEnqueue.hpp"
#include <math.h>
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

// Same physical settings storage through its existing prefix symbol.
extern "C" { SecondaryEndingControllerSettings EndingControllerSettings; }
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_EndingControllerSettings")

void *g_SessionOwner4534;
SecondaryMasterView *g_SecondaryMaster;
unsigned int g_StageVariant;

namespace
{
int pickupSoundCalls, pickupEventCalls, spawnedType;
SecondaryEndingControllerView *pickupController;

float FromBits(unsigned int bits)
{
    float value; memcpy(&value, &bits, 4); return value;
}
void Factors()
{
    using SecondaryEndingControllerMath::Factor;
    const float input[] = {-0.5f,-0.25f,0,0.25f,0.49f,0.5f,0.75f,1,2};
    const float mode2[] = {-2,0,2,4,5.92f,6,6,8,8};
    const float mixed[] = {1,1.5f,2,2.5f,2.98f,3,3,4,4};
    for (int index=0; index<9; ++index)
    {
        assert(Factor(2,input[index])==mode2[index]);
        assert(Factor(-1,input[index])==mixed[index]);
    }
    assert(Factor(2,FromBits(0x3f7fffff))==6);
    assert(Factor(-1,FromBits(0x3f7fffff))==3);
    assert(Factor(2,FromBits(0x3f800001))==8);
    assert(Factor(-1,FromBits(0x3f800001))==4);
    float nan=FromBits(0x7fc00001);
    float result=Factor(2,nan);assert(result!=result);
    result=Factor(-1,nan);assert(result!=result);
    float infinity=FromBits(0x7f800000);
    assert(Factor(2,infinity)==8 && Factor(-1,infinity)==4);
    assert(Factor(2,-infinity)==-infinity && Factor(-1,-infinity)==-infinity);
}
void Notification(int score,int first,int second,float factor,bool includeFirst,int expectedAmount)
{
    SecondaryActorConstructionView *actor=static_cast<SecondaryActorConstructionView *>(calloc(1,sizeof(*actor)));
    SecondaryItemView *item=static_cast<SecondaryItemView *>(calloc(1,sizeof(*item)));
    assert(actor && item);
    actor->state.world.position.x=3.5f;actor->state.world.position.y=-2;actor->state.world.position.z=7;
    SecondaryEndingControllerView view;memset(&view,0xa5,sizeof(view));
    view.actor=actor;view.firstCount=first;view.secondCount=second;
    SecondaryEndingControllerMath::Item(item).factor=factor;
    memset(&EndingControllerSettings,0,sizeof(EndingControllerSettings));
    EndingControllerSettings.score=score;
    SecondaryEndingControllerView expected=view;
    expected.notificationPosition.x=227.5f;expected.notificationPosition.y=14;expected.notificationPosition.z=7;
    expected.notificationFactor=factor;expected.notificationDuration=120;expected.notificationAmount=expectedAmount;
    SecondaryEndingControllerMath::Notify(&view,item,includeFirst);
    assert(!memcmp(&view,&expected,sizeof(view)));
    assert(EndingControllerSettings.score==score);
    free(actor);free(item);
}

void PickupProviders()
{
    SecondaryActorConstructionView *actor = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(*actor)));
    SecondaryActorConstructionView *other = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(*other)));
    SecondaryMasterView *master = static_cast<SecondaryMasterView *>(calloc(1, sizeof(*master)));
    assert(actor && other && master);
    SecondaryEndingControllerView controller = {0};
    g_SessionOwner4534 = pickupController = &controller;
    g_SecondaryMaster = master;
    controller.actor = actor;
    controller.animationId = 71;
    actor->state.world.position.x = actor->state.world.position.y = 4.0f;
    other->unknown27b4 = 5;
    SecondaryMasterActorNodeView node = {reinterpret_cast<SecondaryActorDeleteView *>(other), 0};
    master->first = &node;
    CameraVector origin = {0.0f, 0.0f, 0.0f};
    assert(SecondaryEndingItemAngle(&origin) == 0.0f);
    controller.secondaryActorId = 6;
    assert(SecondaryEndingItemAngle(&origin) == 0.0f);
    controller.secondaryActorId = 5;
    assert(fabs(SecondaryEndingItemAngle(&origin) - 0.78539816f) < 0.000001);
    assert(SecondaryEndingItemAngle(&actor->state.world.position) == 1.57079637f);
    // Away-angle uses the opposite displacement and the passed controller,
    // while the list only validates its ID.
    assert(fabs(SecondaryEndingControllerAwayAngle(&controller, &origin) + 2.35619449f) < 0.000001);
    assert(SecondaryEndingControllerAwayAngle(&controller, &actor->state.world.position) == 1.57079637f);
    CameraVector east = {8.0f, 4.0f, 0.0f};
    CameraVector north = {4.0f, 8.0f, 0.0f};
    assert(SecondaryEndingControllerAwayAngle(&controller, &east) == 0.0f);
    assert(SecondaryEndingControllerAwayAngle(&controller, &north) == 1.57079637f);
    controller.secondaryActorId = 6;
    assert(SecondaryEndingControllerAwayAngle(&controller, &origin) == 0.0f);
    controller.secondaryActorId = 0;
    assert(SecondaryEndingControllerAwayAngle(&controller, &origin) == 0.0f);
    controller.secondaryActorId = 5;
    master->first = 0;
    assert(SecondaryEndingControllerAwayAngle(&controller, &origin) == 0.0f);
    master->first = &node;


    controller.mode = -1;
    g_StageVariant = 2;
    CollectSecondaryEndingItem(2);
    assert(controller.firstCount == 1 && controller.secondCount == 0);
    assert(fabs(controller.factor - 0.028f) < 0.000001);
    assert(!pickupSoundCalls && !pickupEventCalls && !spawnedType);

    controller.mode = 1;
    controller.factor = 0.99f;
    CollectSecondaryEndingItem(1);
    assert(controller.firstCount == 2 && controller.factor == 1.0f);
    assert(pickupSoundCalls == 1 && pickupEventCalls == 1 && spawnedType == 4);
    CollectSecondaryEndingItem(2);
    assert(controller.secondCount == 1 && pickupSoundCalls == 1 && pickupEventCalls == 1);

    controller.mode = 2;
    controller.factor = 0.95f;
    spawnedType = 0;
    CollectSecondaryEndingItem(12);
    assert(controller.factor == 1.0f && pickupSoundCalls == 2 && pickupEventCalls == 2 && !spawnedType);

    controller.mode = -1;
    controller.factor = 1.25f;
    EndingControllerSettings.selection = 2;
    CollectSecondaryEndingItem(13);
    assert(controller.factor == 1.0f && pickupSoundCalls == 3 && pickupEventCalls == 3 && spawnedType == 14);

    controller.factor = FromBits(0x7fc00001);
    CollectSecondaryEndingItem(1);
    assert(controller.secondCount == 2 && pickupSoundCalls == 3 && pickupEventCalls == 3);
    assert(controller.factor != controller.factor);
    g_SessionOwner4534 = pickupController = NULL;
    g_SecondaryMaster = NULL;
    free(master);
    free(other);
    free(actor);
}
}

void __stdcall QueuePositionedSound(int sound, float x)
{
    assert(sound == 48 && x == 4.0f && pickupController->factor == 1.0f);
    ++pickupSoundCalls;
}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event)
{
    assert(id.value == 71 && event == 2 && pickupSoundCalls == pickupEventCalls + 1);
    ++pickupEventCalls;
}
SecondaryItemView *__stdcall CreateSecondaryItem(int type, const CameraVector *position, float angle, float speed)
{
    assert(pickupSoundCalls == pickupEventCalls);
    assert(position == &pickupController->actor->state.world.position && angle == -1.57079637f && speed == 2.2f);
    spawnedType = type;
    return NULL;
}

int main()
{
    assert(reinterpret_cast<void *>(&g_SessionSettings)==&EndingControllerSettings);
    Factors();
    Notification(123456,2,3,1.5f,true,7380);
    Notification(123456,2,3,1.5f,false,5535);
    Notification(-123456,2,3,1.5f,true,-7380);
    Notification(-123456,2,3,1.5f,false,-5535);
    Notification(1099,1,1,0.125f,true,11);
    Notification(-1099,1,1,0.125f,true,-11);
    Notification(1000,INT_MAX,3,1.5f,true,15);
    Notification(1000,0,INT_MAX,1.5f,false,-15);
    Notification(1000,100000000,100000000,1.5f,true,-1794967296);
    PickupProviders();
    return 0;
}
