#include "SessionObjectListServices.hpp"
#include "SessionLowerCleanup.hpp"

namespace
{
struct SessionTransitionListObject : SessionOwnedNodeView
{
    int transitionState;
    unsigned char unknown010[0x438 - 0x10];
    SceneVmTimer time;
    int protection;
};
struct SessionTransitionListVtable
{
    void *unknown000[5];
    int (__thiscall *transition)(SessionOwnedNodeView *, int, int);
};
typedef char SessionTransitionListLayout[(
    offsetof(SessionTransitionListObject, transitionState) == 0xc &&
    offsetof(SessionTransitionListObject, time) == 0x438 &&
    offsetof(SessionTransitionListObject, protection) == 0x44c &&
    offsetof(SessionTransitionListVtable, transition) == 0x14) ? 1 : -1];
}

int ResetAndTransitionSessionObjects()
{
    SessionListOwner44f4PrefixView *owner =
        static_cast<SessionListOwner44f4PrefixView *>(g_SessionOwner44f4);
    for (SessionOwnedNodeView *node = owner->first; node;)
    {
        SessionOwnedNodeView *next = node->next;
        SessionTransitionListObject *object = static_cast<SessionTransitionListObject *>(node);
        object->time.SetFrame(-1);
        int (__thiscall *transition)(SessionOwnedNodeView *, int, int) =
            reinterpret_cast<SessionTransitionListVtable *>(node->vtable)->transition;
        object->protection = 0;
        transition(node, 1, 0);
        node = next;
    }
    return 0;
}

int __stdcall TransitionSessionObjects(int emitItems, int respectProtection)
{
    SessionListOwner44f4PrefixView *owner =
        static_cast<SessionListOwner44f4PrefixView *>(g_SessionOwner44f4);
    for (SessionOwnedNodeView *node = owner->first; node;)
    {
        SessionOwnedNodeView *next = node->next;
        if (static_cast<SessionTransitionListObject *>(node)->transitionState != 1)
            reinterpret_cast<SessionTransitionListVtable *>(node->vtable)->transition(
                node, emitItems, respectProtection);
        node = next;
    }
    return 1;
}
