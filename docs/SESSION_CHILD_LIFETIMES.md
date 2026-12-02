# Session child lifetimes

This batch replaces three lower boundaries of session cleanup `422290` with
maintained source: the distortion owner at `4B43CC`, the owner of 25 replay
slots at `4B4510`, and retention preparation through `4B43E4`. It also sources
their reviewed construction/registration/factory paths and retention's eight-ID
child. Source presence, origin, boundary review, exact codegen, product linkage
and original/reconstructed runtime equivalence remain separate claims.

The later [host lifetime review](SESSION_HOST_LIFETIMES.md) identifies6CE4 as
an animation-file pointer; the earlier provisional counter label is corrected.

## Reviewed complete owners

| Complete native owner | Bytes | Linked fields | Cold result |
| --- | ---: | ---: | --- |
| Distortion registration `40D880` | 229 | 7 | Exact |
| Distortion cleanup `40D9C0` | 215 | 24 | Nonexact, complete 215-byte candidate |
| Distortion factory `40DAA0` | 94 | 6 | Exact |
| Replay owner construction `431D00` | 104 | 2 | Exact |
| Replay owner registration `431D70` | 264 | 7 | Exact |
| Replay owner cleanup `431ED0` | 216 | 22 | Exact |
| Replay owner factory `431FB0` | 70 | 5 | Exact |
| Retention animation cleanup `41CD90` | 101 | 8 | Nonexact, complete 101-byte candidate |
| Retention preparation `41DBC0` | 129 | 8 | Exact |

Read-only target-attested Ghidra queries and full Capstone decoding cover all
owners, reachable instructions, returns, CC neighbors and external entries.
Origin remains unknown/indeterminate. Seven complete cold primary PE/MAP/PDB
contributions have zero differences with all 57 linked fields, totaling 1106
bytes. Equal sizes of the other two owners grant no exact credit. The complete
native extent sourced in this batch is 1422 bytes, not all exact bytes.

Both factories have a native caller in session startup `421CD0`: replay creation
at `4220FE` and distortion creation at `42216E`. These are real call-graph leads;
the startup body is not reconstructed by this work. The diagnostic probes are
independent source inputs, not invented production callers or runnable games.

## Distortion owner

`SessionDistortionGateStorageView` covers the observed C0h allocation. It keeps
an independent projection from `StageSceneObjects.hpp`'s earlier flag-only
view, preserving that header and its drawing consumers. Known fields are task
flags0, update/draw8/C, three animation ID words14/18/1C, timer24 and byte flags7C.
Remaining bytes are opaque; original names, class declaration and authorship
are not recovered.

Its inline constructor first constructs the timer, then clears the whole C0h,
sets task flag2 and publishes `4B43CC`. The factory preserves the allocation
across startup and cleanup/free on nonzero status; its allocation-null path
still reaches startup. No new null guard is invented. Registration allocates
actual 24h chain records, sets callbacks/context and flag `(flags & ~2) | 1`,
then registers update priority23 and draw priority10, storing each record only
after registration returns. The timer receives frame -1. Chain initialization
retains upper flag bits and the native failure-to-dereference behavior.

Cleanup calls the actual `ReleaseSecondaryAnimation` for each of the three IDs,
including zero, then clears the corresponding word. It removes update and draw
chains, taking fresh managers and independently testing the lock flag before
enter/leave. Finally it clears the global unconditionally, regardless of any
replacement published during nested work. The caller frees its captured owner.
The nonexact candidate schedules later ID loads ahead of preceding clears and
moves the first manager load relative to the update-pointer load. All 24 address
fields are inventoried; the canonical field-offset guard remains authoritative.

Callbacks `40E040` and `40E050` are declared genuine fastcall interfaces. Their
read-only 10-byte entry spans preserve EDI, move ECX into it, call respectively
`40DB40`/`40DEF0`, restore EDI and return. These callback/interpreter bodies remain
unreconstructed; no fake private-EDI declaration or manufactured callback return
is supplied. The prior function inventory omitted these entry spans, so their
labels/extents are not silently promoted to accepted functions.

## Replay owner and member construction

`SessionReplayOwnerView` covers the 2E0h factory allocation, distinct from the
other 2E0h `ReplaySessionView`. Task chains are at8/C, two actual timers at10/24,
and exactly 25 raw owned replay pointers at204..264. Two repeated D8h state
partitions at38/110 explain the constructor's paired pre-clear stores: zero
at relative0/8C/D4, one atD0 and 999 at8. Those partitions remain physical
hypotheses, without claiming original nominal types or buffer semantics.

After those automatic member initializations, the constructor clears the
entire owner, sets flag2 and publishes `4B4510`. The default state values are
therefore overwritten, just as the timer defaults are. These are real member
construction operations seen in the target, not padding or fabricated register
work. Registration creates update priority9 and draw priority61 records and
sets both timers to frame -1. The factory calls startup even after a null
allocation and preserves the captured allocation through its failure path.

