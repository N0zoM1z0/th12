#include "SceneRendererConstruction.hpp"
#include "Camera.hpp"
#include <new>

extern "C" void __stdcall RenderCameraProbe(CameraView *,CameraView *,RenderBatchView *);

// Real lifetime operations and independent dynamic camera/batch calls retain
// their genuine inputs. This address-anchor diagnostic image is never executed.
extern "C" void *__stdcall SceneRendererDrawingProbe(void *storage,CameraView *first,
    CameraView *second,RenderBatchView *batch,int operation)
{
    if(operation==0)return new(storage) SceneRendererView;
    if(operation==1)static_cast<SceneRendererView *>(storage)->~SceneRendererView();
    else RenderCameraProbe(first,second,batch);
    return storage;
}
