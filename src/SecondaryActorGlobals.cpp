#include "SecondaryActorGlobals.hpp"
#include "SecondaryActorGeometry.hpp"
#include "SecondaryReferenceState.hpp"
#include "AnimationRandom.hpp"
#include "SceneAnimationVm.hpp"
#include "StageSceneObjects.hpp"

namespace
{
__forceinline const CameraVector &ReferencePosition()
{ return reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position; }
__forceinline int CombinedSetting()
{
    return static_cast<int>(static_cast<unsigned int>(SecondaryGlobalSettings().value054)+
        static_cast<unsigned int>(SecondaryGlobalSettings().value050)*2);
}
}

int SecondaryActorConstructionView::ReadGlobalInt(int reference)
{
    switch(reference)
    {
    case -10000: return static_cast<int>(RandomNext32(&g_TextRandomState));
    case -9999: return static_cast<int>(AnimationRandomUnit(&g_TextRandomState));
    case -9987: return static_cast<int>(AnimationRandomSignedUnit(&g_TextRandomState));
    case -9997: case -9977: return static_cast<int>(state.world.position.x);
    case -9996: case -9976: return static_cast<int>(state.world.position.y);
    case -9995: case -9975: return static_cast<int>(state.local.position.x);
    case -9994: case -9974: return static_cast<int>(state.local.position.y);
    case -9993: case -9973: return static_cast<int>(state.offset.position.x);
    case -9992: case -9972: return static_cast<int>(state.offset.position.y);
    case -9991: case -9965: return static_cast<int>(ReferencePosition().x);
    case -9990: case -9964: return static_cast<int>(ReferencePosition().y);
    case -9988: return state.frame.current;
    case -9986: return (state.flags>>23)&1;
    case -9985: return SecondaryVariables(this).integers[0];
    case -9984: return SecondaryVariables(this).integers[1];
    case -9983: return SecondaryVariables(this).integers[2];
    case -9982: return SecondaryVariables(this).integers[3];
    case -9981: return static_cast<int>(SecondaryVariables(this).reals[0]);
    case -9980: return static_cast<int>(SecondaryVariables(this).reals[1]);
    case -9979: return static_cast<int>(SecondaryVariables(this).reals[2]);
    case -9978: return static_cast<int>(SecondaryVariables(this).reals[3]);
    case -9943: return SecondaryVariables(SecondarySelectedActor()).integers[0];
    case -9942: return SecondaryVariables(SecondarySelectedActor()).integers[1];
    case -9941: return SecondaryVariables(SecondarySelectedActor()).integers[2];
    case -9940: return SecondaryVariables(SecondarySelectedActor()).integers[3];
    case -9939: return static_cast<int>(SecondaryVariables(SecondarySelectedActor()).reals[0]);
    case -9938: return static_cast<int>(SecondaryVariables(SecondarySelectedActor()).reals[1]);
    case -9937: return static_cast<int>(SecondaryVariables(SecondarySelectedActor()).reals[2]);
    case -9936: return static_cast<int>(SecondaryVariables(SecondarySelectedActor()).reals[3]);
    case -9971: return static_cast<int>(state.local.speed);
    case -9970: return static_cast<int>(state.offset.speed);
    case -9958: return static_cast<int>(SecondaryActorVelocityAngle(reinterpret_cast<SecondaryMotionView *>(&state.world)));
    case -9969: return static_cast<int>(state.local.angle);
    case -9968: return static_cast<int>(state.offset.angle);
    case -9967: return static_cast<int>(state.local.radius);
    case -9966: return static_cast<int>(state.offset.radius);
    case -9963: return static_cast<int>(SecondarySelectedActor()->state.world.position.x);
    case -9962: return static_cast<int>(SecondarySelectedActor()->state.world.position.y);
    case -9961: return reinterpret_cast<SceneAnimationVmView *>(ClearMissingAnimationId(&state.animationIds[0]))->scriptId;
    case -9960: return SecondaryGlobalSettings().value08c;
    case -9959: return SecondaryGlobalSettings().difficulty;
    case -9954: return state.counter.value;
    case -9953: return SecondaryGlobalSettings().difficulty==0;
    case -9952: return SecondaryGlobalSettings().difficulty==1;
    case -9951: return SecondaryGlobalSettings().difficulty==2;
    case -9950: return SecondaryGlobalSettings().difficulty==3;
    case -9949: return SecondaryMasterVariables().values[0];
    case -9948: return SecondaryMasterVariables().values[1];
    case -9947: return SecondaryMasterVariables().values[2];
    case -9946: return g_SecondaryMaster->count;
    case -9945: return CombinedSetting();
    case -9944: return static_cast<int>(SecondaryActorDistanceXY(&state.world.position,&ReferencePosition()));
    case -9935: return static_cast<int>(SecondaryVariables(this).reals[4]);
    case -9934: return static_cast<int>(SecondaryVariables(this).reals[5]);
    case -9933: return static_cast<int>(SecondaryVariables(this).reals[6]);
    case -9932: return static_cast<int>(SecondaryVariables(this).reals[7]);
    case -9931: return static_cast<int>(g_SecondaryMaster->unknown078);
    case -9930: return SecondaryGlobalSettings().value008;
    case -9957: return 1;
    default: return 0;
    }
}