The actual registered update callback432700/10 and dispatcher432040/171 now
have [independent complete exact source](REPLAY_PAUSE_MENU.md), with pause
entry432720/299 supplied as a nonexact member. Their selected context is separate
from the lifetime/registration recipes here. The added method declarations
preserve this2E0 layout and do not imply a historical cohort replay or integration
into these earlier producer results.

Cleanup freshly removes both chains, visits all 25 replay slots and deletes
each captured nonnull replay using the actual maintained C++ destructor. It
reads later slots when reached and does not zero the slot words. The final
`4B4510 = 0` is unconditional, unlike the nested replay singleton's conditional
clear. The enclosing session frees its captured allocation after this body.

The small /EHsc context initially selected an EAX receiver for nested replay
destruction and produced217/216. The established /EHs candidate restores the
native stack receiver, complete216 owner and all22 fields. Constructor104,
registration264 and factory70 remain exact under that controlled context.
Original exception flags and TU partition are still unknown. In the larger
integrated session producer, the same replay-owner body is assigned a stack
receiver instead of native EAX; distortion cleanup does recover its native EAX
receiver there. The integrated session remains1139/1135 with all116 candidate
fields source-bound. Independent exact216 is therefore not a whole-product ABI
closure claim. This follows
actual compiler/caller evidence and does not add fake ABI parameters.

## Retention preparation and its child

`SessionRetainedHostPrefixView` only names retained-file pointer6CE4, child6D30 and data6D34
through existing storage in `4B43E4`; it is not a full allocation claim. The
host is loaded without a null guard and captured across all nested callbacks.
A nonnull child has all eight ID words40..5C released and cleared, including
zero IDs, before its captured allocation is deleted and the host's child field
cleared. Its complete101-byte candidate uses different register/store scheduling;
all eight linked calls replay but operand differences remain, so no exact credit.

Resource bits0/3 are read after child cleanup/deletion. If neither is set,
preparation captures renderer slot27 at offset4B512C, calls actual document
destruction, deletes the allocation reloaded from that captured slot, and
clears the slot. A renderer-global replacement does not retarget this captured
slot. It then clears the captured host's retained-file pointer, frees the data pointer read
after document callbacks, clears it conditionally and again unconditionally.
With either resource bit set, document/retained-file/data survive; child cleanup
still occurs. Preparation never clears or follows a replacement host global.

## Context and verification

The linked contexts use the actual chain registration/removal, replay lifetime,
VM lookup/release and document destruction/marking bodies. The existing dynamic
chain-registration probe keeps genuine priority inputs: a fixed-priority-only
context incorrectly removed those inputs and shortened distortion startup to
217/229. Keeping actual dynamic inputs recovers native229. Defining the small
distortion constructor inline, as the factory's native extent indicates,
recovers factory94 rather than a separate-constructor-call candidate70.

`test-runtime-session-lifetime.py` now links these actual lower bodies into the
actual session/Stage/replay/master/VM/document/chain CRT program. Only remaining
services, recording, overlay allocation, queue submission, allocation/free hooks
and Win32 entry points use explicit bounded fixtures. No diagnostic anchor PE
is executed. Checks cover real registration order/priorities, constructor defaults
being cleared, captured allocations, global/later-slot replacement, selective
retention, eight ID releases, post-child resource flags, captured renderer-slot
replacement and late data selection/clearing.

Actual new providers are added to the session, dispatcher and outer-shutdown
producer recipes. Independently controlled exact helper and older owner recipes
retain their prior lower boundaries; they are not arbitrarily enlarged to a
new LTCG graph. Native product closure and original TU/link order remain open.
Final comparison covers all nine new complete owners and the three integrated
callers. Session remains1139/1135, dispatcher138/141 and outer439/431; all116/16/35
candidate fields are source-bound, with no exact caller credit. Every configured
artifact receipt is current, without missing or stale families. The expanded
real-CRT driver and lightweight checkout CI pass. Reproducible fixture binaries,
obsolete support objects and one-shot mutating scripts were removed after
retaining compact findings; all configured current comparison inputs remain.

Current cold comparisons, field inventories, receipt audit and passing source
logs remain under `.analysis/session-child-lifetimes/`. Keep current configured
families and receipts together; retain compact findings rather than producer
copies. The then-remaining nine lower boundaries are now sourced in the later
[host](SESSION_HOST_LIFETIMES.md), [actor-file](SESSION_ACTOR_FILES.md),
[pool](SESSION_RETAINED_POOL.md) and [lower-cleanup](SESSION_LOWER_CLEANUP.md)
checkpoints. Continue with callback bodies and original caller/TU context;
keep fixed callee bindings and native unguarded paths.
