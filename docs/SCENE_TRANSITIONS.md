# Scene transition owners — R03 C2

The six-word Stage consumer is corrected. Reconstruction now follows the
transition's lower drawing/timer/cleanup services, callbacks, initializer and
factory before actual Stage integration. Original nominal class, callback names,
authorship and production TU remain indeterminate.

## Bounded inventory extension

Five initializer-referenced callback entries had no analyzer function and were
absent from the provisional ledger. Canonical-byte recursive CFG recovery and
target-attested read-only explicit-span review establish these complete owners:

| Entry | Inclusive end | Bytes | Reachable instructions |
| --- | --- | ---: | ---: |
| 451ED0 | 451F2C | 93 | 34 |
| 4523E0 | 452461 | 130 | 45 |
| 4524C0 | 45253A | 123 | 41 |
| 452580 | 4525C9 | 74 | 21 |
| 4527F0 | 452958 | 361 | 124 |

Every byte is reachable code. There are no tables, internal alignment gaps,
escaping branches, overlapping existing owners or external interior references.
Following CC is excluded. Each entry has actual callback-address stores in
452A60's initializer; their locations agree between mapped analyzer references
and independent unaligned absolute-value scanning of every PE section.

Whole-text E8/E9 scanning finds no real outside call/branch into these spans.
Two apparent interior E9 candidates for 451ED0 occur inside the absolute address
operands of MOV instructions at 451E7D/451E89 in the already reviewed viewport
owner. They are not instruction starts. Native entry, adjacent code/padding,
complete reachable paths and every reference are reviewed together rather than
inferring boundaries from a RET pattern alone.

The analyzer project is unchanged: explicit-span queries use a read-only pseudo
decoder and do not create functions or alter listing bytes. New ledger current
names are UNANALYZED placeholders. Origin remains unknown/indeterminate: dedicated
timer/drawing behavior and game-state references do not prove original author,
class identity or library provenance. No source or exact rows are added by this
review.

The earlier C2 register incorrectly included 451F30 among missing inventory
entries. It already has a reviewed 499-byte row through 452122 and remains
unchanged. Its caller relationship is real, but it is an existing unsourced
provider. A separate three-byte sequence at 452130 is outside that owner; no
function or ownership claim is inferred from adjacency.

## Source dependency order

Existing lower providers are actual FlushRenderBatch, SetStageTimer,
AdvanceStageTimer, RandomNext32 and UnregisterChainElement. The native timer
begins at transition +30 in the 44-byte allocation. EndingAuxiliary and the
dialogue/session flag view are existing storage aliases; do not replace them
with a second guessed pause global.

Reconstruct the reviewed rectangle helper 451F30/499 and cleanup 452F00/166,
then their drawing/update and release callbacks. The rectangle helper captures
the initial batch only for its flush, constructs four 20-byte stack vertices,
performs its own temporary SDK state changes, invalidates the *current* renderer
after drawing and restores four stage settings. It is distinct from the R03
buffer-backed primitive rectangle owner.

Cleanup removes update and draw chains with actual lock/removal protocols;
release callback 452960/27 then deletes the allocation. The initializer/factory
must use these actual providers and all nine native mode destinations. Track
further transitive obligations explicitly; existing neighbor 452140/517 still
needs its own role/reference review. Scoped source integration, complete exact
codegen, native-product closure and runtime equivalence remain separate.

## Actual cleanup and auxiliary release

The 44-byte SceneTransitionView retains the observed chain, alpha/value and
embedded timer offsets. Its constructor clears the timer's lazy-init bit as
seen before the factory's full clear; no original nominal class is claimed.
The actual destructor and auxiliary release callback now have maintained source.

| Owner | Native bytes | Linked fields | Complete cold result |
| --- | ---: | ---: | --- |
| Destructor 452F00..452FA5 | 166 | 19 | Exact, zero differences |
| Release callback 452960..45297A | 27 | 2 | Exact, zero differences |

Cleanup samples update element and current manager before its first null test,
conditionally locks through the live runtime flag, removes through the actual
chain owner and rereads the flag before unlocking. It then independently reloads
the draw element and global manager for the second removal. It does not clear
the dying object's chain-pointer cells. No unconditional RAII unlock or extra
pointer reset is introduced.