float SecondaryActorConstructionView::ReadGlobalFloat(int reference)
{
    switch(reference)
    {
    case -10000: return static_cast<float>(RandomNext32(&g_TextRandomState));
    case -9999: return AnimationRandomUnit(&g_TextRandomState);
    case -9987: return AnimationRandomSignedUnit(&g_TextRandomState);
    case -9998: return static_cast<float>(AnimationRandomSignedUnit(&g_TextRandomState)*3.1415927410125732);
    case -9997: case -9977: return state.world.position.x;
    case -9996: case -9976: return state.world.position.y;
    case -9995: case -9975: return state.local.position.x;
    case -9994: case -9974: return state.local.position.y;
    case -9993: case -9973: return state.offset.position.x;
    case -9992: case -9972: return state.offset.position.y;
    case -9991: return ReferencePosition().x;
    case -9990: return ReferencePosition().y;
    case -9989: return SecondaryActorReferenceAngle(&state.world.position);
    case -9988: return state.frame.fraction;
    case -9986: return static_cast<float>((state.flags>>23)&1);
    case -9985: return static_cast<float>(SecondaryVariables(this).integers[0]);
    case -9984: return static_cast<float>(SecondaryVariables(this).integers[1]);
    case -9983: return static_cast<float>(SecondaryVariables(this).integers[2]);
    case -9982: return static_cast<float>(SecondaryVariables(this).integers[3]);
    case -9981: return SecondaryVariables(this).reals[0];
    case -9980: return SecondaryVariables(this).reals[1];
    case -9979: return SecondaryVariables(this).reals[2];
    case -9978: return SecondaryVariables(this).reals[3];
    case -9935: return SecondaryVariables(this).reals[4];
    case -9934: return SecondaryVariables(this).reals[5];
    case -9933: return SecondaryVariables(this).reals[6];
    case -9932: return SecondaryVariables(this).reals[7];
    case -9943: return static_cast<float>(SecondaryVariables(SecondarySelectedActor()).integers[0]);
    case -9942: return static_cast<float>(SecondaryVariables(SecondarySelectedActor()).integers[1]);
    case -9941: return static_cast<float>(SecondaryVariables(SecondarySelectedActor()).integers[2]);
    case -9940: return static_cast<float>(SecondaryVariables(SecondarySelectedActor()).integers[3]);
    case -9939: return SecondaryVariables(SecondarySelectedActor()).reals[0];
    case -9938: return SecondaryVariables(SecondarySelectedActor()).reals[1];
    case -9937: return SecondaryVariables(SecondarySelectedActor()).reals[2];
    case -9936: return SecondaryVariables(SecondarySelectedActor()).reals[3];
    case -9971: return state.local.speed;
    case -9970: return state.offset.speed;
    case -9958: return SecondaryActorVelocityAngle(reinterpret_cast<SecondaryMotionView *>(&state.world));
    case -9969: return state.local.angle;
    case -9968: return state.offset.angle;
    case -9967: return state.local.radius;
    case -9966: return state.offset.radius;
    case -9965: return ReferencePosition().x;
    case -9964: return ReferencePosition().y;
    case -9963: return SecondarySelectedActor() ? SecondarySelectedActor()->state.world.position.x : 0.0f;
    case -9962: return SecondarySelectedActor() ? SecondarySelectedActor()->state.world.position.y : 128.0f;
    case -9960: return static_cast<float>(SecondaryGlobalSettings().value08c);
    case -9959: return static_cast<float>(SecondaryGlobalSettings().difficulty);
    case -9957: return 1.0f;
    case -9956: return SecondaryActorReferenceAngle(&state.local.position);
    case -9955: return SecondaryActorReferenceAngle(&state.offset.position);
    case -9954: return static_cast<float>(state.counter.value);
    case -9953: return static_cast<float>(SecondaryGlobalSettings().difficulty)==0.0f;
    case -9952: return static_cast<float>(SecondaryGlobalSettings().difficulty)==1.0f;
    case -9951: return static_cast<float>(SecondaryGlobalSettings().difficulty)==2.0f;
    case -9950: return static_cast<float>(SecondaryGlobalSettings().difficulty)==3.0f;
    case -9949: return static_cast<float>(SecondaryMasterVariables().values[0]);
    case -9948: return static_cast<float>(SecondaryMasterVariables().values[1]);
    case -9947: return static_cast<float>(SecondaryMasterVariables().values[2]);
    case -9946: return static_cast<float>(g_SecondaryMaster->count);
    case -9945: return static_cast<float>(CombinedSetting());
    case -9944: return SecondaryActorDistanceXY(&state.world.position,&ReferencePosition());
    case -9931: return static_cast<float>(static_cast<int>(g_SecondaryMaster->unknown078));
    case -9930: return static_cast<float>(SecondaryGlobalSettings().value008);
    default: return 0.0f;
    }
}
