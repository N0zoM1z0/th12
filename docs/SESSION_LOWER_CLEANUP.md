# Lower session cleanup and settings notification

The five remaining direct cleanup services used by session422290 now have
maintained C++ source, together with the settings helper called by406930.
Original nominal class names, authorship, production TU partition, flags and
link order remain unknown. This closes source presence for those direct
services; their callbacks, constructors/startups and native product linkage
remain separate work.

| Complete owner | Native bytes | Candidate bytes | Linked fields | Result |
| --- | ---: | ---: | ---: | --- |
| List cleanup4280D0 | 231 | 231 | 21 | Exact |
| VM owner43DC30 | 273 | 281 | 23 | Size frontier |
| Three-chain cleanup44A120 | 267 | 267 | 30 | Exact |
| File cleanup40FA30 | 193 | 193 | 22 | Exact |
| VM/binding owner406930 | 482 | 490 | 45 | Size frontier |
| Settings adjustment422D70 | 90 | 86 | 2 | ABI/context frontier |

Three complete target-bound cold primary PE/MAP/PDB owners match with691 bytes
and all73 linked fields. Every boundary and origin was reviewed independently:
all65/70/64/52/125/40 decoded native instructions are reachable, each returned
extent ends before CC bytes, and Ghidra reports no external interior entries.
Nonexact candidates have full decoded field inventories with all23/45/2 fields
source-bound; this grants no exact credit and relaxes no size, offset or ABI
checks. The logical declarations are ordinary C++; the exact EBX/EAX receivers
arise from actual LTCG body/caller context.

## List, chains and file marking

Owner4280D0 removes chains8/C before draining the list at18. Each element's
vtable slot10 is called with its actual thiscall receiver. The next element is
saved before that virtual call, while previous/next links are reloaded after
it for unlinking. The captured element is deleted, and traversal uses the
saved successor. Neither the owner head nor the released links are cleared.
Global4B44F4 is cleared last. The virtual method body remains a real boundary.

Each chain operation captures the manager before the element null test,
checks flag8000 separately before and after UnregisterChainElement, and uses
critical section0 with byte depth0. A callback can change manager, later chain
fields or flags; subsequent operations read those fields again.

Owner44A120 removes chains8/C/24, captures the ID at3C, clears4B4534, calls the
actual ReleaseSecondaryAnimation and then clears that ID even when it was zero.
Owner40FA30 captures renderer and file10 and calls actual MarkMenuFileAnimations
before removing chains8/C;4B43D4 is cleared last. The earlier retained-pool note
incorrectly omitted this marker operation.

## Embedded VMs and captured children

Owner43DC30 removes chains8/C and clears4B4524 before its actual VM member at18
releases generated storage490. The VM clears its pointer unconditionally after
free. The physical source view covers the lifetime prefix; the original80Ch
constructor/allocation is not claimed as reconstructed.

Owner406930 has a complete524h physical allocation, with VM4C, data500,
bindings504 and auxiliary chain520. Nonzero gate3C and
`secondarySelection + 2 * primarySelection == 5` trigger an initial ID40 release,
clear and settings adjustment by10. It then freshly reloads/releases ID40,
followed by IDs44/48, clearing each. There are three chain removals at8/C/520,
correcting the earlier four-chain note.

The binding pointer504 is captured before4B43C4 is cleared. Actual C++ deletion
runs the binding destructor and frees that captured allocation;504 is then
cleared unconditionally. Data500 is read after those callbacks and conditionally
freed/cleared. The final automatic VM destructor frees/clears generated storage4C4.
The original constructors remain unsourced; fixture default construction of
these physical views is not mapped as native parent construction.

Both VM owners retain native EH frames, but the candidate emits an additional
eight-byte EH-state store before final member destruction. Owner406930 also retains different register
choices around settings adjustment and ID loads. Complete comparison
rejects281/273 and490/482. Original declaration/TU/compiler context remains
open; no padding, fake ABI or cropped comparison is used to hide this difference.

