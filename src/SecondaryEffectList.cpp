#include "SecondaryEffectList.hpp"

void __stdcall AppendSecondaryEffectNode(SecondaryEffectNodeView *head,SecondaryEffectNodeView *node)
{
    while(head->next) head=head->next;
    if(head->next)
    {
        node->next=head->next;
        head->next->previous=node;
    }
    head->next=node;
    node->previous=head;
}
