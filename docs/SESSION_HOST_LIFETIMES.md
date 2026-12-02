# Session host and references lifetimes

This batch replaces session cleanup's host `41DC50` and references `436270`
boundaries with actual C++ lifetime owners. It also sources host construction,
startup, precleanup, factory and both global-release helpers. The verified
Japanese 1.00b target was reviewed read-only with local Ghidra and full pinned
Capstone decoding. Original nominal declarations, authorship, exception flags,
TU partition and product linkage remain open.

| Complete native owner | Native bytes | Candidate in this context | Linked fields | Result |
| --- | ---: | ---: | ---: | --- |
| Host constructor `41D150` | 242 | 242 | 17 | Exact |
| Host startup `41D250` | 339 | 339 | 15 | Exact |
| Host precleanup `41D9C0` | 468 | 468 | 15 | Nonexact, 16 candidate fields |
| Host destructor `41DC50` | 742 | 775 | 46 | Complete-size rejection |
| Host factory `41DF40` | 150 | 150 | 7 | Exact |
| Host global release `41E000` | 28 | 28 | 3 | Exact |
| References destructor `436270` | 415 | 417 | 32 | Complete-size rejection |
| References global release `4364D0` | 28 | 28 | 3 | Exact |

All eight complete boundaries, decoded instructions, returns, CC neighbors and
external interior entries were reviewed individually. The initial constructor,
factory and two release owners pass complete cold primary PE/MAP/PDB
comparisons; startup is now also exact. Generated progress is the count
authority. Other owners are fully sourced without exact credit. Full field
inventories bind every candidate field, including qualified compiler EH statics;
they do not relax the canonical size, field-offset or calling-convention guards.

## Host allocation and actual member lifetimes

The factory proves a6D50h allocation. The constructor and destructor agree on
these actual `SceneAnimationVmView` members:

| Offset | Member |
| --- | --- |
| `10` | Array of8 VMs |
| `25B0` | Array of8 VMs |
| `4B50` | Array of2 VMs |
| `54B8` | Array of4 VMs |
| `678C` | One VM following an opaque word |

The last VM's generated-storage pointer is at6C04 (`678C + 478`); it is not a
separate temporary allocation. Construction invokes all23 VM constructors,
then two timers clear flag1 at6CD0/6D2C, before the entire owner is memset to0.
It sets flag2 and publishes4B43E4 afterwards. Default VM sprite IDs are therefore
overwritten as in the target. Automatic destruction frees the standalone VM
first, then arrays4/2/8/8, each in reverse element order. Real C++ members
supply these constructor/EH/vector-destructor operations; no copied bytes or
manual register shims are used.

Host startup acquires slot5 `front.anm` and stores its result at6D44. Failure
logs the native error and returns-1. It then calls the separately sourced
state loader41D3B0/334; nonzero status becomes-1. Only success allocates actual
24h chain records and registers update25, draw59 and overlay44. The factory
preserves the captured allocation across startup and failure cleanup, including
the native allocation-null flow. Its real callers include startup421CD0 and
40ED80. The global release captures the current pointer and frees that original
allocation; it does not clear a replacement published during member cleanup.

The current startup339 primary is complete cold exact with all15 fields. The
meaningful acquisition renderer member restores the ECX slot input; correcting
the actual plain AppendLog call restores the final logger operand. Native calls
211-byte464220 without writing hasError, not the distinct207-byte error logger
464300. Source and all fixed recipe bindings agree. The150-byte/seven-field
factory also passes the affected cold replay. See
[receiver and logger identity](ANIMATION_ACQUISITION_OWNER.md).

## Retained-file pointer correction

New precleanup evidence identifies host6CE4 as an animation-file pointer passed
to `MarkMenuFileAnimations`, correcting the earlier provisional counter label.
`SessionRetainedHostPrefixView::retainedFile` names this role; its offset/width
are unchanged. Existing retention129 remains exact after a cold rebuild and
complete comparison following the type change.
This pointer is distinct from the attached slot5 file at6D44 and raw data6D34.

Precleanup first captures the renderer and examines resource mask9. With no
bits set, it destroys renderer slot27 and deletes the allocation reloaded from
that captured slot. Otherwise it marks VMs referencing the retained file using
the captured renderer. It then captures child6D30, clears retainedFile, destroys
all eight child IDs and frees that captured child, clearing the child field.
Resource mask9 is read again after child deletion: without those bits, current
data6D34 is freed/cleared and cache4CE8A0 cleared; otherwise the data pointer is
published to that cache. A callback can therefore change the second decision
without retroactively changing the first.

Next, update-chain flag2 is cleared if present; IDs6C68/6C6C/6C78 are released
and cleared, ten words6C7C..6CA0 zeroed, and ten IDs6C40..6C64 visited. Each ID
uses a fresh renderer capture for its search, marks the VM and eligible related
nodes, then is cleared. Flags6D18 gain1C0 and state6CF4 is reset. The source's
captured-renderer helper may be rematerialized by the compiler with an extra
global load; complete468 size does not make that15-versus16-field owner exact.

