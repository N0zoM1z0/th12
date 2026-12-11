#include "SecondaryItemDrawing.hpp"
#include "StageSceneDrawing.hpp"

int __stdcall DrawSecondaryItemPool(SecondaryItemPoolView *pool)
{
    // The native draw loop excludes the final sixteen allocated records.
    SecondaryItemView *item = pool->records;
    int remaining = 2648;
    do
    {
        if (item->state && (item->primaryVm.flags.value & 1))
        {
            CameraVector &position = item->primaryVm.position;
            position.x = static_cast<float>(item->position.x + 32.0 + 192.0);
            position.y = static_cast<float>(item->position.y + 16.0);
            position.z = item->position.z;
            item->secondaryVm.position = position;
            if (position.y < 8.0f)
            {
                float distance = static_cast<float>(item->secondaryVm.position.y - 8.0);
                item->secondaryVm.position.y = 24.0f;
                unsigned char &alpha = reinterpret_cast<unsigned char *>(&item->secondaryVm.color)[3];
                if (distance >= 32.0f) alpha = 255;
                else alpha = static_cast<unsigned char>(distance * 0.03125 * 255.0);
                DrawSceneAnimationVm(g_RenderBatch, &item->secondaryVm);
                item->unknown9b8 = 1;
            }
            else
            {
                DrawSceneAnimationVm(g_RenderBatch, &item->primaryVm);
                item->unknown9b8 = 0;
            }
        }
        ++item;
    } while (--remaining);
    return 1;
}
