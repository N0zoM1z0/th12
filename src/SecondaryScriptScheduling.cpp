#include "SecondaryScriptCalls.hpp"

int __stdcall UpdateSecondaryScripts(SecondaryManager *self, float delta)
{
    int first = 1;
    for (SecondaryThread *node = &self->threads; node;)
    {
        SecondaryThread *next = node->next;
        self->current = node->vm;
        int result = RunSecondaryScript(self->current, delta);
        if (first)
        {
            if (result) return -1;
            first = 0;
        }
        else if (result)
        {
            delete self->current;
            if (node->next) node->next->previous = node->previous;
            if (node->previous) node->previous->next = node->next;
            node->next = 0;
            node->previous = 0;
            delete node;
        }
        node = next;
    }
    self->current = &self->main;
    return 0;
}
