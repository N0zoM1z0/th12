#include "StageSceneObjects.hpp"

void __stdcall ResetStageMesh(StageMeshView *self,float x,float y,float width,float height)
{
    if(!self->rows) return;
    CameraVector position;
    position.x=static_cast<float>(x+192.0+32.0);
    float originY=static_cast<float>(y+16.0);
    position.y=originY;position.z=0.0f;
    float stepX=width/static_cast<float>(static_cast<int>(static_cast<unsigned int>(self->rows)-1));
    float stepY=height/static_cast<float>(static_cast<int>(static_cast<unsigned int>(self->columns)-1));
    CameraVector *source=self->positions;
    RenderVertex *vertex=self->vertices;
    for(int row=0;row<self->rows;++row)
    {
        for(int column=0;column<self->columns;++column,++source,++vertex)
        {
            *source=position;
            *reinterpret_cast<CameraVector *>(vertex)=position;
            vertex->u=static_cast<float>(source->x/640.0);
            vertex->v=static_cast<float>(source->y/480.0);
            if(vertex->u<0.0f) vertex->u=0.0f;
            if(vertex->v<0.0f) vertex->v=0.0f;
            vertex->color=0xffffffff;vertex->rhw=1.0f;
            position.y+=stepY;
        }
        position.y=originY;position.x+=stepX;
    }
    PublishStageMesh(self);
}
