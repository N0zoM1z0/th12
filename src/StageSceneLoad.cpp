#include "StageSceneLifecycle.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include <stdlib.h>
#include <string.h>

int __stdcall LoadStageSceneStorage(StageSceneStorageView *self, const char *filename)
{
    if (!self->source)
    {
        g_SecondaryProgramFilename[0]=0;
        strcat(g_SecondaryProgramFilename,filename);
        self->source=LoadResourceFile(g_SecondaryProgramFilename,&self->sourceSize,0);
        if (!self->source) return -1;
    }
    self->data=static_cast<StageSceneBlobHeaderView *>(malloc(self->sourceSize));
    memcpy(self->data,self->source,self->sourceSize);
    self->animation=AcquireAnimationDocument((self->variant & 1)+3,self->data->animationFilename);
    if (!self->animation)
    {
        AppendLog(&g_RuntimeLog.buffer,g_StageAnimationLoadError);
        return -1;
    }
    self->objects=reinterpret_cast<StageSceneObjectView **>(self->data+1);
    self->instances=reinterpret_cast<unsigned char *>(self->data)+self->data->instancesOffset;
    self->scriptBase=reinterpret_cast<unsigned char *>(self->data)+self->data->scriptOffset;
    for (int i=0;i<self->data->objectCount;++i)
        self->objects[i]=reinterpret_cast<StageSceneObjectView *>(reinterpret_cast<unsigned char *>(self->data)+reinterpret_cast<size_t>(self->objects[i]));
    self->objectVms=static_cast<SceneAnimationVmView *>(malloc(self->data->vmCount*sizeof(SceneAnimationVmView)));
    return 0;
}
