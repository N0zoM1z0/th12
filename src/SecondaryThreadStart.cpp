#include "SecondaryScriptCalls.hpp"

void __stdcall StartSecondaryThread(SecondaryManager *self, int id, int skip)
{
    SecondaryVm *vm = new SecondaryVm;
    SecondaryThread *node = new SecondaryThread;
    vm->time = 0.0f;
    vm->id = id;
    vm->owner = self;
    vm->instruction = 0;
    vm->difficulty = self->current->difficulty;
    node->vm = vm;
    node->next = 0;
    node->previous = 0;
    SecondaryThread *root = &self->threads;
    if (root->next)
    {
        node->next = root->next;
        root->next->previous = node;
    }
    root->next = node;
    node->previous = root;
    EnterSecondaryScriptFrame(vm, self->current, skip);
}
