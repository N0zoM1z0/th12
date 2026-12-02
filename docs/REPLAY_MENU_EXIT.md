# Replay menu animation exit helper

CloseReplayMenuAnimations at004339C0 is complete cold exact: all101 bytes and
all4 linked fields have zero differences in the primary-source PE/MAP/PDB
contribution. The independent native review covers27 instructions, both
boundaries, all references and no internal alignment. Original nominal class,
authorship and production translation unit remain unknown.

The source uses an ordinary stdcall receiver. VC9 LTCG naturally recovers the
native private ESI receiver/RET0 and BX event1. The five-TU selected producer
links actual animation event and lookup providers plus independent probes.
The event provider retains BX reads and RET4 in this context; its support
presence does not create another accepted ledger entry. The comparison image
contains unresolved-symbol data anchors and must never execute.

## Ordered effects

1. Publish mode19 to the captured menu.
2. Call the inline SceneVmTimer SetFrame(-1) spelling on its first timer.
   This sets previous=-1, current0 and fraction0. If flag1 was clear, it also
   sets the scale pointer to g_AnimationTimeScale and sets that flag while
   retaining all other flag bits. If already initialized, the pointer is kept.
3. Signal background ID1EC with event1 through the actual event provider.
4. Read menu ID1E8 freshly and signal it with event1.
5. Read saved scale2D8 freshly and restore g_AnimationTimeScale.

Both event callbacks can observe the already-published mode and timer. A
background callback can replace the next menu ID; either callback can change
the eventual saved scale. The function retains its receiver regardless of
changes to the global menu pointer. It does not republish mode19 or reset the
timer after callbacks. A callback exception leaves prior publications intact
and skips the final scale restoration. Missing IDs use the actual provider's
ordinary no-event path; the helper still restores scale afterward.

Do not substitute an out-of-line SetStageTimer call or SetFrame(0). The same
timer layout has distinct source spellings: here SetFrame(-1) emits the native
inline initialization and reset exactly.

## Bounded runtime examples

Six four-TU VC9 i386 real-CRT cases run this helper with the actual event and
lookup sources. Only callbacks and the unused interpreter entry are fixtures.
They cover initialized/lazy timers, event order, fresh menu ID and saved scale,
negative-zero scale bits, captured receiver, callback changes to mode/timer,
exceptions from either event, and missing IDs. The complete two2E0 menu
allocations and all three event-VM projections are compared. The synthetic
renderer allocates only the existing partial lookup extent; no game data or
diagnostic anchor code runs. Original-game runtime and product closure remain
separate obligations.

```bash
scripts/repo-python scripts/replay-exact-units.py --unit close-replay-menu-animations
scripts/repo-python scripts/test-replay-menu-exit.py
```

The later state handler433BB0 calls this helper from mode19 after frame>=12,
then publishes mode27 and applies the fresh first-selection dispatch. That
caller now has [complete nonexact source](REPLAY_PAUSE_MIDDLE.md).
Score/name initializer433A30 now has complete source
but retains2 register-byte differences; see [its contract](REPLAY_MENU_SCORE.md).