The actual fastcall release callback deletes a nonnull context through this
destructor and real CRT delete, then returns native zero. Null context is accepted
by the delete expression. The cold producer includes actual chain removal and
dispatch plus genuine lifetime/auxiliary-installation operations. Native EAX
destructor receiver/RET and ECX callback receiver emerge naturally; no forced
register declaration or unused ABI argument is added.

Both complete primary-source PE/MAP/PDB contributions, current cold producer
provenance, every linked field and fixed local destination replay exactly.
Target-attested read-only review independently retains both complete boundaries,
zero external interior references and following padding. Origin remains
indeterminate. Only these two full results enter matches.csv.

The real-CRT driver uses actual insertion, removal, dispatch and Win32 critical
section zero. Both locking modes cover absent/update-only/draw-only/both chains,
unowned elements whose link/callback cells can be inspected, and the original
uncleared transition cells through raw storage after destruction. The live
auxiliary path returns code seven from the main callback, invokes actual release
under the dispatcher lock and removes/frees both owned elements and their owner.
Nested locking returns depth to zero, lists become empty and dispatch returns
one. No owned lifetime/chain provider is replaced or anchor executable run.

```bash
scripts/repo-python scripts/build-match-unit.py --unit destroy-scene-transition --unit release-scene-transition-callback
scripts/repo-python scripts/compare-linked-function.py --unit destroy-scene-transition
scripts/repo-python scripts/compare-linked-function.py --unit release-scene-transition-callback
scripts/repo-python scripts/test-scene-transition-lifetime.py
```

The rectangle helper and drawing/update callbacks remain next before the actual
initializer/factory/Stage source gate. Generated families are disposable; use
selected cold rebuilds after cleanup.

## Exact rectangle submission and five drawing callbacks

The complete lower rectangle owner and all five callers now have maintained
source using actual batch flush, callback installation and chain dispatch.

| Owner | Entry | Native bytes | Linked fields | Cold result |
| --- | --- | ---: | ---: | --- |
| Rectangle submission | 451F30 | 499 | 14 | Exact |
| Viewport/fullscreen callback | 452350 | 132 | 11 | Exact |
| Inset callback | 452470 | 74 | 5 | Exact |
| Fullscreen callback | 452540 | 64 | 3 | Exact |
| Second inset callback | 452580 | 74 | 5 | Exact |
| Alternate-color callback | 452680 | 81 | 5 | Exact |

Every result is the complete primary-source PE/MAP/PDB contribution with current
cold provenance, exhaustive fields, fixed local destinations and zero differing
bytes. Boundary/origin reviews remain separate and original authorship remains
indeterminate. No assembly, forced register declaration, copied target bytes,
padding or comparison change is used.

### Stack vertices, state and live cache selection

The rectangle helper flushes the initially selected global batch, then constructs
TL/TR/BL/BR 20-byte XYZ/RHW/color vertices. A natural three-float point temporary
and ordinary vector copies retain the native local/store sequence; no shared
CameraVector change is needed. Z is zero and RHW one. Negative coordinates,
transparent colors and packed high bits do not gain new culling/clamping gates.

Temporary alpha/color operations are **SELECTARG1**, with DIFFUSE in argument
one. Destination blend becomes INVSRCALPHA and FVF becomes 44h before a two-
primitive triangle strip. These are this helper's own state operations, distinct
from the buffer-backed primitive helpers' argument-two selection. Its first
full-size candidate had exactly two wrong SELECTARG2 immediates; strict byte
comparison identified both, and the independent native SDK sequence checks the
actual argument-one protocol.

After DrawPrimitiveUP, the current global renderer is selected once. Geometry,
sprite/texture and selected blend/cache cells are invalidated in native order.
Other neighboring cells, including texture-stage mode, remain unchanged. Four
SDK operations then restore MODULATE and TEXTURE argument one, reloading the
device for each call. Replacing the global again during restoration does not
redirect the earlier completed cache writes. No Z-write update, draw-call-count
increment or restoration of the caller's previous blend/FVF is invented.

