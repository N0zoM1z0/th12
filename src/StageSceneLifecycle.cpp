#include "StageSceneLifecycle.hpp"
#include "ChainRegistration.hpp"
#include "ErrorLog.hpp"
#include "MainRuntime.hpp"
#include "VmBindings.hpp"
#include <stdlib.h>

namespace
{
struct StageChainElement : ChainElement
{
    StageChainElement()
    {
        flags &= ~1u;
        callback = 0; unknown0c = 0; auxiliaryCallback = 0;
        priority = 0; link.element = this; link.next = 0; link.previous = 0;
    }
};
__forceinline ChainElement *MakeStageChain(ChainCallback callback, StageSceneStorageView *stage)
{
    ChainElement *element = new StageChainElement;
    element->SetCallback(callback);
    element->context = stage;
    element->flags = (element->flags & ~2u) | 1u;
    return element;
}
__forceinline CameraVector StageVector(float x, float y, float z)
{
    CameraVector result = {x,y,z}; return result;
}
__forceinline void RemoveStageChain(ChainElement *element)
{
    ChainManagerView *manager = g_ChainManager;
    if (!element) return;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    UnregisterChainElement(manager, element);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
}
int __stdcall InitializeStageSceneStorage(StageSceneStorageView *self, const char *filename)
{
    self->variant = g_StageVariant;
    g_StagePrimary = reinterpret_cast<StageResourceView *>(self);
    if (LoadStageSceneStorage(self, filename))
    {
        AppendErrorLog(&g_RuntimeLog, g_StageResourceLoadError);
        return -1;
    }
    self->camera = *reinterpret_cast<const StageSceneCameraView *>(g_MainRuntime.unknown00c + 0x428);
    self->camera.position = StageVector(0.0f,0.0f,-600.0f);
    self->camera.targetOffset = StageVector(0.0f,300.0f,600.0f);
    self->camera.up = StageVector(0.0f,1.0f,0.0f);
    self->camera.eyeOffset = StageVector(0.0f,0.0f,0.0f);
    self->distanceSquared = 9610000.0f;
    ChainElement *element = MakeStageChain(StageSceneUpdateCallback,self);
    AddToUpdateChain(element,12);self->updateChain=element;
    element = MakeStageChain(StageSceneDrawCallback,self);
    AddToDrawChain(element,2);self->drawChain=element;
    element = MakeStageChain(StageSceneOverlayCallback,self);
    AddToDrawChain(element,5);self->overlayChain=element;
    self->reset35d8=0;
    self->time.SetFrame(-1);
    self->scriptFlags |= 1;
    self->reset094=0;self->reset0e0=0;
    return 0;
}
StageSceneStorageView::~StageSceneStorageView()
{
    RemoveStageChain(updateChain);
    RemoveStageChain(drawChain);
    RemoveStageChain(overlayChain);
    if (data) { free(data); data=0; }
    if (source) { free(source); source=0; }
    source=0;
    if (objectVms) { free(objectVms); objectVms=0; }
    VmBindingBlockView *block=bindings;
    if (block) { delete block; bindings=0; }
    if (!(g_StageResourceFlags & 1))
    {
        int index=(variant & 1)+3;
        if (index >= 0 && static_cast<unsigned int>(index) < 32)
        {
            AnimationDocumentView **slot=&reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[index];
            AnimationDocumentView *document = *slot;
            if (document)
            {
                DestroyAnimationDocument(document);
                AnimationDocumentView *released = *slot;
                ::operator delete(released);
                *slot=0;
            }
        }
    }
    if (g_StagePrimary==reinterpret_cast<StageResourceView *>(this)) g_StagePrimary=0;
    if (g_StageSecondary==reinterpret_cast<StageResourceView *>(this)) g_StageSecondary=0;
}
