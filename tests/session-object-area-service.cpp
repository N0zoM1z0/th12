#include "SessionObjectListServices.hpp"
#include <assert.h>
#include <string.h>
#include <stddef.h>

void *g_SessionOwner44f4;
struct PassiveNode
{
    void *vtable;
    PassiveNode *previous, *next;
    int transitionState;
};
struct PassiveOwner
{
    unsigned char unknown000[0x18];
    PassiveNode *first;
    unsigned char unknown01c[0x470 - 0x1c];
    CameraVector center;
    unsigned int guard;
};
typedef char InputLayout[(offsetof(PassiveNode, next) == 8 &&
    offsetof(PassiveNode, transitionState) == 0xc &&
    offsetof(PassiveOwner, center) == 0x470) ? 1 : -1];

int main()
{
    // Only empty/state1 paths execute. No native family is constructed and no
    // vtable callback or owned provider is supplied by this physical input.
    PassiveOwner owner, expected;
    memset(&owner, 0xcc, sizeof(owner));
    owner.first = NULL;
    g_SessionOwner44f4 = &owner;
    unsigned int bits[] = {0x7fa00001, 0x80000000, 0x7fcabcde};
    CameraVector center;
    memcpy(&center, bits, sizeof(center));
    memcpy(&expected, &owner, sizeof(owner));
    memcpy(&expected.center, bits, sizeof(center));
    assert(ApplyAreaToSessionObjects(&center, 32, 3, 1) == 0);
    assert(!memcmp(&owner, &expected, sizeof(owner)));

    PassiveNode nodes[2], saved[2];
    memset(nodes, 0xa5, sizeof(nodes));
    nodes[0].next = &nodes[1]; nodes[1].next = NULL;
    nodes[0].transitionState = nodes[1].transitionState = 1;
    memcpy(saved, nodes, sizeof(nodes));
    owner.first = nodes;
    memcpy(&expected, &owner, sizeof(owner));
    assert(ApplyAreaToSessionObjects(&center, -1, 0x80000000, 0) == 0);
    assert(!memcmp(&owner, &expected, sizeof(owner)));
    assert(!memcmp(nodes, saved, sizeof(nodes)));
    return 0;
}