### Callback dataflow and private interfaces

Fullscreen bounds are (0,0,640,480); inset bounds are (32,16,416,464). Default
color ORs alpha shifted by 24 with the complete value0 word. The alternate
callback instead masks value1 to its RGB bytes before ORing alpha. Unsigned
shifting preserves native low-byte/wrap behavior without signed-shift UB.

The viewport variant first flushes, stores viewport X then Y as zero, captures
the device, writes width/height 640/480 and calls SetViewport. MinZ/MaxZ remain
unchanged. Alpha/color are read afterward, so the viewport SDK input can mutate
the color seen by rectangle submission. Ordinary callbacks capture their color
before the helper's flush; later mutation does not recolor the submitted quad.
All callbacks return native one despite SDK E_FAIL results.

The first direct-call-only producer changed callback context to EAX. Its
complete results were equal-size nonexact owners, with alternate 82/81. The
final producer installs the actual callback addresses in real chain elements,
registers them with actual priority inputs and executes the actual draw chain.
This genuine address-use context naturally retains ECX callbacks, EBX color and
EDI rectangle inputs; alternate becomes complete 81-byte exact. Logical owner
declarations are unchanged. The viewport's X/Y stores also retain their observed
order; a reversed chained assignment is not treated as equivalent exact codegen.

### Source execution and remaining closure

