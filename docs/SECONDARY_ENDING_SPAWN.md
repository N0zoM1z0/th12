# Secondary ending startup

`BeginSecondaryEndingController` at `0x0044A8A0` owns 703 bytes through the
RET at `0x0044AB5E`. Its sole direct caller is the live owner update at
`0x0044A4C8`, supplying the controller in ESI and the mode in EAX. The call
at `0x0044A916` is one of the ten direct calls of the shared actor creator
`0x00412990`. Boundaries are reviewed independently; original authorship and
nominal source types remain indeterminate.

The one-shot gate is owner +2Ch and is set before constructing the actor.
Modes 1–3 select Red, Blue and Green; -1 selects Rainbow. The four initial
counter values at `0x004B33F0` are indexed by the signed quotient of session
settings +8 and +94h, not their remainder. The adjacent table at `0x004B33E0`
contains the four script-name pointers. The zeroed 50h creation block uses
position `(0, 128, 0)` and the selected counter. The setup captures the
actor's ID and installs the actual ending callback before refreshing the
session's value display and creating the type-2 pulse at the original
creation position.

The first host animation is script 82 on layer 23. The returned ID is looked
up and the VM's callback is notified with 7–10 before storing the event.
The controller then resets the timer, queues sound 52 and pans sound 54 by
the **live actor's** X. Script 207 is bound and published to the primary back
list at the live relative XYZ offset, under the slot-9 lock when enabled.
This publication's ID belongs at owner +3Ch. Only after publishing it does
the owner clear its factor and counts and create the two host animations,
134 and 136, reloading the live host. Their IDs land at +40h/+44h. The
last write sets the 720-frame end marker.

## Selected comparisons

The complete standalone primary contribution is 677/703 bytes. The recipe
supplies the actual creator, animation, refresh, retained-effect and sound
providers. All 13 native direct-call roles and 22 of 24 absolute-field roles
are present; this context folds a host and renderer global into callee inputs.
The private top-level registers and native stack homes are not yet recovered.
Strict extent rejects. The genuine outer update is needed to select the
native caller context; there is no substitute private-register declaration.

Adding the actual startup body to an affected retained-object dispatcher
relink retains 17,628/17,740 bytes, all 143 ordered classes and 835/836 fields.
The integrated creator keeps 582/582 bytes and still swaps the native
zero and one registers. These are diagnostics, not new exact ledger entries.

The focused real-CRT fixture runs the actual list publisher, ID lookup,
sound queue and Win32 lock, with test-only substitutions at external actor,
effect and animation creation boundaries. It checks both lock modes, all four
mode/counter selections, live host replacement, callback/event order, timers,
XYZ placement, IDs and the reentry gate. It does not execute shipped scripts
or prove game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit begin-secondary-ending-controller
scripts/repo-python scripts/compare-linked-function.py --unit begin-secondary-ending-controller
scripts/repo-python scripts/test-secondary-ending-spawn.py
```