A bounded primary-TU `/EHsc` experiment, retaining every support TU's prior
profile, does not close these owners. Owner43DC30 loses its native EH frame and
shrinks to209/273. Owner406930 reaches482/482 with all45 candidate fields
source-bound, but the manager DIR32 field moves from native offset130 to133;
register and scheduling differences remain. The strict full Oracle rejects it.
The experiment's recipes, receipt, complete decoding and report are retained
compactly in `.analysis/session-lower-cleanup/`; its disposable producer is
removed. The configured `/EHs` contexts remain the maintained candidates.

## Settings and the former incomplete dispatcher boundary

The subsequent [host event checkpoint](SESSION_HOST_EVENTS.md) now reconstructs
all960 bytes through42134F. The13-byte hypothesis below describes the earlier
checkpoint; the current boundary is fully reviewed and source-mapped. Its new
candidate remains nonexact, as do settings and the two VM owners.

Helper422D70 reads current8, limit90 and step94. If current is already at or
above the limit, it returns0 without applying even a negative amount. Otherwise
it adds the signed amount. Only a value strictly exceeding the limit is clamped;
it then notifies the current host with event2/value0. Current and step are
reloaded after the call. The result compares signed quotients
`(current - amount) / step` and `current / step`, using the post-notification
current, not a cached pre-adjustment value. No invented zero-step guard is added.

Settings4B0C40 was already represented by an88h prefix ending at continueCount84.
The new physical projection reaches98h. Test executables back the old global
symbol with the larger projection through a link alias; they never write90/94
beyond an88h fixture allocation.

Native notification420F90 is not a complete13-byte function. That span allocates
stack space, saves registers and dispatches through the jump table at421334.
Its cases and epilogues extend beyond the inferred analyzer entry body. The
boundary was marked for review at that checkpoint. It has since been reviewed
and source-mapped through42134F; the current full candidate is828/960 with no
exact claim. At that checkpoint the settings helper retained a logical stdcall
boundary. It now includes the maintained event declaration and has an actual
event/factory
producer; its body stays86/90 with the restored native parameter allocation
and remaining register-save frontier. The controlled exact lower-owner producer
retains its established event boundary.

## Verification and retained evidence

The dedicated real-CRT VC9 i386 executable uses actual cleanup, VM, chain,
file marker, binding and animation-ID sources. Explicit fixtures supply only
host event dispatch, virtual element behavior, Win32 guards and allocation/free
observations. It checks saved-next versus fresh unlink links, captured managers,
late chain/flag changes, marker-before-removal, global-before-free timing,
republished pointers, all three chain removals, clamping, callback-modified
settings, late ID40 publication, actual binding releases and late raw/VM storage.
The expanded session executable also runs all five bodies through the actual
parent and checks captured deletion after replacement publication. These are
owned-source semantics checks, not original-game runtime equivalence.

Cold native/candidate decodings, full Oracle reports, field inventories and
passing CRT logs are retained under `.analysis/session-lower-cleanup/`.
The complete session/helper, dispatcher and outer-shutdown families are rebuilt
with the actual sources. Their complete candidates are1140/1135,138/141 and
439/431; all116/16/35 candidate fields are source-bound, without exact credit.
Independently controlled exact-owner contexts keep
their existing lower boundaries; sharing a header does not authorize broad
historical replay. The existing continue26 and sound-stop77 helpers retain complete zero-difference
comparisons; overlay stays83/88. Every configured artifact receipt is current,
with none missing or stale. Both CRT drivers, lightweight CI, generated progress
and staged/working diff checks pass. Reproducible CRT binaries are pruned after
retaining passing logs; current comparison families and receipts stay together.
The LTCG anchor executables are never run as games.

```bash
scripts/repo-python scripts/build-match-unit.py --unit destroy-session-list-owner --unit adjust-session-setting-value
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-list-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-vm-owner-4524
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-three-chain-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-file-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-vm-owner-43c4
scripts/repo-python scripts/compare-linked-function.py --unit adjust-session-setting-value
scripts/repo-python scripts/test-session-lower-cleanup.py
scripts/repo-python scripts/test-runtime-session-lifetime.py
```