The real-CRT driver uses actual submission, batch flush, lifecycle, registration,
removal and dispatch. Synthetic SDK inputs validate every vertex and state
argument, ignored failures, distinct global renderers/devices, post-draw cache
selection and replacement during restoration. Actual queued-batch flush proves
color capture before mutation; the viewport case proves its later color read.
All five callbacks also run through real registered draw chains with locking
disabled/enabled; SDK calls run outside the chain lock and final depth is zero.
No owned helper is replaced and no address-anchor PE is executed.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-scene-transition-rectangle --unit draw-scene-transition-viewport-callback --unit draw-scene-transition-inset-callback --unit draw-scene-transition-fullscreen-callback --unit draw-scene-transition-inset-secondary-callback --unit draw-scene-transition-alternate-callback
scripts/repo-python scripts/compare-linked-function.py --unit draw-scene-transition-rectangle
scripts/repo-python scripts/compare-linked-function.py --unit draw-scene-transition-viewport-callback
scripts/repo-python scripts/compare-linked-function.py --unit draw-scene-transition-inset-callback
scripts/repo-python scripts/compare-linked-function.py --unit draw-scene-transition-fullscreen-callback
scripts/repo-python scripts/compare-linked-function.py --unit draw-scene-transition-inset-secondary-callback
scripts/repo-python scripts/compare-linked-function.py --unit draw-scene-transition-alternate-callback
scripts/repo-python scripts/test-scene-transition-drawing.py
```

This drawing checkpoint supplies the update/creation follow-ups below. Actual
Stage integration, native product and runtime remain separate open gates.

## Actual update callbacks

All six reviewed update owners now have maintained source using actual
AdvanceStageTimer, SetStageTimer, RandomNext32 and chain/lifetime providers.
EndingAuxiliary, SecondaryDialogueSession and runtime camera two refer to their
existing storage; the session flags are read at +60h. Callback addresses escape
through actual installation, registration and dispatch. No owner ABI is changed.

| Callback | Native bytes | Candidate bytes | Linked fields | Cold result |
| --- | ---: | ---: | ---: | --- |
| Decreasing alpha 451ED0 | 93 | 93 | 4 | Exact |
| Increasing alpha 4523E0 | 130 | 130 | 5 | Exact |
| Pulse 4524C0 | 123 | 123 | 7 | Exact |
| Repeating alpha 4525D0 | 172 | 172 | 5 | Four bytes differ |
| Linear shake 4526E0 | 265 | 265 | 11 | Exact |
| Envelope shake 4527F0 | 361 | 354 | 14 | Frontier |

Every candidate has a complete public primary-source PDB contribution and
exhaustively decoded linked fields. Only four full zero-difference replays enter
the exact ledger. Increasing alpha initially differed at +6Bh: the bool pause
helper narrowed OR to CL,AL. Keeping the actual full-width session expression at
the callback restores native OR ECX,EAX and complete exact codegen. Repeating
alpha now uses a signed view of its mode-dependent cycle word; its complete
172-byte candidate differs at +89h/+8Bh/+8Ch/+8Eh in comparison/alpha-store
ordering. Envelope shake retains different gate/save/return layout at 354/361.
Unequal extents receive no prefix credit.

Decreasing/increasing alpha update alpha before their finish test, then advance
the actual timer. Increasing alpha allows two final frames and pauses only its
timer for session bits zero/two. Pulse ignores ending/session gates; its falling
phase finishes only after frame eight. It neither clamps alpha nor invents a
phase change when its rising duration expires.

Repeating alpha captures value1's high byte, uses unsigned floating conversion
with the native inline x87 truncation/control-word restore, clamps negative
alpha, decrements its cycle count and resets the timer before advancing another
cycle. Explicit double/int64 casts instead selected a different conversion and
were removed. Its ending/finished result is **zero**, not seven: the actual
update dispatcher removes the update element without invoking auxiliary release.
The owner and draw element survive. The source preserves this distinction.

Linear shake advances first, exits at duration without resetting offsets, then
rounds product, quotient and sum through float. Envelope shake requires a
session and clear gate bits, advances first and computes attack/hold/decay.
Each active shake consumes two actual RandomNext32 calls (four seed steps),
independently selecting zero, positive or negative magnitude for X and Y. Gated
and completed paths consume no random samples and retain prior offsets.

The real-CRT source examples pass alpha endpoints, paused alpha writes, pulse
phases, unsigned truncation under all four x87 rounding modes with control-word
restoration, cycle reset/finish, fixed RNG seed/offset goldens, negative amplitude,
a concrete three-round float example, envelope phases and gates. Real registered
chains distinguish zero-result removal from seven-result auxiliary self-deletion
with actual Win32 chain/RNG locks disabled and enabled. No owned provider is
replaced and no address-anchor executable is run. These examples are source
semantics, not an original/reconstructed game runtime comparison.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-scene-transition-decreasing-alpha --unit update-scene-transition-increasing-alpha --unit update-scene-transition-pulse --unit update-scene-transition-repeating-alpha --unit update-scene-transition-linear-shake --unit update-scene-transition-envelope-shake
scripts/repo-python scripts/compare-linked-function.py --unit update-scene-transition-decreasing-alpha
scripts/repo-python scripts/compare-linked-function.py --unit update-scene-transition-increasing-alpha
scripts/repo-python scripts/compare-linked-function.py --unit update-scene-transition-pulse
scripts/repo-python scripts/compare-linked-function.py --unit update-scene-transition-repeating-alpha
scripts/repo-python scripts/compare-linked-function.py --unit update-scene-transition-linear-shake
scripts/repo-python scripts/compare-linked-function.py --unit update-scene-transition-envelope-shake
scripts/repo-python scripts/test-scene-transition-update.py
```

The creation graph below uses these actual callbacks and chain providers.
Retain the two update frontiers for genuine caller/type/TU evidence. Actual
Stage integration and complete native exact/product/runtime gates remain open.

## Actual nine-mode creation graph

The six-word CreateStageTransition factory and stack-receiver initializer now
use actual chain construction/registration, all six update callbacks, all five
drawing callbacks, timer reset and auxiliary release. No owned fixture supplies
any edge in this graph. The factory constructs the timer member, clears the full
44h allocation, enables owner flag two and forwards all six words. Its complete
85-byte primary PE/MAP/PDB contribution and all three linked fields replay cold
with zero differences; only this owner enters the exact ledger.

The initializer's native extent is 1172 bytes: 1133 code bytes, three alignment
bytes and nine four-byte local switch destinations. Read-only analyzer body
membership covers code only; its nine apparent outside interior references are
from the owned trailing table, not independent entry points. Canonical table,
branch and padding review retains the ledger's full extent. The maintained
candidate is a complete 1172-byte primary contribution, with all 54 linked fields
exhaustively decoded, including the dispatch/table fields. Its case four/five
placement and constructor instruction scheduling still differ; two callback
field positions differ and the strict exhaustive-field guard rejects it.
Equal size, table masking and the exact factory grant no initializer credit.

