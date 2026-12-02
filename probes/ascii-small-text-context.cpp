#include "AsciiTextQueue.hpp"

extern "C" void __stdcall AsciiTextQueueProbe(AsciiSceneView *,
    const CameraVector *,const char *,int,double,const char *,int);

// Independent queue/formatter contexts preserve the actual provider inputs.
// The address-anchor image is never executed.
extern "C" void __stdcall AsciiSmallTextProbe(AsciiSceneView *self,
    const CameraVector *position,const char *format,int integer,double real,
    const char *text,int mode)
{
    if(mode==2) self->QueueSmallTextFormat(position,format,integer,real,text);
    else AsciiTextQueueProbe(self,position,format,integer,real,text,mode);
}
