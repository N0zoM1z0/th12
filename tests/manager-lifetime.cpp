#include "SecondaryManagerLifecycle.hpp"
#include <assert.h>
#include <new>
#include <stdlib.h>
#include <string.h>

static int derivedDestroyed;
struct DerivedFixture : SecondaryManager
{
    virtual ~DerivedFixture() { ++derivedDestroyed; }
};

__declspec(noinline) static void CheckDefaults(SecondaryManager *manager)
{
    assert(manager->ExecuteInstruction() == 0);
    assert(manager->ReadGlobalInt(-2) == 0);
    assert(manager->GlobalIntPointer(-2) == 0);
    assert(manager->ReadGlobalFloat(-2) == 0.0f);
    assert(manager->GlobalFloatPointer(-2) == 0);
}

static void AddOwnedThreads(SecondaryManager *manager)
{
    SecondaryThread *first = new SecondaryThread;
    SecondaryThread *second = new SecondaryThread;
    first->vm = new SecondaryVm;
    second->vm = new SecondaryVm;
    assert(first->vm->stack.top == 0 && first->vm->stack.frame == 0);
    first->next = second; first->previous = &manager->threads;
    second->next = 0; second->previous = first;
    manager->threads.next = first;
}

int main()
{
    union Storage
    {
        double alignment;
        unsigned char bytes[sizeof(SecondaryManager)];
    } storage;
    memset(storage.bytes, 0xa5, sizeof(storage.bytes));
    SecondaryManager *placed = new (storage.bytes) SecondaryManager;
    // Observe only object bytes: ordinary construction does not initialize
    // current, program, root links, VM flags or the stack data.
    for (unsigned int i = 4; i < sizeof(SecondaryManager); ++i)
        assert(storage.bytes[i] == ((i >= 0x1010 && i < 0x1018) ? 0 : 0xa5));
    placed->threads.next = 0; // Required destructor precondition for this fixture.
    CheckDefaults(placed);
    ResetSecondaryMainThread(placed);
    assert(placed->current == &placed->main && placed->threads.next == 0);
    placed->~SecondaryManager(); // Explicit destruction keeps the storage.

    SecondaryProgramView program;
    program.subroutines = static_cast<SecondarySubroutine *>(malloc(sizeof(SecondarySubroutine)));
    assert(program.subroutines != 0);
    program.subroutines[0].name = "retained";
    program.subroutines[0].body = 0;
    SecondaryManager *manager = new SecondaryManager;
    ResetSecondaryMainThread(manager);
    manager->program = &program;
    AddOwnedThreads(manager);
    delete manager;
    assert(strcmp(program.subroutines[0].name, "retained") == 0);

    DerivedFixture *derived = new DerivedFixture;
    ResetSecondaryMainThread(derived);
    AddOwnedThreads(derived);
    manager = derived;
    delete manager;
    assert(derivedDestroyed == 1);
    return 0;
}
