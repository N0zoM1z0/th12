#include "SessionReferencesInitialization.hpp"
#include "SecondaryShotConfiguration.hpp"
#include "SessionReferencesDrawing.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "ChainRegistration.hpp"
#include "ErrorLog.hpp"
#include <new>

namespace
{
struct ReferenceChainElement : ChainElement
{
    ReferenceChainElement()
    {
        flags &= ~1u;
        callback=0; unknown0c=0; auxiliaryCallback=0;
        priority=0; link.element=this; link.next=0; link.previous=0;
    }
};
inline ChainElement *MakeReferenceChain(ChainCallback callback,void *context)
{
    ChainElement *element=new ReferenceChainElement;
    element->SetCallback(callback);
    element->context=context;
    element->flags=(element->flags & ~2u) | 1u;
    return element;
}
__forceinline SessionReferenceConfigurationValues &Values(SessionReferencesLifetimePrefixView *self)
{
    return *static_cast<SessionReferenceConfigurationValues *>(self->data);
}
__forceinline void AssignTime(StageTimerView &time,int frame)
{
    if (!(time.flags & 1))
    {
        time.fraction=0.0f; time.current=0; time.previous=-999999;
        time.scale=&g_AnimationTimeScale; time.flags |= 1;
    }
    time.current=frame;
    time.previous=static_cast<int>(static_cast<unsigned int>(frame)-1u);
    time.fraction=static_cast<float>(frame);
}
__forceinline CameraVector Add(const CameraVector &left,const CameraVector &right)
{
    CameraVector result={left.x+right.x,left.y+right.y,left.z+right.z};
    return result;
}
__forceinline CameraVector Subtract(const CameraVector &left,const CameraVector &right)
{
    CameraVector result={left.x-right.x,left.y-right.y,left.z-right.z};
    return result;
}
}

int SessionReferencesLifetimePrefixView::Initialize()
{
    SessionReferenceSettingsView &settings=
        *reinterpret_cast<SessionReferenceSettingsView *>(&g_SessionSettings);
    this->file=reinterpret_cast<AnimationFileView *>(
        AcquireAnimationDocument(7,g_SessionReferenceAnimationFiles[settings.primarySelection]));
    if (!this->file) goto load_failed;
    if (g_SessionRetainedReferencesData)
    {
        this->data=g_SessionRetainedReferencesData;
        g_SessionRetainedReferencesData=0;
    }
    else if (LoadSecondaryShotConfiguration(
        reinterpret_cast<SecondaryShotConfigurationOwner *>(this),
        g_SessionReferenceConfigurationFiles[
            settings.secondarySelection+2*settings.primarySelection]))
    {
        goto load_failed;
    }
    {
        ChainElement *element=MakeReferenceChain(SessionReferencesUpdateCallback,this);
        AddToUpdateChain(element,16);
        this->updateChain=element;
        element=MakeReferenceChain(SessionReferencesDrawCallback,this);
        AddToDrawChain(element,24);
        this->drawChain=element;

        SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(this->file);
        SceneAnimationVmView *vm=&this->primaryVm;
        vm->Reset();
        vm->unknown498[5]=16;
        vm->unknown498[4]=16;
        file->BindScript(vm,0);

        SessionReferencesInitializationFields &fields=
            *reinterpret_cast<SessionReferencesInitializationFields *>(this);
        SessionReferenceConfigurationValues &data=Values(this);
        this->position.x=0.0f; this->position.y=400.0f;
        this->quantizedX=0; this->quantizedY=51200;
        fields.axisSpeed0=static_cast<int>(data.axisSpeed0*128.0);
        fields.axisSpeed1=static_cast<int>(data.axisSpeed1*128.0);
        fields.diagonalSpeed0=static_cast<int>(data.diagonalSpeed0*128.0);
        fields.diagonalSpeed1=static_cast<int>(data.diagonalSpeed1*128.0);
        data.powerUnit=100;
        settings.powerLimit=static_cast<int>(static_cast<unsigned int>(Values(this).powerUnit)*
            static_cast<unsigned int>(Values(this).powerLevels));
        settings.step=Values(this).powerUnit;
        AssignTime(this->timeC420,-1);
        Values(this).value04=g_SessionReferenceValue04[settings.primarySelection];
        Values(this).value0c=g_SessionReferenceValue0c[settings.primarySelection];
        Values(this).value08=g_SessionReferenceValue08[settings.primarySelection];

        fields.halfExtent0.x=fields.halfExtent0.y=static_cast<float>(Values(this).value04*0.5);
        fields.halfExtent0.z=5.0f;
        fields.halfExtent1.x=fields.halfExtent1.y=
            static_cast<float>(g_SessionReferenceValue0c[settings.primarySelection]*0.5);
        fields.halfExtent1.z=5.0f;
        fields.halfExtent2.x=fields.halfExtent2.y=
            static_cast<float>(g_SessionReferenceExtent2[settings.primarySelection]*0.5);
        fields.halfExtent2.z=5.0f;
        fields.lower=Subtract(this->position,fields.halfExtent0);
        fields.upper=Add(fields.halfExtent0,this->position);
        fields.lower1=Subtract(this->position,fields.halfExtent1);
        fields.upper1=Add(fields.halfExtent1,this->position);
        fields.lower2=Subtract(this->position,fields.halfExtent2);
        fields.upper2=Add(fields.halfExtent2,this->position);
        fields.retainedLower2=Subtract(this->position,fields.halfExtent2);
        fields.retainedUpper2=Add(fields.halfExtent2,this->position);

        this->contactTime.SetFrame(-1);
        AssignTime(this->graceTime,120);
        this->unknownc41c=0;
        *reinterpret_cast<float *>(this->emitters[0].unknown000+4)=1.0f;
        this->unknownc3fc=30;
        return 0;
    }
load_failed:
    AppendLog(&g_RuntimeLog.buffer,g_SessionReferenceLoadError);
    return -1;
}

SessionReferencesLifetimePrefixView *CreateSessionReferences()
{
    SessionReferencesLifetimePrefixView *self=new SessionReferencesLifetimePrefixView;
    if (self->Initialize())
    {
        delete self;
        return 0;
    }
    return self;
}
