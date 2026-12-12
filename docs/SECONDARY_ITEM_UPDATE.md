# Retained item pool update

The registration routine at `0x00425940` installs the update callback
`0x00427380` at priority 22. The callback takes the pool in ECX and returns
with plain `RET`. When the dialogue session exists, it reads the word at
`+0x60` (not the session's first flags word). Any set bit in `0x405` skips the
update and returns 1. Otherwise it passes the same pool on the stack to
`0x00425C20` and returns that worker's result. No pool check or additional
pause mode is introduced.

## Callback ownership and comparison

The 50-byte extent `0x00427380..0x004273B1` includes both return paths. It
follows the independently reviewed draw owner and a single `INT3`, and ends
before another `INT3` gap. A target-attested read-only span review decodes all
50 bytes, finds no external interior references, and identifies the registered
pointer in the instruction at `0x00425984`. An unaligned whole-file absolute
scan identifies its sole literal at `0x00425987`; a raw executable `E8`/`E9`
scan finds no other entry or interior transfer candidate. Origin remains
indeterminate; registration does not prove the original declaration or TU.

`src/SecondaryItemUpdateCallback.cpp` supplies the complete callback. The
selected VC9 registration graph emits 44 bytes, preserves the checks and both
returns, but keeps the pool in ECX until pushing it. The native body saves
ESI and uses ECX as scratch instead of EDX. The two linked operands bind the
live dialogue singleton and the actual update-worker entry. Strict comparison
rejects the unequal extent; this is not an exact owner. The independently
accepted registration recipe is not replaced. No anchor executable is run.

```bash
scripts/repo-python scripts/build-match-unit.py --unit session-retained-pool-update-callback
scripts/repo-python scripts/compare-linked-function.py --unit session-retained-pool-update-callback
scripts/repo-python scripts/test-session-retained-pool.py
```

## Full worker frontier

`0x00425C20..0x00426FEF` is the 5,072-byte update worker. The native callback
uses its stack-pool `RET 4` interface. The worker clears pool counters
`+0x666FDC` and `+0x666FD4`, then walks **2,664** records starting at `+0x14`,
with stride `0x9D8`. Unlike the [draw pass](ACTOR_DROPS.md), this includes the
final sixteen records. State zero skips a record. State 5 decrements the dword
at item `+0x9C0` and, once it becomes negative, resets/rebinds the primary VM
using `type + 0xA5`, sets state 2, and skips the rest of the update for that
record. The terminal path returns 1.

The worker still needs complete source. Do not substitute the callback, the
worker declaration, or any isolated pickup helper for that owner. Its three
reviewed dispatch tables, normal state transitions, movement/collection gates,
and terminal cleanup all remain whole-owner obligations. The complete code
region has 87 direct calls to 33 targets, including two calls to the animation
VM and six each to creation and release. The call at `0x004268AB` passes
item position in ESI to `0x0044AC00` and uses its x87 result as the angle for
`SetSecondaryItemVelocity`. That helper validates the ending controller's
secondary actor ID against the master list, but computes the angle toward the
controller's separately stored `actor` pointer, not the matching list entry.
The other ending service at `0x0044ACA0` still needs a full switch review.
Existing actual providers include [power pickup](SECONDARY_ITEM_POWER_PICKUP.md), [value
pickup](SECONDARY_ITEM_VALUE_PICKUP.md), and the ending transition. The
lifetime fixture uses a worker observer solely to verify that the registered
real callback suppresses or forwards updates as declared. It does not verify
item movement, pickup or native game runtime equivalence.