The initial 1216-byte producer only called AddToUpdateChain with constant priority
fourteen. LTCG specialized that provider and omitted the native EBX priority
input, reusing EBX for shared flag immediates instead. A genuine independent
chain element/priority input to actual registration prevents that specialization:
the initializer returns to 1172 bytes with conditional EBX save and native priority
setup. This changes caller evidence, not owner ABI declarations. The updated
producer cold-replays the factory exact again; the initializer stays nonexact.

| Kind | Update | Drawing | Initial alpha |
| ---: | --- | --- | ---: |
| 0 | Decreasing alpha | Fullscreen with viewport | 0 |
| 1 | Linear shake | None | 0 |
| 2 | Increasing alpha | Inset | 0 |
| 3 | Decreasing alpha | Inset | 255 |
| 4 | Repeating alpha | Inset, alternate color | 0 |
| 5 | Increasing alpha | Fullscreen with viewport | 0 |
| 6 | Pulse | Fullscreen | 0 |
| 7 | Pulse | Inset secondary | 0 |
| 8 | Envelope shake | None | 0 |

Update priority is fourteen; draw priority is the sixth caller word, independently
of duration and the three mode-dependent values. New chain elements clear only
the constructor's observed flag bit, initialize callback/link cells and retain
unrelated uninitialized cells until their real assignments. Both owned/enabled
bits are set. Auxiliary release is installed only on update after registration.
Fields and timer are then assigned. Initializer does not clear an existing owner,
reset an already initialized timer's scale/other flags, or synthesize a fallback
for out-of-range modes. Allocation-failure paths remain their observed contract;
real-CRT examples do not inject allocation failures.

The source execution driver runs factory-created objects in all nine modes
through actual draw/update dispatch, then real cleanup. Synthetic SDK endpoints
validate full/inset vertices, colors and viewport updates outside the chain lock.
Both lock modes cover callback identity, ownership/enable bits, chain priorities,
all six forwarded words, clock initialization, actual RNG use and removal.
Zero-duration kind three finishes through auxiliary deletion of both chains;
kind four's zero return leaves owner/draw alive until explicit cleanup. A direct
initializer example preserves existing nondefault storage and initialized timer
scale/flags. No anchor-linked executable is run.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-scene-transition --unit create-stage-transition
scripts/repo-python scripts/compare-linked-function.py --unit initialize-scene-transition
scripts/repo-python scripts/compare-linked-function.py --unit create-stage-transition
scripts/repo-python scripts/test-scene-transition-creation.py
```

The reviewed sixteen-owner transition dependency graph now has actual source and
bounded execution examples. This scoped source gate is separate from the three
remaining native codegen frontiers, actual Stage integration and whole-product/
original-reconstructed runtime closure. Neighbor 452140 is not called by these
sixteen owners; its separate role remains unclaimed rather than inferred from
physical proximity. Next integrate the actual Stage script/VM/mesh/draw and
acquisition/lifetime graph, including this real creation path.


### Follow-up cold replay

After preserving the full-width session expression and signed cycle view, all
six update units were cold rebuilt together. Decreasing/increasing alpha, pulse
and linear shake replay exact with every linked field; repeating alpha retains
four byte differences and envelope shake remains 354/361. Actual update examples
still pass all x87 modes, phase/gate/RNG and chain lifetime checks. The creation
producer with independent registration input was also cold rebuilt; factory
remains exact and initializer's complete equal-size/field-position frontier is
recorded above. No historical header cohort was replayed.


## Actual Stage consumer integration

[Stage execution](STAGE_EXECUTION.md#actual-drawing-and-transition-integration)
now executes the actual six-word Stage transition branch through real factory,
registered callbacks, inset GPU submission, timer progression and auxiliary
cleanup in both lock modes. This extends the independent nine-mode examples to
the actual Stage consumer. It does not close the three transition codegen
frontiers or Stage acquisition/lifetime, native-product and runtime gates.
