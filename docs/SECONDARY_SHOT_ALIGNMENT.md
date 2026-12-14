# Secondary shot alignment update

The update table at 004AEBD4 contains 0043A810 in slot 3 (004AEBE0).
The complete entry ends at 0043A934 with RET before the following INT3.
The callback receives the reference owner in ECX and the shot in EDX; the
owner is unused. No original symbol, authorship, or TU identity is proved.

## Recovered behavior

- State 2 returns without changing the shot.
- A missing master clears only the cached actor pointer. At frames
  5 through 999, an available master supplies a fresh nearest-actor
  search with strict 192-unit radius. A found actor replaces the serial;
  failed serial validation clears both cached fields.
- A valid cached target must be in the inclusive vertical band from
  shot Y minus 16 through shot Y plus 32. The native ordered x87 tests
  reject unordered values.
- On alignment, clear speed and the two planar velocity components,
  signal animation event 2, and assign timer frame 1000. Reload the
  actor from the shot after the event and timer calls. Store float pi
  at shot +70h if the target is strictly left of the shot, otherwise zero.
- At frame 1004, set speed to 24 and assign the angle through two
  consecutive calls to the actual NormalizeAngle provider. The +70h
  storage is also used by other shot types, so this interpretation is
  local to this callback. No layout change to the common shot record
  is necessary.

The native serial predicate does not guard a nonzero serial against a
missing master. The reconstruction retains that observed call contract,
rather than adding unobserved malformed-input behavior.

## Verification

The initial cold VC9 linked contribution was 293/293 bytes with all 12
canonical linked roles decoded; two constant offsets differed by six
bytes each. Expressing the ordered comparisons with the target coordinate
first, and ordering the frame tests as in the native body, restores all
12 linked field positions. The selected source was cold rebuilt and
strictly replayed over the complete extent. Four differing bytes remain
at offsets 169, 174, 204 and 207, corresponding to EAX versus ECX for the
animation ID load/push and ECX versus EDX for the post-call actor reload.
The extra explicit-local experiment left those four differences unchanged.
This is a nonexact source implementation, not an exact ledger entry.

The real-CRT focused fixture links the actual nearest-actor, serial,
event lookup, timer and angle providers. It checks both inclusive
vertical edges, misses, strict radius, actor rejection, frame gates,
release-state immutability, null master with zero serial, post-event
direction selection, timer bookkeeping, and the 1004 launch. The event
callback asserts that speed and XY velocity are cleared before notification
and that Z velocity is untouched. It also checks that notification does
not run the animation interpreter. These are source-semantic tests, not
a target-game runtime equivalence result.

```sh
scripts/repo-python scripts/test-secondary-shot-alignment.py
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-alignment-shot
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-alignment-shot
```
