#include "StageSceneObjects.hpp"

void __stdcall PublishStageMesh(StageMeshView *self)
{
    if(!self->rows) return;
    RenderVertex *source=self->vertices;
    for(int row=0;row<static_cast<int>(static_cast<unsigned int>(self->rows)-1);++row)
    {
        RenderVertex *destination=static_cast<RenderVertex *>(self->rowVms[row]->generatedVertices);
        for(int column=0;column<self->columns;++column)
        {
            *destination++=*source;
            *destination++=source[self->columns];
            ++source;
        }
    }
}
