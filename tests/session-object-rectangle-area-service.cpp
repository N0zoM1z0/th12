#include "SessionObjectRectangleAreaService.hpp"
#include <assert.h>
#include <stddef.h>
#include <string.h>

void *g_SessionOwner44f4;

// A test-only virtual observer with the native list prefix and slot index.
// This supplies no reconstructed family implementation to the match harness.
struct TestNode
{
    virtual void Slot00() { assert(false); }
    virtual void Slot04() { assert(false); }
    virtual void Slot08() { assert(false); }
    virtual void Slot0c() { assert(false); }
    virtual void Slot10() { assert(false); }
    virtual void Slot14() { assert(false); }
    virtual int Slot18(const CameraVector *center, const CameraVector *size,
        unsigned int flags, int protection);
    TestNode *previous, *next;
    int transitionState;
    unsigned char unknown010[0x7d - 0x10];
    unsigned char enabled;
    int visits, result;
};
struct TestOwner
{
    unsigned char unknown000[0x18];
    TestNode *first;
    unsigned char unknown01c[0x470 - 0x1c];
    CameraVector center, size;
    unsigned int guard;
};
static const CameraVector *expectedCenter, *expectedSize;
static TestOwner *owner;
static unsigned int expectedFlags;

int TestNode::Slot18(const CameraVector *center, const CameraVector *size,
    unsigned int flags, int protection)
{
    assert(center == expectedCenter && size == expectedSize);
    assert(flags == expectedFlags && protection == 1);
    assert(!memcmp(&owner->center, center, sizeof(*center)));
    assert(!memcmp(&owner->size, size, sizeof(*size)));
    ++visits;
    next = NULL; // The service must already have saved the successor.
    return result;
}

int main()
{
    TestOwner storage, expected;
    owner = &storage;
    g_SessionOwner44f4 = owner;
    memset(owner, 0xcc, sizeof(*owner));
    owner->first = NULL;
    CameraVector center, size;
    const unsigned int centerBits[] = {0x7fa00001, 0x80000000, 0x7fcabcde};
    const unsigned int sizeBits[] = {0x7fc12345, 0x80000000, 0x3f800000};
    memcpy(&center, centerBits, sizeof(center));
    memcpy(&size, sizeBits, sizeof(size));
    expectedCenter = &center;
    expectedSize = &size;
    expectedFlags = 0x80000002;
    memcpy(&expected, owner, sizeof(expected));
    memcpy(&expected.center, &center, sizeof(center));
    memcpy(&expected.size, &size, sizeof(size));
    assert(ApplyRectangleToSessionObjects(&center, &size, expectedFlags) == 0);
    assert(!memcmp(owner, &expected, sizeof(expected)));

    TestNode nodes[4];
    assert(reinterpret_cast<char *>(&nodes[0].next) - reinterpret_cast<char *>(&nodes[0]) == 8);
    assert(reinterpret_cast<char *>(&nodes[0].transitionState) - reinterpret_cast<char *>(&nodes[0]) == 0xc);
    assert(reinterpret_cast<char *>(&nodes[0].enabled) - reinterpret_cast<char *>(&nodes[0]) == 0x7d);
    for (int i = 0; i < 4; ++i)
    {
        nodes[i].previous = i ? &nodes[i - 1] : NULL;
        nodes[i].next = i < 3 ? &nodes[i + 1] : NULL;
        nodes[i].transitionState = i == 1 ? 1 : 0;
        nodes[i].enabled = i == 2 ? 0 : 0x80;
        nodes[i].visits = 0;
        nodes[i].result = i + 3;
    }
    owner->first = nodes;
    expected.first = nodes;
    assert(ApplyRectangleToSessionObjects(&center, &size, expectedFlags) == 9);
    assert(nodes[0].visits == 1 && nodes[1].visits == 0);
    assert(nodes[2].visits == 0 && nodes[3].visits == 1);
    assert(nodes[0].next == NULL && nodes[1].next == &nodes[2]);
    assert(nodes[2].next == &nodes[3]);
    assert(!memcmp(owner, &expected, sizeof(expected)));
    return 0;
}
