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
| VM owner43DC30 | 273 | 273 | 23 | Exact, including EH cleanup closure |
| Three-chain cleanup44A120 | 267 | 267 | 30 | Exact |
| File cleanup40FA30 | 193 | 193 | 22 | Exact |
| VM/binding owner406930 | 482 | 482 | 45 | 27 full differences; strict field rejection |
| Settings adjustment422D70 | 90 | 86 | 2 | ABI/context frontier |

The four exact rows have complete target-bound cold primary PE/MAP/PDB owners.
Every boundary and origin was reviewed independently:
all65/70/64/52/125/40 decoded native instructions are reachable, each returned
extent ends before CC bytes, and Ghidra reports no external interior entries.
Nonexact candidates have full decoded field inventories with all45/2 fields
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
free. The physical owner now covers the complete80Ch popup allocation: named
flags, file10, next slot14, VM18 and13 popup records at4CC. Its ordinary member
construction, whole-owner clear, flag2 and publication are recovered through
[creation43DD50](ACTOR_POPUP_CREATION.md). The historical type spelling retains
`PrefixView` for established mappings; a temporary derived storage type has
been removed. Original nominal class/name remains unknown.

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
The actual constructor and406880 registration/406B20 factory now have
[maintained creation source](SESSION_OWNER_43C4_CREATION.md). Both timers and
VM4C construct before the whole524h clear, state flag2 and publication. Native
standalone constructor406850/47 was recovered from an inventory gap with its
own boundary/origin review and selected comparison.

The initial VM-owner candidates retain native EH frames, but emit an additional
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

The later popup-creation review applies TH10's exception-contract lesson to
the actual VC9 source: a TU-local `__declspec(nothrow)` declaration for CRT
`free`, before parsing the inline VM destructor, removes the extra state
store under `/EHs`. This does not change the allocator ABI or VM cleanup body.
The first cold result is273/all23/full0 for43DC30 and482/all45/full29 for406930;
the three exact sibling bodies remain zero-difference. The latter still has
settings-call input registers and ID/manager scheduling differences, including
manager field133 versus native130; no exact credit follows from equal sizes.

The first273-byte parent result was insufficient on its own: its emitted EH
cleanup passes VM18 in ESI to a private30-byte VM destructor, whereas the native
cleanup uses ECX and the actual34-byte destructor4026E0. Native handler49700B
references a36-byte FuncInfo at4AB83C with one state; unwind map4AB834 transitions
to -1 through497000, loads saved owner at EBP+4, adds18 and tails to4026E0.
Review that full metadata/cleanup path as well as all23 parent-body fields.
The real Stage constructor's8+3 VM arrays supply the observed constructor and
destructor address escapes at402970. The ownership context preserves those
source edges with an independent Stage receiver; it does not force a register
or invent a destructor function type.

The maintained cold ownership graph now closes that obligation. Parent273/all23
and every byte agree with the native stack receiver and RET4. The full27-byte
EH handler and its3 decoded fields,36-byte FuncInfo,8-byte unwind map,11-byte
ECX/member18 cleanup with its sole tail field, and actual34-byte VM destructor
with its sole free field also agree after exhaustive role-bound normalization.
The VM destructor is emitted by real selected source with full PDB ownership;
the Stage array address escapes preserve its public ECX interface. All three
existing exact siblings replay with zero differences in this same cold family.
406930 remains482/all45/full29 and strict field rejection. No metadata bytes
were copied into C++ and no ABI declaration was fabricated.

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

The current owner change selects the five lower owners, both singleton release
adapters, popup creation and actual session teardown. The adapters remain28/
all3/full0 each; session remains1140/native1135/all116/full1078 with5 extra and
strict size rejection. Unchanged continue/sound/overlay/outer-shutdown contexts
are not replayed merely because they share declarations. Older named reports
and receipt claims describe historical checkpoints, not intact caches. Source
and recipe checkpoints remain in Git; disposable families and their receipts
are removed together after terminal verification under [artifact policy](RE_ARTIFACTS.md).
The current creation, lower-cleanup and runtime-session real-CRT source drivers
all pass with the complete popup owner. Lightweight CI and diff checks pass.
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


## Isolated real settings/event caller graph

The current406930 recipe has its own SessionVmOwner43c4 output family. It links
existing actual host-event, flag-bit, factory, pool, publication, script and
sprite sources alongside the lower ownership graph. Independent service inputs
keep the complete event/settings/factory operations visible. No maintained body
or public interface changes, and the four exact lower recipes retain their
separate producer. This is a diagnostic source graph, never a runnable game.

Cold482/native482/all45/full27 restores the native settings-call EAX receiver
and EBX amount (the earlier generic graph had29 differences). Remaining offsets
96/98 and104..139 concern ID argument loads/clears and the first manager load;
manager field133 still differs from native130. Strict field comparison rejects.
The actual settings support is still86/native90: its early-return saves and
extra native entry ECX push remain open. Its source, bindings and native input
roles are separate from complete codegen acceptance.

A bounded native direct-call scan finds settings calls at40698A,4269EA,426AC2
and42703F. The latter belongs to the complete189-byte item pickup426FF0; the
middle two lie inside the unsourced5072-byte425C20 owner. Recover these real
callers rather than adding unused diagnostic arguments to obtain the extra
register save. The existing1968-byte reference emitter refresh4385B0 is another
unsourced service used by those item callers.

The189-byte [item power pickup](SECONDARY_ITEM_POWER_PICKUP.md) now has complete
ordinary member source and supplies the actual amount1 settings return use.
Real popup/positioned-sound providers and independent sound inputs join this
same isolated graph. Its paired cold cleanup remains482/all45/full27; pickup
itself is185/native189/all16/full149 with4 missing. Both strict comparisons
reject. The item/settings source examples pass through the real VC9 CRT with
explicit external-service fixtures; no historical exact cohort was replayed.


## Independent destruction and storage release at 00428230

The complete 21-byte physical wrapper preserves the incoming EAX owner in
EBX, invokes the actual list destructor004280D0, passes that same allocation
to CRT operator delete0046CA4F, and returns the original pointer in EAX. It
has no null check or deleting-destructor flag. The pointer is only an
incidental returned address, not a live object after the call. The ordinary
typed wrapper uses the existing list-owner projection without inventing a
nominal class declaration. The previously reviewed nine-instruction span
and indeterminate origin remain; direct call/jump scan found no incoming
reference, so original caller and nominal declaration remain open.

Cold selected VC9 linked replay matches the whole primary 21-byte owner
and both decoded REL32 fields with zero differences. The context includes
the maintained list cleanup and chain removal providers, rather than a
replacement destructor. The selected wrapper comparison does not establish
whole-product linkage or original-game runtime parity.


## Three-chain owner storage release

The complete reviewed owner44A290/21 calls the actual exact destructor
44A120, then CRT operator delete and returns the original allocation
address. No null guard is present. The natural independent receiver and
release flag probe preserves the destructor's private receiver ABI; the
wrapper takes EAX and preserves the address in EBX. Selected cold replay
accepts both call fields and all21 bytes with zero differences. Original
incoming references and nominal source attribution remain unknown. No
original runtime or whole-product closure claim.
