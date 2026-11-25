#include "SecondaryActorConstruction.hpp"

SecondaryActorConstructionView::SecondaryActorConstructionView(const char *name)
{
    memset(&state, 0, sizeof(state));
    main.flags &= ~1u;
    main.time = 0.0f;
    current = &main;
    main.instruction = 0;
    main.owner = this;
    main.id = -1;
    main.unknown1018 = 0;
    threads.vm = &main;
    threads.next = 0;
    threads.previous = 0;
    state.owner = this;
    state.localTween.duration = 0;
    state.offsetTween.duration = 0;
    for (int i = 0; i < 6; ++i) state.pairTweens[i].duration = 0;
    state.unknown168c = -1;
    memset(&state.offset, 0, sizeof(state.offset));
    memset(&state.local, 0, sizeof(state.local));
    memset(&state.world, 0, sizeof(state.world));
    state.extentX = 24.0f;
    state.extentY = 24.0f;
    state.extentZ = 24.0f;
    state.unknown0dc = 24.0f;
    state.index = -1;
    state.node.actor = this;
    state.node.next = 0;
    state.node.previous = 0;
    memset(&state.effect, 0, sizeof(state.effect));
    state.effect.id = 0;
    state.effect.height = 32.0f;
    state.effect.width = 32.0f;
    state.frame.ResetFrame(-1);
    state.timer1690.ResetFrame(-1);
    state.timer16a4.ResetFrame(-1);
    state.enabled = 1;
    unknown103c = 0;
    program = g_SecondaryMaster->program;
    current->instruction = FindSecondarySubroutine(program, name);
    current->time = 0.0f;
    state.counter.flags &= ~2u;
    state.counter.value = 0;
    state.counter.unknown004 = 0;
    state.counter.unknown008 = 0;
    for (int i = 0; i < 8; ++i)
    {
        state.slots[i].lifeThreshold = -1;
        state.slots[i].frameLimit = -1;
        state.slots[i].lifeScript = 0;
    }
    for (int i = 0; i < 16; ++i) state.animationIds[i] = static_cast<unsigned int>(-1);
}