## Full destruction and singleton timing

The host destructor calls actual precleanup, freshly removes update/draw/overlay
chains, and clears only updateChain. It releases/clears IDs6CA4/6CB0, then visits
the ten ID slots again. This second pass matters: chain deletion can publish
new IDs or replace the renderer after precleanup. Its lookup follows the target's
fresh second-list renderer read. The final file-marking pass instead captures
one renderer and file6D44 for both lists, preserving each next pointer before
marking. Finally4B43E4 is cleared before the23 automatic member destructions.
A member free can republish the global, and neither the rest of the destructor
nor global-release helper clears it again.

The complete775/742 candidate keeps the correct EH/member extents but selects
a private register for precleanup, different VM/ID loop registers and an outlined
cold lookup block. The source precleanup has only its genuine destructor caller
in the probe; retaining/removing an unnecessary diagnostic direct caller did not
resolve the private-ABI frontier. No fake stack/register declaration is added.

## References owner lifetime

The references owner now covers the completeC59Ch allocation and its recovered
4359A0 constructor: cold266/all10/full0, including complete EH/member/helper
closure. The historical PrefixView type spelling remains for lifetime mappings.
See [construction and member identities](SESSION_REFERENCES_CONSTRUCTION.md).
The distinct partial actor-table views keep their existing storage identity.

Actual VMs are at14/4C8, file10 and dataA2C. Destruction freshly removes both
chains, captures the renderer and clears4B4514 before the resource branch.
With resource bit1, it marks the file's VMs and publishes data to cache4CE8A8.
Otherwise it destroys slot7 using the captured slot, deletes the allocation
reloaded from that slot, clears it, conditionally frees/clears data and clears
the cache. Automatic secondary/primary VM destruction follows. Thus cache and
singleton replacements during VM frees survive. The global-release helper
frees its original captured owner and does not retest the global.

The /EHs context initially emitted extra member EH-state stores and430 bytes.
The /EHsc candidate removes those stores while retaining the native EH frame,
reducing the complete owner to417/415. The scoped replay with the complete
owning type remains417/native415/all32/full143 with2 extra. Slot-address handling and scheduling
remain nonexact. This is evidence about a compiler candidate, not recovered
original flags. The retained global-release28 owner has full zero-difference
comparison with fixed destructor/operator-delete bindings.

## Verification and remaining work

The dedicated real-CRT driver links actual host/references/retention, VM,
chain and document sources. Acquisition/state loading, unimplemented callbacks,
Win32 and allocator hooks are explicit fixtures. It checks failure/success
startup, priorities, constructor defaults being overwritten, all23 reverse VM
frees, late pointer/global publication, distinct precleanup resource decisions,
retained-file marking and both references data branches. The existing actual
session driver now uses both real destructors in place of old cleanup fixtures.
Both drivers pass with VC9 i386 and the real CRT. Neither test executes an anchor PE or proves original/reconstructed game
runtime equivalence.

Earlier attested reviews, full candidate comparisons and CRT logs were generated
under `.analysis/session-host-lifetimes/`; they were later removed under the
operator's artifact policy. Their named historical session/dispatcher/outer
results do not promise intact caches or current receipts. This complete-owner
change selects constructor, references destructor/release and actual session
teardown only. Unchanged helper/dispatcher/outer contexts are not replayed merely
for the expanded class declaration. Preserve source/recipe checkpoints and
findings in Git; discard complete generated families with their receipts after
terminal verification. The anchor images are never executed as games.
The state loader and all seven then-remaining cleanup services have since been
sourced in [state loading](SESSION_HOST_STATE.md), [actor files](SESSION_ACTOR_FILES.md),
[pool](SESSION_RETAINED_POOL.md) and [lower cleanup](SESSION_LOWER_CLEANUP.md).
The references startup435AE0 and factory436410 now have source and scoped
nonexact comparisons; see [startup contracts](SESSION_REFERENCES_INITIALIZATION.md). Original
compiler context and the nonexact destructor remain open. Its constructor is
now independently complete exact.

A bounded follow-up of state loader41D3B0/334 confirms that6CE4 receives slot27
from `AcquireAnimationDocument`, using filename pointer `4B452C+30`. It consumes
cache4CE8A0 into data6D34 when nonnull, otherwise copies the path selected by
`6 + 2*[4B0C90] + [4B0C94]` to existing workspace4D4F38 and calls actual
`LoadResourceFile`. Acquisition/load failure uses the same error. Success resets
timer6CC0 to frame-1, sets6D38/6D40 to-1 and copies4B0C44 to6CDC. This is a
concrete next source owner, not additional source or exact credit in this batch.

The subsequent [state-loading checkpoint](SESSION_HOST_STATE.md) now provides
that complete loader and its observed trace. The original compiler context
and references construction/startup, callbacks and native product linkage remain
open. The older pending-lower-service recommendations above are historical.
