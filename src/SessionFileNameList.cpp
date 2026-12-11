#include "SessionFileNameList.hpp"
#include <stdlib.h>

void __stdcall ClearSessionFileNameList(SessionFileNameListView *owner)
{
    if (owner->names)
    {
        for (int i = 0; i < owner->count; ++i)
        {
            char *name = owner->names[i];
            if (name)
            {
                free(name);
                owner->names[i] = 0;
            }
        }
        if (owner->names)
        {
            free(owner->names);
            owner->names = 0;
        }
        owner->names = 0;
    }
}
