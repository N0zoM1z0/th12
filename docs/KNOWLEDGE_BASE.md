# TH12 knowledge base

This is a historical reference for findings from successive producer contexts.
Start with [the handoff](RE_HANDOFF.md) and [the topic index](README.md). The
ledgers, recipes and [generated progress](PROGRESS.md) are authoritative.
"Next" and "current" in older sections describe that checkpoint, not an active
assignment. Raw reports and caches may be absent.

## Stack-slot order and LTCG-visible callees

VC9 RTM orders a function's frame slots independently of declaration order or
names: locals in first-reference order are stably sorted by size, then by
references per byte, and run through a middle-pivot quicksort on references
per byte, giving ascending stack offsets. Equal-weight groups larger than 32
therefore look shuffled. When only offsets differ, compare the set of locals,
their reference counts and sizes, not declarations.

A callee compiled without `/GL` hides its register use from LTCG and changes
spills and slot reuse in the caller. The empty trace sink at `00466EA0`
demonstrates this; see [the interpreter result](SCRIPT_INTERPRETER.md#restore-the-ltcg-trace-sink-and-the-four-reference-operand-slots).

## Retained item ending homing

Keep the four native calls to the real item ending transition; the worker
uses the private EAX input, and the standalone and in-graph transition both
match. State 7 shares the position address but separately samples the
controller for acceleration and range. The latter read must not collapse
into the timer read. See [the retained worker comparison](SECONDARY_ITEM_UPDATE.md#bind-the-four-ending-transitions-and-reload-the-collection-target)
for remaining field and frame gaps.

## Script dispatch and live trace operands

The generic interpreter loads the instruction for the time check, then
reloads it for ESI dispatch. The named-thread ID uses an unsigned word
index, and the format scan keeps the dispatch capture while each trace
argument selects its type from the live instruction. The paired source
changes recover the entry instruction layout and opcode 16 without
recombining the timed jump with ordinary advance. Equal extent is still
nonexact: see [the complete owner comparison](SCRIPT_INTERPRETER.md#separate-the-time-check-from-the-esi-dispatch-cursor).

## Session host drawing and display helpers

The priority-59 HUD and 2,191-byte priority-44 overlay are distinct workers.
The overlay now retains both renderer lookups for bonus alpha, live timer
frames and a checked best-time read, independent bar markers and the real
ASCII request queue. The live power-row offsets recover the three native
arithmetic constant roles. Both adapters (`0041F8E0` and `0041F8F0`) and the
queued number formatter (`00401610`) are exact. The two larger draw bodies remain
nonexact. See [host drawing](SESSION_HOST_DRAWING.md) for their contexts.

## Session host update and retained child

The complete priority-25 update at `0041E020` is exact (3,976 bytes), as is the
10-byte adapter `0041F8D0`. Each retired child slot loads the renderer for the
first list and again for the second; the settings are read within the selected
stage case.
The retained child executes its own `+18h` clock and the host advances the
separate `+4` clock on success. The child interpreter is now sourced across
all 28 cases in native order, including independent text overlay and plain
line cursors and the stage-6/7 completion branches. The selected retained
interpreter is 4,348/4,468 bytes with all 136 calls and 152 absolute roles.
Its native `0x48` frame and live operand reads do not make the whole owner
exact. See [the host and its retained interpreter](SESSION_HOST_UPDATE.md).

## Animation VM width capture and curve controls

The earlier count-only continuation preserved the independent 104/105
readers with a narrow payload copy. The [selected VM](ANIMATION_VM_EXECUTION.md#rejoin-the-width-store-without-merging-its-two-readers)
now also shares the width store: widening the raw capture in 104 and
selecting the captured float lane in 105 keeps both readers. Using the same
capture in both arms can fold one. Paired controls in
100 and captured position lanes in 48 retain the aggregate writes. The
56/59 raw default-vector copies recover six independent absolute reads, and
the captured comparison lanes keep the native narrow results. This
checkpoint was 13,312/12,992 with one missing call (the event timer) and the
`0xE4/0xD4` frame still open. Use ordinary-COFF angle services for the
closed-ribbon turn constant's public binding; the interpreter extent and
arithmetic do not change. Keep the event timer assignment out-of-line and
retain the separately identified inline assignments. The selected raw
component snapshot and secondary bitfields for opcodes 83/87/99 recover the
native `0xD4` frame. The cold worker is 13,192/12,992 with all 271 REL32 and
435 decoded fields, but register layout and fixed destinations still differ.
See [the selected checkpoint](ANIMATION_VM_EXECUTION.md#select-the-raw-offset-snapshot-and-secondary-flags).

The later [opcode 67 checkpoint](ANIMATION_VM_EXECUTION.md#publish-opcode-67-through-the-native-generated-mode-field)
retains the five-bit generated mode as a projection of VM+47Ch. The raw
operand updates the physical word before the mode-10 test reloads it;
only mode 10 calls the generated creator. Cold 13,092/12,992 retains all
435 roles, but the private call registers and CCh/D4h frame still differ.
The position-rounding control attains D4h at worse full-owner layout and is
not selected. [Blend and additive-offset writes](ANIMATION_VM_EXECUTION.md#update-blend-and-additive-offset-bits-in-place)
likewise use the modes' physical lanes with raw operands. They restore the
memory XOR in both arms without changing other dispatch intervals. Whole
extent or frame agreement alone can hide lost resolver or RNG call sites.
[Five float predicates](ANIMATION_VM_EXECUTION.md#compare-the-two-rounded-lanes-without-an-x87-exchange)
now compare from the right-hand lane without changing either resolver's
execution order. This removes five x87 exchanges while keeping the two
binary32 stores. Mixed reference masks and independent RNG stream fixtures
check rounding and consumption order.

## Scene VM publication

Ordered owner/next/previous stores, a live front successor read, and an
independent registry-ID wrap check preserve all four publishers in the
actual title caller graph. Both 123-byte append and both 118-byte front
owners cold-replay exactly with one renderer field each. The title graph
recovers EBX VM and EAX result; other actual callers can specialize the
private ABI differently. See [scene factory and publishers](SCENE_ANIMATION_FACTORY.md#match-all-four-publishers-in-the-actual-title-graph).
Adding the actual animation interpreter and related-child creator to the
[dispatcher diagnostic graph](ACTOR_DISPATCHER.md#test-the-actual-related-creator-and-both-release-continuations)
keeps that graph's stacked VM input and release-field deficit. The missing
second release is separate from the publisher ABI; a native-size back arm
alone can conceal a folded front publication.

## Dispatcher literals and mixed switch tail

In the actual secondary actor dispatcher graph, private line-boundary
constants swallowed six dispatcher operand bindings (192.0 and float-rounded
pi). Direct boundary literals retain the public `__real` operands without
changing the 17,640-byte dispatch extent or losing any of its 486 calls.
The 356-byte selector followed by two difficulty tables is now verified as
data by the linked Oracle; all selector bytes and fixed destinations still
participate in comparison. See [the dispatcher](ACTOR_DISPATCHER.md#rebind-shared-floating-constants-without-changing-dispatcher-code).

## Title main-menu repeat and clamp ordering

Read the two directional repeats independently after their pressed tests.
Normal/practice difficulty clamping writes the actor difficulty before
selection, then writes the captured value again after selection. The
[actual title creation graph](TITLE_SCENE_LIFETIME.md#main-menu-repeat-reads-and-difficulty-publication)
now retains every native field role at 5,204/5,092 bytes; matching roles do
not establish matching offsets or bytes. [Opening creation](TITLE_SCENE_LIFETIME.md#read-the-two-opening-ids-from-their-result-objects)
loads both results from their stack homes; the second home and private ABI
are still open in the maintained graph. [Joining the inlined registry walks at
the node](TITLE_SCENE_LIFETIME.md#join-the-inlined-main-menu-registry-walks-at-the-found-node)
brings the opening interval within seven bytes and the full owner to
5,016/5,092, retaining all linked roles. [Ordered practice/Extra stores](TITLE_SCENE_LIFETIME.md#restore-the-practice-and-extra-selection-publication-order)
subsequently bring the cold opening within one byte and the complete
owner to 5,044/5,092, still with all 156 roles. The [cancel-row clamp and
actual normal-COFF selector](TITLE_SCENE_LIFETIME.md#restore-the-cancel-row-branch-and-the-selection-call-boundary)
retain that extent while recovering the count/decrement sequence and EDI
across the delayed difficulty call. The EDI preservation depends on the
caller seeing the native call boundary, even though both selector builds
match the same 33 bytes. [The title slot helper](TITLE_SCENE_LIFETIME.md#match-the-slot-helper-through-the-actual-factory-body)
is now cold-exact at 37 bytes through the actual file-member creator;
that does not make the creator body or title handler exact.

## Primary animation alpha setup

Actual ANM callers preserve the stack mode and both byte endpoints for
`004599B0`. A scoped size preference recovers the ordered prefix; publish
the final previous-frame reset as a store, not a read-modify-write. The
complete 132-byte primary alpha setup is exact with its scale field.
The 60/107 scale pair callers separately capture Y then X before duration.
The 13,300-byte checkpoint preceding the event timer split still lacked that
call.
See [tween setup](ANIMATION_VM_TWEEN_SETUP.md#match-primary-alpha-through-the-actual-interpreter).

## Animation VM float argument reader

The [float reader](ANIMATION_VM_ARGUMENTS.md) is cold exact at 568 bytes and
all 48 fields in both the actual interpreter/factory graph and the independent
caller graph. A shared float-result return retains the RNG store/reloads. The
signed-range branch selects the RNG after loading float pi, and the VC9 x87
unsigned-to-float idiom retains the full word in ST0 with the native float
`2^32` correction. The interpreter's full owner remains nonexact. In the [large VM body](ANIMATION_VM_EXECUTION.md#scalar-stores-and-captured-instruction-advance),
advancing the captured instruction after sprite binding and inherited-child
writes retains two previously folded calls. The native scalar math stores
share only the observed continuations. The selected cold 13,380/12,992 owner
has 269/271 direct calls; its frame and private ABI still differ.

## Last actor-dispatch package

The [actor perspective-camera selector](ACTOR_INSTRUCTIONS.md) is cold exact
at 62 bytes and one field. Linking a real flush caller with an independent
renderer (`SceneAnimationWorldState.cpp`) prevents the global-only flush
specialization and restores ESI runtime, EBX index and EDI camera. The actual
dispatcher still specializes its sole constant-input call; exactness in the
standalone caller graph does not close that projection path.

[Positioned script binding](SCENE_ANIMATION_FACTORY.md) is cold exact at
228 bytes and five native fields. Capture one script pointer after reset for
both instruction fields. The actual general factory caller and normal-COFF
surface capture retain the private position binder ABI without changing the
ordinary binder's public stack contract. The real interpreter fixture covers
reset-before-copy for aliased XYZ and both failure clears.

[Secondary damage](SECONDARY_DAMAGE.md) now preserves all three native
animation replacement calls. Ordinary and gate-closed type 3 use `hitScript+5`;
gate-open type 3 uses `+6` and only then adds the signed third of damage.
Forward 256/128 record cursors keep shot EDI at `+0x18`, with a live height
reload for the beam's second Y rounding. The selected 1,375/1,438 cold owner
has all 23 native roles, including the four slot-relative overlap comparisons.
Both area rectangle paths finish X before evaluating Y. The related 35-byte
position translator is strictly exact with an input-first C++ interface;
the damage owner still fails full extent.

The [actor state updater](ACTOR_STATE_UPDATE.md) snapshots the mesh reset
position and reloads live XYZ for the displacement center after reset. On an
empty row, it skips the radius-square calculation. The cold graph now shares
native center, radius and denominator stack homes in that region; the full
4,783/4,773 owner still fails strict extent. Direct probe removal did not
recover the native hidden tween-result registers.

The [actor dispatcher](ACTOR_DISPATCHER.md) captures the shared relative
creation name from the entry instruction. This restores the native backward
edge from 260, after its flag-18 write, into the single 256/280 creator tail.
An explicit source label put the shared call at the wrong end. Selected cold
17,612/17,740 preserves all 143 ordered classes. The only direct-call role
discrepancies now occur in 263; the full body still fails strict extent.

[Line laser initialization](LASER_LINE_INITIALIZATION.md) at `0x004287C0`
reads the signed descriptor pair from the copied settings before state
publication, then reloads the live variant before the second script bind.
Keep the VM flag writes separate and reuse the captured float length, speed
and angle. The selected cold 758/758 owner has all 16 native field roles, but
four are shifted, so strict replay rejects it. The surface-capture caller
restores the ordinary binder's public stack inputs. The preserving binder
still stacks the file argument in the initializer graph, unlike its dedicated
exact unit. The qualified CRT fixture covers both event-2 paths without using
the anchored PE.

## Earlier runtime-session checkpoints

The omitted422280/5 RuntimeSessionWorkerEntry now has an independently reviewed
boundary/indeterminate origin and complete cold normal-COFF exact source, all1
relocation fixed to actual outer421CD0. Whole-PE raw pointers find only430532/
430540 entry fields and no interior references; mapped read-only spans, fixed
branch scans and687 neighboring instructions support the complete extent.
The actual launcher430500/134/all18 also replays complete cold exact in one
four-TU Stop/entry context. All14 four-TU CRT protocols pass with real critical
section6 and old-handle wait/close; CRT creation is an explicit observation
boundary. Preserve Stop before entry/active/stop publication, handle publication
after beginthreadex, thread ID retention on failure, fresh flags and no rollback
or lock guard. The entry has no observed input and plain tail transfer; do not
invent a thread parameter. [Complete source and review](RUNTIME_SESSION_WORKER.md).
Outer421CD0 now has complete nonexact source in `src/RuntimeSessionStart.cpp`;
see [its current checkpoint](RUNTIME_SESSION_START_REVIEW.md). The product
remains nonrunnable.

4385B0/1968 now has complete ordinary RefreshSecondaryReferenceEmitters source;
it is the recurring refresh service, not435AE0 reference allocation initialization.
All33 six-TU real-CRT protocols pass. Preserve entry-captured selector row and
signed power/step level, the full-power auxiliary rebuild before cached-level
equality, fresh later selection/data/file reads, both128-quantized offset sets,
retained notification IDs and final cache/refresh publication after callbacks.
The selected14-TU actual-provider graph gives primary1764/all60 versus native
1968/all65, full1721 differing/missing bytes including204 missing. Strict size
rejection; no exact credit. General creation tail-folds six native calls to one
and private layer/position inputs differ. Actual normal-COFF suspension caller
preserves stack/RET4; normal AngleMath retains fresh cache reads. Initial external
release1556 and inline1772/all59/full1881 are retained controls, not selected
acceptance. [Full contract and codegen frontier](REFERENCE_EMITTER_REFRESH.md).
Outer421CD0 and its worker-entry context are now sourced separately; the entry
is exact while the outer owner remains a codegen frontier.

4534 initializer 449FA0/314/all10 and factory 44A230/90/all6 now replay complete
cold exact in one eight-TU actual registration/removal/animation context. The
6Ch allocation contains a real timer at 10; its member flags clear precedes the
whole-owner clear, stateFlags mask 2 and singleton publication. Update/draw/
auxiliary register at 19/60/22 with owner pointers published afterward. Only
then does timer.SetFrame(-1) run, retaining initialized scale pointers. Native
initialization completes with 0, but ordinary source/context naturally retains
the factory's complete nonzero cleanup branch; no artificial failure or ABI
input was needed. All26 seven-TU CRT cases pass with actual animation cleanup,
both timer-scale states, all allocation prefixes and chain locking paths.
The update callback `0x0044A860` was missing from this creation checkpoint,
but is now independently sourced and cold exact at seven bytes; see
[the ending update](SECONDARY_ENDING_SPAWN.md). The `0x0044A870` and `0x0044A880`
draw callbacks have reviewed boundaries and [nonexact source](SESSION_OWNER_4534_CREATION.md).
[Source, contracts and selected commands](SESSION_OWNER_4534_CREATION.md).
The recurring refresh4385B0 (distinct from allocation initializer435AE0) and
outer startup421CD0 now both have complete nonexact source.

44F4 initializer 427FD0/250/all11 and factory 4281C0/106/all7 now replay
complete cold exact in one 36-TU actual-provider context. The 490h allocation
contains a real LaserDataInf sentinel at 10; its member constructor runs before
the whole allocation is cleared, including the new vtable and timers. Serial
becomes 10000h and the singleton is published before initialization, without
setting stateFlags mask 2. Slot 6 / bullet.anm acquisition stores file488 before
its null check and logs through ordinary AppendLog at the distinct 49F6A8 error.
Update/draw priorities are 20/29; owner pointers follow registration, and tail464
becomes the sentinel only after both registrations. Actual member construction,
initialization and cleanup bindings survive the complete comparison. All 32
eight-TU CRT protocols pass, including chain and logger critical sections.
The callbacks `0x004283D0` and `0x00428430` and draw helper `0x004283A0` now
have reviewed [nonexact source](SECONDARY_EFFECTS.md), not inventory gaps.
[Source, contracts and selected commands](SESSION_OWNER_44F4_CREATION.md).

43D4 initialization40F940/238/all11, creation40FB00/95/all5 and both registered
callbacks40FBC0/6/all0 and40FBD0/6/all0 now replay complete cold exact. The two
omitted callback extents have independent reviewed boundaries/indeterminate
origins. One33-TU primary producer binds actual ANM/resource acquisition,
ordinary logging, registration and193-byte cleanup. The initial constant-only
registration graph elided priorities and emitted231/native238/full168; real
independent priorities restore238 with29 differences. Callback/context-before-
flags source order closes the complete body without fake inputs or padding.
All39 seven-TU real-CRT cases pass with actual logger, lists, invalidation and
cleanup, both critical-section paths, replacement globals and exception prefixes.
Runtime ICF initially folded the equal callbacks; /OPT:NOICF retains distinct
native identities. Keep the slot6 cached acquisition, distinct49F8B8 ordinary
log error without setting hasError, constructor singleton publication and
post-registration chain publication. Failure invokes actual cleanup, which
clears the singleton unconditionally even after replacement. The24h allocation's
tail includes the retained-effect list-head prefix18/1C/20, not frame padding.
[Complete source, controls and selected commands](SESSION_OWNER_43D4_CREATION.md).
The subsequent44F4 checkpoint is above; outer421CD0 and recurring refresh
4385B0/1968 now have separate complete nonexact source checkpoints.

Outer startup421CD0/1452 has complete source and a native branch/dependency
review, with a retained codegen frontier. Its formerly omitted draw
callback422BE0/43/all1, loading finish
4306C0/93/all11 and cancellation430840/92/all11 now replay complete cold exact
with actual event/lookup providers. The draw callback's independent boundary/
indeterminate origin are added. All30 two-TU CRT cases pass. Both loading paths
read each current animation ID before its call, clear IDs/state only after all
three return, and clear the separate4CE8A4 gate even for inactive states.
Draw tests context mask4h and clears captured rendererA4/A8/A0/AC when allowed.
Replay stage reuse43C730/396 now has complete source and a selected32-TU actual
queue/interpreter comparison380/all32 versus native396/all35, full326 differing/
missing bytes. Three stage fields are folded; no exact credit. All31 three-TU
CRT cases pass. It clears only queue values/count/phase, retains reset/lastMatch
until Push and restores extendIndex **before** all three Push calls; callback
changes survive. [Complete dependency contracts](SESSION_START_DEPENDENCIES.md).
The [outer review](RUNTIME_SESSION_START_REVIEW.md) distinguishes renderer wait
from sound-command wait4D14D4=queue+1FEC, whole runtime564 from resource2, float
rounding in settings38, captured notify VM from fresh execute VM, and failure
without rollback. Recurring refresh4385B0/1968 is now sourced separately.
Wrapper422280/5 is independently reviewed and exact; its tail reaches421CD0 and
fields430532/430540 publish it. These results do not close the outer codegen
frontier or the native product.

Startup43AE80/1487 and its actual factory43B600/199 now have complete ordinary
source. The factory replays complete cold exact, all11 fields including EH,
actual cursor constructors/destructor and Start binding. A selected60-TU graph
with actual reader/input/interpreter/chain/ASCII providers yields Start1414/
all83 versus native1487/all85, full1402 differing/missing bytes, nonexact. The
candidate folds two native stage references and changes the allocator's private
owner input; no fabricated register declaration or volatile stage was added.
All41 four-TU real-CRT cases pass: full successful allocations and replay state,
publication prefixes, actual queue rotation, signed/inverted clamps, fresh
stage after allocation/registration/queue execution, singleton replacement,
reader failures, every allocation/registration exception and factory ownership.
Its actual outer caller is421CD0/1452 at4220AA; the complete review is retained
in [outer startup](RUNTIME_SESSION_START_REVIEW.md).
[Full source, native comparison and runtime scope](REPLAY_STARTUP.md).
Native queue422E80 consumes ESI/EDI with RET and snapshot423250 consumes ESI
with RET; prior ECX/stack calling-convention annotations confused source syntax
with native LTCG inputs and are corrected. Existing byte-comparison evidence
is unchanged. [Dependency contracts](REPLAY_STARTUP_DEPENDENCIES.md).

Replay auxiliary update43C530/59/all2, draw callback43C570/26/all2 and FPS
drawing43BB20/188/all9 now replay complete cold exact in one three-TU producer
with actual AsciiTextQueue. The two previously omitted callback boundaries are
independently reviewed with indeterminate origins. Preserve signed frame%6,
current-input200 and the callback-only runtime flag4 gate. Drawing handles mode0
explicitly before mode1, compares the byte FPS via floating30/50 thresholds,
formats `%3d` at383/450/0 and resets the freshly loaded global ASCII receiver
after the call. A merged empty switch emitted180/native188; a direct-only
callback probe permitted private EAX and65/native59. Actual callback publication
and a shared predicate restore the59-byte owner without fake ABI declarations.
All39 formatter-fixture and38 actual-queue CRT cases pass, including capacity,
root replacement, throwing prefixes, thresholds and signed extrema.
[Complete review, controls and commands](REPLAY_PRESENTATION.md).

Startup43AE80/1487 has a complete native review and now has source above.
Its settings snapshot423250/137 now replays complete cold exact, all6 linked
fields. Preserve the single DWORD00=120001h, dependent thresholds16/18, full18
byte binding memcpy and void initializer contract; an equal-size implicit-copy
control retained105 differences. Actual queue422E80 and rotation421A60 also
have source and selected primary comparisons, with independent nonexact status.
All31 three-TU CRT protocol cases pass, including callbacks/exceptions, fresh
queue reload, captured host versus replaced global, signed cursor and complete
snapshot/guard bytes. [Dependencies and comparison scope](REPLAY_STARTUP_DEPENDENCIES.md).
The [startup review](REPLAY_STARTUP_REVIEW.md) retains publication before clear/
read, payload member construction before whole-body zero, ordered signed power
clamps, three calls to the same value queue, stage reload afterward, and chain
publication after registration. Registered auxiliary/draw callbacks43C530/59
and43C570/26 plus draw43BB20/188 are now complete cold exact above.

The canonical dispatcher/callback now share a72-TU actual-band producer.
Complete cold171/all17/27-map and10/all1 replay zero with all three actual
state bands, pause entry, chain-flag query and timers. These strengthen two
existing exact entries without adding exact credit. All15 fourteen-TU CRT
scenarios/38 updates and the extracted final-band111-case fixture pass. Actual
bands cross21->14, preserve same-update dispatch boundaries and skip both timer
calls after a handler exception. Restored scale0.5 is consumed by both actual
timer calls after pause/exit callbacks. Query follows session+8 to flags+4;
session flags60 bit2 is insufficient when the chain is null or lacks bit2.
Support first3412 is diagnostic only; its prior primary3384/native3428 ledger
is unchanged. [Expanded ownership and runtime scope](REPLAY_MENU_ALL_BANDS.md).
Startup43AE80/1487 and its remaining dependencies are reviewed above.

Modes20..26 at434900 now have complete source. Selected65-TU primary3192/all162
versus native3240/all162 retains2900 differing/missing bytes, nonexact. All111
eight-TU real-CRT protocol cases pass. Preserve completed-gated scripts74/75 in
resource mode21, failure script6F/count3/**mode14**, mode22's slot choice1 and
cancel choice0, mode25's fixed script74, and mode26's fresh selection dispatch.
Choice2 uses signed stage>=7 for asset row7/stage7/next7 before direct runtime10;
guarded choices0/1 retain SetNextRuntimeMode(4). Both signed extrema and flag2000
routes are covered. All three bands now have source and the dispatcher now
binds their actual definitions above; each handler remains independently nonexact.
[Final-band source/native contract and selected commands](REPLAY_PAUSE_FINAL.md).

Modes12..19 at433BB0 now have complete source. The selected65-TU actual-provider
primary contribution3248/all165 versus native3284/all165 retains2649 differing/
missing bytes across both full extents, nonexact. All104 eight-TU real-CRT
protocol cases pass. Keep mode14's confirm followed by independent cancel,
mode16's inline delete/clear and prefix failures, mode17's save flag0/return16,
mode18's alternate confirm/cancel and score-name destinations, and mode19's
post-exit mode27 plus fresh selection/completed dispatch. All four character-
table references are indexed absolute displacements and require binding even
when Capstone represents the index register as an operand base. Both native
switch tables are retained; no size observation grants exact credit.
[Complete source/native contract and selected commands](REPLAY_PAUSE_MIDDLE.md).

Animation exit helper4339C0 is complete cold exact101/all4 in its primary-source
PE/MAP/PDB context with actual event/lookup providers. Natural stdcall source
recovers native ESI receiver, inline SceneVmTimer SetFrame(-1), BX event1 and
RET0. All6 four-TU actual event/lookup CRT cases pass. Publish mode19/reset timer
before either callback, read the second ID and final saved scale freshly, and
retain callback mutations or exception prefixes without rollback.
[Detailed contract and selected commands](REPLAY_MENU_EXIT.md).

Score/name initializer433A30 now has complete source with actual insertion and
selection providers. Cold380/native380/all17 retains2 bytes at74/77 (LEA/push
ECX versus EAX), nonexact. Twelve actual insertion/CRT cases compare the complete
menu/workspace and six separate boundary cases check post-call mutation and
exception effects. Stage7 completion publishes8 before insertion; the second
condition still tests fresh stage==7, so normal calls retain8. Select second0
before count91, reload the last-name workspace afterward, retain exclusions,
and publish1F8 only after the successful/failed path completes.
[Detailed contract and selected commands](REPLAY_MENU_SCORE.md).

The first menu's actual file services now form a53-TU native context. Complete
3384/native3428/all171 native/all164 candidate/full2969 remains nonexact; supplying
save/load/read bodies does not close it. Six25-TU real-CRT menu/file/codec cases
pass with actual compression, both transforms, Windows file access, reader,
decompression and replay lifetime, including repeat save,900-record rollover and
25-slot load. Data-only fixture labels bind root to node8192.right and dictionary
to nodes+18010; PE/MAP plus runtime checks precede codec use. Production storage
ownership remains open. [Integrated proof and scope](REPLAY_MENU_FILES.md).
No support-function size observation grants exact credit or refreshes its ledger.
All state bands and the actual dispatcher graph now have evidence above;
do not replay this unchanged first-band context.

Replay slot save43BC10/1856 now has complete source. Final22-TU candidate1855/
all93/native1856/all93/full1390 remains strict size rejection; no exact credit.
All10 three-TU CRT save serialization, USER alignment/summary, repeat/finish and
open-failure examples pass. Keep captured replay owner, saved-bit-gated terminator/
counters, all records then all samples per stage, first-stage0 sentinel behavior,
two float roundings of timing24/2C, inverse transform order, fresh handle/lock
checks and both USER blocks even after file failure. Final saved bit/return0 do
not imply successful writes. [Contracts and commands](REPLAY_MENU_SLOT_SAVE.md).
The actual file services and all state bands now have source above; startup
remains unsourced, and codegen/runtime/product gates remain separate.

Replay slot reader43C350 now has complete source. Final20-TU cold441/all18/full6
differs only in allocation/header-reload register choices192/194/201/213/236/239;
strict comparison rejects it. Separate signature/version checks recover the native
blocks; combined-guard441/full46 is excluded. All14 two-TU real-CRT examples pass.
Disk uses `replay/%s` and validates24h signature/version, while resource mode uses
the original filename and skips validation. Preserve two transform passes, fresh
header sizes, ignored decompressor result, count>=8 selecting6, count7 selecting7,
three cursor writes per signed stage index and fresh final resource cleanup flag.
See [reader contracts and commands](REPLAY_MENU_SLOT_READ.md). Actual save1856
now has source above; startup1487 remains unsourced. No historical provider cohort replay.

Replay slot load factory43B6F0/198/all10 is complete cold exact in its five-TU
context, including EH49760B and actual cursor/replay lifetime providers. Preserve
full2E0h zeroing after eight cursor constructors, mode2 before reader, same-pointer
success, every-nonzero-result deletion, no singleton publication, and no deletion
guard around a throwing reader. All8 four-TU real-CRT allocation/ownership/result/
exception examples pass. [Contracts and commands](REPLAY_MENU_SLOT_LOAD.md).
Actual reader43C350 and save43BC10 now have source above. Menu and lifetime
historical cohorts were not replayed for this independent source/recipe.

First replay state handler4329A0 now has complete source for modes1..10,11/default
no-op. Final22-TU candidate3384/native3428/all171 native/all164 candidate fields/
full2966 remains strict size rejection. All68 eight-TU real-CRT mode/input/
selection/slot/name/reload/exception examples pass. Keep simultaneous checks,
transient mode14, per-slot prefix writes, captured replay payload-pointer cell
across time64, fresh selected slot after save, captured index before load and
fresh last-name workspace after timer reset. Actual slot deletion43B7C0/18/all2
is independently complete cold exact. See [contracts and commands](REPLAY_PAUSE_STATES.md).
Actual handler context leaves script lookup73/75 and selection push63/61 open;
slot reader441/save1856 and both later bands now have source above.

Pause restoration432960/59/all7 is complete cold exact, with actual normal-COFF
sound resume and queue/music providers. Clear current session flag10, resume
effects, enqueue opcode7/value0/`UnPause`, then restore captured receiver2D8/200
to time scale/loading. Script lookup462060 now has source: root-inclusive draw
node10 traversal, signed script3EA/-1 wildcard, valid-ID exhaustion returns0.
Missing root clears the input ID then dereferences null+10; do not invent a guard.
Final73/native75/all2/full8 differs only in success return scheduling67..74;
ordinary wrapper-copy control is excluded. All18 four-TU CRT examples pass.
The complete4329A0 switch accepts1..10, with11 default; its later source is above.
See [dependency contracts and commands](REPLAY_MENU_DEPENDENCIES.md).

Replay dispatcher432040/171/all17 and registered callback432700/10/all1 are
complete cold exact. Dispatcher includes128 code bytes,16 destination bytes and
all27 byte-map entries, with fixed local targets. Actual modes are0,1..11,
12..19,20..26, then default; do not infer equal-sized bands. Pause entry432720/
299 now has complete source but remains299/all19/full27, offset231 sound14 LEA
selection and final snapshot scheduling262..295. All52 six-TU CRT gate/map/
receiver/reload/timer/exception cases pass. See [contracts and commands](REPLAY_PAUSE_MENU.md).
The actual19-TU graph preserves capture103/query27 while factory176/full11,
preparation99/101/full92, end-menu259/full20, timer83/full12 and sound134/135/
full114 remain unchanged. This actual caller alone does not resolve those prior
frontiers. The two unused method declarations leave the old lifetime layout
unchanged; no historical cohort replay. First band4329A0 and second band433BB0
and final band434900 now have source above. Their actual caller graph is bound
above; startup43AE80/1487 remains the next concrete source obligation.

Render capture request4356D0/103/all0 is complete cold exact in its first and
final selected three-TU images. Four28h packets begin the existing renderer;
the first signed-negative texture word is available, null is occupied, source
words are32/16/384/448 and both success/exhaustion return0. Preparation435750/
101 now has source but remains99/native101/all7/full92, missing native EBP save/
restore with different texture-index scheduling. Explicit index capture and an
independent lookup probe leave that result unchanged. Actual lookup79/all0 still
agrees; all14 real-CRT slot/rectangle/truncation/FPU-control/alias protocols pass.
See [capture contracts and selected commands](REPLAY_MENU_CAPTURE.md). The14-TU
end-menu recipe still has a fixed preparation boundary; no integration is claimed
for its historical result. Actual caller432720/299 now has source above. Adjacent getter
435740/10 remains an unaccepted entry hypothesis, not padding or exact credit.

Replay end menu432850/259 and its dedicated animation factory4357C0/176 now
have complete ordinary source. Final selected14-TU cold menu259/all17/full20
remains strict field-layout rejection at222..254, final snapshot scheduling.
Actual normal-COFF BindScript restores native EDI file/RET8 and ECX/two-stack-word
binding; ordinary construction from the published ID's value restores the native
return copy. Factory176/all11/full11 then differs only in0Ch/10h frame allocation
and its stack offsets. Both remain nonexact; no inert frame word or fake ABI.
All8 seven-TU real-CRT captured-owner/timer/file/animation/command/reload/lock cases
pass with the final source. See [contracts and controls](REPLAY_END_MENU.md).
Two file sources are distinct: Main+588 for script4B, fresh owner43E4+6D44 for68;
the latter is saved at captured menu2DC. Preserve ID publication before prepare/
event, old owner after callbacks, then fresh time-scale/loading snapshots. Actual
event102, lookup79, sound stop77 and enqueue151 still agree in this image; reader
391/395 and callback5/8 remain unchanged despite actual menu source. General
factory and ordinary file-member controls do not restore the frame by themselves.
PrepareReplayMenuAnimation435750/101 and its4356D0 request provider now have
source above; startup43AE80/1487 and independent host/emitter closures remain open.

Replay playback43B950/395 and callback43C520/8 now have complete ordinary source.
Selected two-TU cold reader391/native395/all19/full367 and callback5/8/all1/full7
remain rejected: ECX stack reservation, EDI placement and returns are open.
All18 real-CRT pointer/sentinel/reload/word-edge cases pass. Actual playback
identifies cursor0/4 as start/current record pointers,8/C as start/current sample
pointers,10 as header and14 as signed index; historical lifetime frame/offset
names are physical aliases. Preserve the pre-stage-sign index test, previous
copy, triple-FFFF menu exit, live stage reloads across input publication and
sample read on every valid record with pointer advance only on30-frame multiples.
Unlike recording, negative frames still read/advance playback. Input aliasing
stage1D8 specifically catches cached-cursor substitutions. See
[playback contracts and selected commands](REPLAY_INPUT_PLAYBACK.md).
End-menu service432850/259 now has source above; startup43AE80/1487
publishes both recorder/playback callbacks and remains unsourced. The independent
host41D560/1108 and emitter4385B0/1968 obligations also remain open.

Replay recorder43B7E0/368 now has complete ordinary source and its actual
registered callback43C510/7/all1 is complete cold exact, with separate gap
boundary/origin review. Preserve low16 input, flag200 synthesis, pre-update
counter0/3 tests, unsigned114 counter, repeat update before negative-frame exit,
double FPS+0.5/256 comparison, direct sample cursor and900-record rollover.
The final six-TU recorder369/native368/all24/full225 remains rejected; first
count constant reuse and append scheduling differ. Nested-count/local-chunk
control369/all24/full224 is excluded and original cold provenance verifies after
restoration. Actual repeat137/all0 and append83/all0 agree; actual allocation
150/all2 retains9 differences. All20 real-CRT input/repeat/sample/rollover/exception
cases pass. See [recording contracts and selected commands](REPLAY_INPUT_RECORDING.md).
Actual playback43B950/395 now has source above. Recording startup
43AE80/1487 publishes the exact callback and remains unsourced.

Replay preparation43C590/415, input allocation43CBB0/150 and two input append
owners now have complete ordinary source. Final selected four-TU cold record
append43C9B0/83/all0 and independently reviewed sample gap43CA10/37/all0 are
complete exact. Preparation411/415/all25/full378 and allocation150/all2/full9
remain rejected. Allocation differs only in stack-cleanup/cursor-store ordering;
the ordinary field-pointer initialization narrows it without forcing registers.
Playback header is cursor+10, not link.value+18; runtime gate is Main+564,
not55C. Preserve captured owner/header before clearing, fresh global stage reads
across allocation, low16 snapshot fields and reference wordC598. All source
protocols and commands are in [replay preparation](REPLAY_SESSION_PREPARATION.md).
Actual same-image clear93/all1 and cursor51/37 agree; quantized setter110/all2
retains52 differences. Actual recorder43B7E0/368 now has source above; other
larger allocation callers43AE80/1487 and43BC10/1856
remain unsourced. Outlined initializer43CB70/63 is an unaccepted entry hypothesis.

Runtime score420E70/276 now has complete ordinary source: signed displayed-score
pursuit with retained step, high-score0/84-to88 publication and native flag4/test,
then one normal/Extra threshold grant and a fresh post-grant index increment.
All22 four-TU real-CRT score/stock/UI cases pass, including host/index replacement,
callback-before-event writes and native word edges. Independent cold source is
268/native276/all19/full258 and remains rejected. Full data bounds for indexed
bases4AEEB4/4AF0F8 remain open; synthetic CRT thresholds are not game data.
See [score contracts and selected contexts](RUNTIME_SESSION_SCORE.md).
The actual33-TU runtime caller graph gives identical normalized268-byte score
code; adding that caller alone is excluded as a save/copy solution. Actual
node68/all2 and callback10/all1 still agree in that image, but life76/all7/full36,
dispatcher828/native960/all40/full901 and sound134/native135/all9/full114 remain
nonexact. An outer0..6 event-domain probe assumption also leaves the score and
dispatcher bounds check unchanged and is discarded. Both cold fingerprints
verify after restoring it; no receipt refresh or duplicate credit follows.

Runtime session Update4227C0/989 now has complete source and strict whole-body
comparison. Node clearing421BF0/68/all2 and registered callback422BD0/10/all1
are complete cold exact; the callback fills a separately reviewed inventory gap.
Update989/all101/full528 remains rejected despite natural native frame/EDI context.
All22 real-CRT update and empty/mutable node-list cases pass. Actual reset and
reference suspension retain their missing ECX preservation in this real caller
context. See [contracts, observations and commands](RUNTIME_SESSION_UPDATE.md).
Score/extend420E70/276 and replay preparation43C590/415 now have source above;
host suspension41D560/1108 and emitter refresh4385B0/1968 remain unsourced.

Viewer Update40EE80/1228 now has complete ordinary source. Selection-pointer
snapshots and a typed16-byte tail reduce its full differences493 to36; all78
fields bind and every byte outside spawn offsets601..639 agrees. It remains
nonexact. Its5-byte tail callback, owner suspension40E810/30, mode40F720/30 and
worker start464CB0/56 each have complete independent cold zero-difference proof.
Reference suspension40EA10 remains29/31 with missing ECX preservation; its
other actual callers are in now-sourced4227C0 above. See
[update contracts and bounded controls](SCRIPT_VIEWER_UPDATE.md). The actual
412990 factory graph control is now recorded separately below and leaves the
spawn frontier open; no fake register/frame fix is retained. The source protocols cover two-pass file enumeration discrepancies,
allocation-time table replacement, input overlay, manager/global reloads and
worker sequencing separately from native-product closure.

Viewer Draw40F350/768 now has complete ordinary source and callback40F660/10
is exact, all1 field/every byte. Real callback-address/context publication through
a ChainElement restores EDI preservation. Final Draw768/all59/full408 remains
strictly rejected: separate4+4 cursor cleanup shifts later blocks3 bytes and
return scheduling differs. Per-state preview recovers the two actual VM paths;
void/int helper controls leave the same final diagnostics. All thirteen real-CRT
state/reload/color/precision/renderer protocols pass; the late-renderer control
fails with expected exit42. Same-image actual queue/format providers still agree.
The update and its5-byte tail now have source and independent results above.
See [drawing contracts](SCRIPT_VIEWER_DRAWING.md).

Small-font formatter401720/103 now has complete exact ordinary source, all4
fields/every byte. It stamps requests[count-1].font=1 after actual QueueText;
full-capacity rejection still changes the final existing slot. The new cold
context also preserves actual queue207/all0 and normal formatter80/all4. The
actual viewer Draw40F350/768 now has source with the frontier recorded above. See
[queue contracts](ASCII_TEXT_QUEUE.md#small-font-formatter401720).

Viewer constructor40EA30/155, registration40EAD0/195 and factory40EDF0/68
are complete exact, all4/10/5 fields and every byte. Real worker, three selector
storages and VM construct before the790h clear, flag2 and publication. Reuse the
existing asset-table slot and stage globals; preserve OR3 and priorities5/46,
chain publication after registration, and partially published owners on allocation
exceptions. The same five-unit cold image preserves both exact cleanup owners
and their full EH/member closure, plus actual VM constructor107/all1. Five new
creation protocols and seven updated cleanup protocols pass with real VC9 CRT.
See [creation contracts and scoped commands](SCRIPT_VIEWER_CREATION.md).

Viewer cleanup40E850/83 and40EBA0/462 are now complete exact, all2/47 fields and
every byte, with full handler27/all3, FuncInfo36, map16 and actual worker10/VM2C8
unwind/member closure. Passing published pointer slots by const reference,
then capturing the full owner before explicit destruction/deallocation, removes
six redundant EAX-to-EDI copies; value parameters retain468/native462. Preserve
name-table/count/slot reloads, fresh later child globals and captured deallocation
pointers. Actual VM/worker members supply normal and exceptional cleanup; the
seven real-CRT protocols pass across explicit child boundaries. See
[lifetime contracts](SCRIPT_VIEWER_LIFETIME.md). The later creation checkpoint above adds three exact units; the previous
startup ECX-preservation frontier remains open.


Script-viewer manager startup40ED80 and loader40ED70 now have complete source.
Their selected cold results109/111/all11/full102 and8/10/all1/full8 remain strict
size rejections: normalized instruction sequences only lack native entry PUSH
ECX/exit POP ECX. All nine real-CRT order/reload/selection/exception cases pass.
Removing seven factory probe callers, the real CRT callback-address escape and
ordinary-member spelling do not close the difference; member normalized code
is identical. The real new caller also leaves reference initialization/factory
frontiers unchanged. Preserve the actual reads and proceed through the790h
viewer lifetime instead of manufacturing a stack slot. See
[startup evidence](SCRIPT_VIEWER_STARTUP.md).


Owner43c4 now has complete exact ordinary constructor406850/47, registration
406880/173 and factory406B20/105, all3/6/7 fields and every byte in one cold
primary ownership TU. The recovered constructor gap has independent boundary/
origin review. Preserve complete524h clear after both timer/VM constructors,
flag2/publication, OR3 chain flags and17/35 priorities. Same-image VM107/all1
agrees; full destructor482/all45/full27 remains nonexact. TH10's related
ScriptViewer startup identifies the next40ED80/111 caller without supplying
TH12 layouts or flags. See [creation proof](SESSION_OWNER_43C4_CREATION.md).


Reference startup435AE0 and factory436410 now have complete ordinary source.
Settings selectors50/54 and power90/94 share4B0C40 storage; separate externs
conceal this identity and coalesce required selector reloads. Ordinary owner
membership plus one common error exit restores the complete43-field inventory,
but cold initializer1568/1557/full1502 and factory150/151/full122 stay nonexact.
Constructor266/all10 and full EH/member/helper closure agree in the same image;
factory FI36/map8/delete cleanup11 agree while its cookie handler differs at6/9.
The nine-source CRT protocols pass. See [startup evidence](SESSION_REFERENCES_INITIALIZATION.md)
for retained controls, actual callers, scoped commands and the excluded simple
vector-value scratch-slot hypothesis. No volatile/register forcing or masked credit is used.


Configuration437680/162 now has complete exact ordinary source; all5 fields and
every byte agree in its first scoped cold image. Its group table is268h/stride8,
count unsigned16 at+2, records34h with signed-negative terminators, and callback
indexes24/28/2C/30 resolve through4AEDF0/4AEBD4/4CE8AC/4AEE10. Publication at
owner+A2C precedes null failure; the actual resource provider naturally yields
ESI owner/EAX filename. TH10's related loader is only a source pattern, not a
TH12 profile/layout authority. See [contracts and tests](SECONDARY_SHOT_CONFIGURATION.md).

Reference draw437600 uses primary VM14's offset430/434/438, returns1 even when
state2 skips the call, ignores45C900's status, and captures renderer4CE8CC before
the coordinate stores. X uses two double additions32/192 before float rounding;
Y adds double16 and Z copies the owner position. Registered update facade437660/7
is complete exact with actual stack/RET4 service436BA0; both callback inventory
gaps have independent boundary/origin review. See
[drawing contracts](SESSION_REFERENCES_DRAWING.md). Native initializer435AE0
uses128 quantization, Z half extent5, cache consumption and existing power-limit
cells; [owner observations](SESSION_REFERENCES_INITIALIZATION.md) retain the next
source obligations without granting initializer/factory exact credit.
Actual drawing providers restore the EAX VM/stack renderer edge, but drawing
stays84/native84/all5/full50 and its facade5/native10/all1/full10. Early source
capture is byte-identical; no volatile/ABI forcing is justified. Current CRT
examples pass, and one observed late-read source control fails with exit42.

Read [the handoff](RE_HANDOFF.md) for current state and the
[documentation index](README.md) for subsystem owners. Entries below retain
batch findings and failed hypotheses; source/recipe contexts can differ.
Current ledgers and recent complete reports govern exactness. Superseded
compiled histories were pruned for handoff; see
[artifact retention](RE_ARTIFACTS.md).
Task directions inside older entries describe their checkpoint, not the current
queue. Use the handoff and roadmap for next work. References to retained private
reports/hypotheses are historical: disposable outputs were removed at transfer.

## Complete replay/score compression source and transfer checkpoint

`ReplayCompression.cpp` now supplies the complete0044C3F0 operation in the
real score-saving graph. Final cold primary:793/native795, all27 decoded fields
bound,435 full differing/missing positions including two missing bytes. Strict
size comparison rejects; `matches.csv` is unchanged. The actual saver remains
637/native639,36/native37 fields/full224; reader388/native405/all8/full286.
All six complete tree support extents compare with zero differences in the
new graph: reset52/4fields, search416/19, delete79/7, splice80/8, replace134/15
and predecessor49/3. These support diagnostics add no new primary acceptance.

Search has two meaningful source arguments (`__stdcall` position/output),
physical EDX plus one stack pointer and RET4. Incoming ECX is not a third
formal: the caller merely uses ECX to push the output address. Splice/replace
also have ordinary two-argument source signatures; their private linked
register choices are recorded separately in the ledger.

Retain the explicit hot-loop first-level deletion, genuine recursive delete
and replacement calls, independent emitted-byte count and early input cursor.
Calling deletion directly produced940/795/full855 or602/795/full706 depending
on inlining context. Discarded forceinline variants reached795/795/full393
without exactness; no forceinline helper remains. Separate copy count/index,
shared unsigned bit counter and tree-before-match initialization retain the
natural793/795/full435 source. Do not repeat these profile/type/loop trials or
invent ABI parameters to select registers. Detailed bitstream, boundary/gap
review and context commands are in [compression notes](REPLAY_COMPRESSION.md).

The transfer request stops new reconstruction trials. Repeated checkpoint
narrative was removed from the handoff; useful history remains here, in topic
notes and Git. Disposable build families and compression experiments are
removed after verification; tools, private inputs and operational state stay.

## Current actor-package navigation

The complete dispatcher and all eight state callbacks now have source. Actor-ID
412500/412530, ASCII4014F0/4015C0 and Track41BF50/193 are exact. The dispatcher,
seven other callbacks and full actor/runtime cycle remain open. Read
[the current callback results](ACTOR_INSTRUCTION_HOOKS.md),
[the complete dispatcher comparison](ACTOR_DISPATCHER.md) and
[the handoff](RE_HANDOFF.md) before following directions in older entries.
Named raw outputs and producer receipts below describe historical checkpoints,
not artifacts guaranteed to remain on disk. For dispatcher stack analysis,
normalize outstanding pushes before comparing ESP offsets: the laser base is
84h and the creation/distortion base is 28Ch. The 100-byte decoder starts at
the creation record base, not at its value array. In the dispatcher laser
path, VM normal COFF and the independently established no-EH laser support
profile must be combined: VM normal COFF alone introduces unwind handlers,
whereas both together retain the native EAX allocation receiver and the four
complete constructor matches. The recursive emission package's outer record
tick is now sourced: motion and contact state, live timed-control completion,
publication and retirement are recovered separately from the timed worker
owners. The slot reset at `409350` replays exact in its actual tick context.
See [record tick](SESSION_ACTOR_RECORD_TICK.md).

## Stored-score allocation and initializer owners

The sole nonzero writer to workspace004B451C is the96-byte factory0043D050.
Its actual132-byte constructor0043CF90 proves an eight-byte pointer prefix,
**seven**45F4h records and448h trailing metadata at1E9B4h, total1EDFCh.
The earlier flag initializer's six iterations do not establish allocation
count; the seventh record's role remains unknown. Concrete record offsets are
entries10h, count588h, frames58Ch, counts590h, stages5A4h and113 card/stat slots
at664h. Earlier18h/590h/5ACh drawing projections include the root's eight-byte
prefix. Name initialization copies nine bytes; old ten-byte views did not prove
logical capacity. External default strings/categories remain unsupplied data.

Metadata215/all16, constructor132/all6 and factory96/all5 are complete cold
primary PE/MAP/PDB exact, including the factory's actual owning EH static.
The metadata uses the genuine text RNG inlined from actual `Random.cpp` under
support-only `/Ob2`; all accepted Random/Resource recipes are preserved.
The constructor clears/loads/initializes then calls the405-byte stack/RET4
file reader0043D140, now supplied by the reader checkpoint below.
No native-product/runtime credit.

Record initialization0043CE00 has169/169 bytes and18 complete differences:
native induction uses the stage field, candidate uses the name field. Strict
field-layout binding rejects it. Indexed entries recover its native ESI
receiver and thereby the exact constructor; pointer walking across the
two-dimensional array instead gave122 differences and seven constructor register differences.
Nine-versus-ten name view and a fixed-nine aggregate copy do not close18.
The shared full view preserves replay-name932/all49 exact and score-name
848/847/all40/full628. Row-latch advancement and branch-local pointer lifetimes
worsened score-name to709; the final drawing bodies remain unchanged.
See [full workspace contracts and focused review](SCORE_RECORDING_WORKSPACE.md).

## Complete stored-score saving source

`ScoreRecordingWriter.cpp` now supplies native639-byte saving owner0043D2E0,
keeping its historical `SaveReplayRecording` name. It serializes stored score
records: unchecked2MiB scratch, copied24-byte header, seven signature-selected
records with published slot+C and real checksums, unconditional448-byte metadata,
compressed length/file length publication, gather cipher, shared-file writes
and cleanup. The plain metadata byte loop naturally produces the native four
accumulators and272 four-byte groups. `ScoreRecordingFile.hpp` shares the
24-byte file header/12-byte chunk prefix with the reader. Header+4 is declared
total file length, written as packed bytes+18h; the reader does not validate it.
At that checkpoint compressor0044C3F0/795 was declaration-only. The subsequent
compression checkpoint above supersedes that source status; its three stack
arguments, allocated-output/null EAX and RET12 remain valid.

The first637/native639,36/native37-field writer has309 full differences. Only
its fixed-length checksum caller was visible, so LTCG deleted the native length
argument. Including the **actual reader** preserves both real checksum lengths
and restores all first411 bytes in the complete role-bound diagnostic. The
retained writer remains637/639/all36/full224 including two missing bytes. Native
has two direct WriteFile IAT fields and ESI payload length; candidate caches the
IAT in ESI and uses EBX for length. Strict PDB/size comparison rejects it; no
prefix or exact credit. Explicit first-header or both write blocks do not
change637/full224; retain ordinary shared-file calls. SharedFile.cpp support-only
`/Ob2` supplies real inline writes; historical accepted recipes are unchanged.

Shared-file short-write returns are ignored by the native saver. A header short
write can therefore be followed by payload write and repeated close/unlock
operations on the unchanged handle. Open failure logs through actual error-log
source, frees packed output then scratch and returns-1. Preserve these behaviors.
Actual checksum79, gather284, scatter284, decompressor472, open180, write88 and
error-log207 compare completely with zero differences in the new writer graph.

Reader-only top-level invalid-header guards give390/405/all8/full288. A common
failure label at the initial nonpositive-length guard retains388/full286;
TH10's common-label lesson does not close this TH12 reader. Stage-before-score
assignment also retains record169/all5/full18 at the same positions. These
bounded checks are discarded. See [saving contracts and frontier](SCORE_RECORDING_WORKSPACE.md#saving-compression-boundary-and-file-writes).

## Complete stored-score reader source

`ScoreRecordingReader.cpp` now supplies the complete405-byte native operation.
It validates the24-byte file header's31324854h signature/version2, applies the
genuine scatter cipher (ACh/35h/16/packed-length limit), allocates four times
decoded length and invokes the real decompressor. It processes `CR`/`ST` chunks
in native version/checksum/fixed-size order, copies records by their unchecked
index at+C and copies the metadata aggregate. Rejected recognized chunks still
advance by their declared size; unknown signatures return zero. Preserve the
missing bounds/allocation guards, partial updates and signed remaining-length
behavior. Invalid/missing file headers receive a cleared24-byte fallback with
signature/version and+C=100h; no existing payload is freed there.

The first cold complete primary is388/native405, all8 fields and286 full
differing/missing positions including17 missing bytes. Stack/RET4 and split
register-save paths are recovered. The remaining frontier is the native
duplicated early/shared exits plus decompressor-argument/register scheduling.
An explicit guard/do-while plus embedded allocation gives387/full292; reader
TU without `/EHsc` keeps388/full286. Discard both and retain the first while
source/profile. Actual support metadata215, ctor132, factory96, resource466,
cipher284, decompressor472 and checksum79 all compare fully zero-difference in
this graph. Their primary recipes remain unchanged. Raw cleanup45/76/56-byte
shapes at43D020/43D0B0/43D100 have no direct or address references; do not invent
callers to grant them codegen credit. A literal ten-row record bound fully
unrolls initialization to704/169,32 fields/full695 (535 extra), changes it to
stack/RET4 and grows the ctor to133/132/full49. Retain the score-value guard.
A switch reader in that discarded support context gives386/405/all8/full288
and reverses the arms without recovering early exits. Both are discarded.
See [native parser contracts](SCORE_RECORDING_WORKSPACE.md#file-reader-and-native-validation-order).

## Title creation and newly inventoried loader

`CreateTitleScene` (0043F6B0/106) and `TitleSceneLoadThread` (0043F320/165) are
cold complete primary PE/MAP/PDB exact with all seven/twelve fields. The latter
was missing from the provisional inventory, which now includes its reviewed
47-instruction CFG and indeterminate origin. The denominator remains provisional.
Its source preserves the global-state/no-context
thread entry, cancellable loading wait, captured document slot with a late
delete reload, and title-chain/loading publication. Creation106 and the actual
constructor201 also fully compare with all seven/four fields in the loader's
combined context. See [creation and loader contracts](TITLE_SCENE_LIFETIME.md#creation-and-loader-entry).
The 275-byte initializer at0043F3D0 now has complete source with two acquisition
ABI differences; runtime closure and other inventory gaps remain open.

## Title initialization, chain callbacks and stage-list source

The initializer is complete275/275, all15 fields, with only +184/+235 different:
EAX acquisition slot versus native ECX. Real registration/acquisition/log source
is included. It registers both chains before document loading, and failures use
ordinary `AppendLog` without rollback or an error-flag write. Filename-first
and ordinary cdecl interface hypotheses do not close the acquisition input;
the maintained document interface is unchanged.

The newly inventoried chain thunks 0043FC90/0043FCA0 are full cold seven-byte
exact owners with one bound callee each. Actual callback-address publication
is essential for the draw thunk's fastcall boundary: direct calls alone let
LTCG remove its native ECX-to-EAX transfer. Also newly inventoried/sourced is
drawing dispatch0043FC00/140. Initially supplying its real replay provider yields120
bytes, all14 fields and112 full differing/missing positions including20 missing
bytes. Saved EDI is recovered. Score-source integration below supersedes the
unexplained stack alignment in this earlier context.

Stage-list drawing004463C0 is now complete411/411 source over the actual ASCII
formatter/queue and stored stage cells. The session-settings owner projection,
phase switch and direct field access restore the native size, reloads and
address shape. All19 fields bind in the full diagnostic; six bytes remain in
two primary/secondary load pairs and their LEA operands. Strict field bindings
reject it, so source presence grants no exact credit. See
[initialization and callbacks](TITLE_SCENE_LIFETIME.md#initialization-and-callback-dispatch)
and [stage-list contracts](TITLE_SCENE_LIFETIME.md#stage-list-drawing-and-settings-ownership).

## Complete replay-selection source and ambiguous CRT wrappers

State11 drawing00446C20/1180 now has complete source for the25-entry list and
animated selected-replay/stage detail. Retain repeated page/slot/ASCII reads,
the captured metadata across CRT calls, next-stage snapshots only below stage6,
and the four-byte user name copy plus terminator. The actual formatter/queue
graph naturally recovers the private EDI input. Initial cold primary1237/1180
binds all51 fields but retains1198 differing/extra positions including57 extra
bytes. Its64-byte-aligned frame and header constant-remainder code differ from
native. Strict comparison rejects; no exact credit follows from source presence.

The metadata timestamp at+C is64-bit with four-byte packing. Native46D8E4
calls the secure64-bit body46D62C, which reads both DWORDs. The selected VC9
archive's39-byte `localtim.obj`/`loctim64.obj` wrappers have identical raw code
but different second relocations. Correct the old masked32-bit candidate's
note using the actual dependency; retain library exclusion and no exact credit.
This is a concrete example of why masked library fingerprints cannot establish
callee identity. See [time identity and full source contracts](TITLE_SCENE_LIFETIME.md#replay-selection-drawing-and-time-identity).

Ordinary cdecl and stdcall declarations yield the same1237-byte body. A bounded
`/fp:fast` check retains the frame but substitutes reciprocal multiplication
for native division; `/Os` gives1113 bytes and a different aligned frame/branch
chain. Both are discarded. Before score integration, actual replay source
restores the caller's EDI save but leaves its frame open:116 becomes120/native140.
Do not repeat the declaration/profile checks, force registers or add inert
aligned locals to hide this gap.

## Actual score drawing restores the shared title frame

State10 at00447E10/673 now has complete score-list/statistics source. Its
packed1Ch entry stores signed stage/rank, ten name bytes,64-bit time and a
float metric. Five difficulty lists of ten entries span record+18..58F,
followed by count+590, signed frames+594 and five counts+598..5A8. The already
reviewed stage cells begin immediately afterward at+5AC, within the same45F4h
record. Retain captured difficulty, fresh workspace/selected-record reads after
localtime and formatter calls, full calendar year and the distinct undated
format. These source views do not supply canonical data or establish runtime.

The actual score provider recovers the drawing dispatcher's eight-byte-aligned
frame and removes replay drawing's own64-byte-alignment prologue. Its native18h
local frame and EBP loop counter are now recovered. This changes the earlier
120/140 and1237/1180 frontiers even though score drawing itself remains
nonexact. The real dependency, rather than an alignment annotation, is the
useful finding. See [score-list contracts and complete results](TITLE_SCENE_LIFETIME.md#score-list-drawing-and-stored-record-layout).

Score primary644/673 binds all30 fields but retains643 full differing/missing
positions including29 missing bytes. Its private EDI input differs from native
stack/RET4; native reuses the incoming argument slot for the row number. The
dispatcher's native case order11/10/14/15/8 gives140/140/all14 fields and60
differences, still rejected by fixed field/local destinations. Replay becomes
1212/1180/all51 fields with1096 full differences including32 extra bytes.
Header remainder/register scheduling and the score ABI remain open. Equal
sizes and recovered frames grant no exact credit.

Before score integration, supplying only the two existing stage/replay bodies
together or placing all three drawing sources in one private TU left their
complete results unchanged. A shared replay position local also retained1237
bytes. Const references to the two stage settings fields retained411/six and
failed strict bindings. These bounded hypotheses are discarded. The masked
duplicate scan still finds only40A20E's10-byte chain-thunk shape. Its actual
265-byte provider40A020 now has [complete source](SESSION_ACTOR_RECORD_TICK.md)
and a nonexact full support-owner comparison; the mask grants no exact credit. The complete registered callback is now
[reviewed at 0040A1F0--0040A217](SESSION_ACTOR_RECORD_DRAWING.md#complete-registered-update-callback-0040a1f0);
0040A20E is its internal fallback destination, not a separate owner.

## Exact replay-save/name drawing and final owner snapshots

00448FB0 now cold-compares the entire932-byte primary PE/MAP/PDB owner with
all49 fields and zero differences. Its native stack/RET4 boundary, existing
925-code/seven-align ownership and indeterminate origin are retained; focused
raw exterior E8/E9 and whole-file interior DWORD scans are empty. The title
drawing switch now has source for all five handlers. Source/codegen data,
canonical tables and original-game runtime remain separate gates.

The real source needs separate header/editor position objects even though
C2 later shares their stack slot. Reload ASCII at each loop head. After the
keyboard, capture one ASCII owner and use it for the white reset and common
style0/white stores. Re-fetching the global between those writes retains
930/932/all49 fields and290 full differences. Capturing it once also fixes
register allocation in the other phase, recovering every byte without an ABI
annotation, padding or compiler-profile change. A row-loop/explicit-slot
variant alone retains930; do not repeat it as a register fix.

Source `TitleNameEntryDrawing.cpp` also supplies full score-name00448690:
848/native847, all40 fields and628 differing/extra positions including one
extra byte. Its stack input and10h locals match; score-record addressing and
row-offset advancement/register choices remain open. No exact credit follows.
It deliberately leaves style1 set, including the committed gradient's final
color; replay-name phase3 does not set style1 and finally clears it before
white. Preserve those native side effects. See
[name-entry contracts](TITLE_SCENE_LIFETIME.md#name-entry-and-replay-save-drawing).

## Stored flags and ending singleton release

`InitializeReplayStoredFlags` (0043F1E0) is cold normal-COFF exact across all
99 bytes, including the seven compiler-generated alignment bytes, and its sole
global relocation. A byte-array `memset(..., 0x11, 16)` naturally produces the
four unaligned DWORD stores at workspace+1E9CA..1E9D9. The existing six clear
bytes at +1E9D0 are only a subset of that written span. Six records of 45F4h
bytes contain a 4-by-6 array of eight-byte cells at +5B0; set each cell's byte
+1 to 1. The three nested loops reproduce both native countdown loops and their
alignment without padding or manual instructions. These are field projections
of the existing global, not a canonical allocation/data-definition claim.

`ReleaseEndingScene` (004110E0) is cold complete 27-byte primary PE/MAP/PDB
exact with all three linked fields: load the ending singleton, null-test, real
destructor call and `operator delete`. The actual 405-byte destructor is linked
in this context, not replaced with an anchor. A separate read-only review binds
its complete MAP/PDB owner to support-00-EndingSceneLifetime, decodes/replays all
36 fields and confirms every byte with zero differences. Only the new release
enters the ledger; the destructor's existing accepted primary-unit recipe is
unchanged. Native callers at 4312E2/4312FE remain part of the unsupplied scene
transition owner. Original-game runtime and native-product closure remain open.

## Frame-clock startup, ASCII queue aging and laser vector controls

`InitializeFrameClockAndPowerSettings` (0044FFB0) is cold normal-COFF exact
across all 100 bytes and eight relocations. It saves the screen-saver,
low-power and power-off active settings, disables each with `SPIF_SENDCHANGE`,
then initializes the existing performance-frequency and counter-base cells.
The three saved BOOLs are distinct cells at 4CF41C/420/424. No startup setting
changes were executed during reconstruction; their storage and product wiring
remain separate obligations.

The actual ASCII update callback 004014B0 is cold normal-COFF exact across
22 bytes and its one fixed call to 004022A0. It ages the text queue before
incrementing +18FB0 and returning 1. Its source is separate from the aging TU,
preserving the out-of-line callee contract. The callee now has complete source:
decrement each record's +12C word with native wrap, retain signed nonnegative
lifetimes, stably compact complete 138h-byte records and publish the new count.
Direct assignment and memcpy both give 100/native124 normal COFF; the retained
memcpy source has zero relocations and 117 differing/missing positions across
the full 124-byte comparison, including 24 missing bytes. A pointer-loop variant
gave 96 bytes, or 94 with a private EBX receiver in a sole-callback LTCG context;
that context does not reproduce the native stack receiver. Aging remains a
frontier even though its callback is exact.

`IsPositionOutsideCenteredRectangle` (004086B0) is cold normal-COFF exact across
123 bytes and its sole canonical double-0.5 relocation. The ECX position and
four stack floats describe a centered width/height rectangle. Strict ordered
outside tests preserve boundary inclusion and unordered comparisons; this is
distinct from the extent-aware playfield tests.

The line/curve virtual `Slot2c` owners 00429520/0042D890 now have complete
source and separate native recipes. Control 1 at +B8 supplies the timer,
acceleration magnitude/vector and duration. Expiry clears flag 4 and returns 1;
otherwise update speed and all XYZ velocity components, recompute angle only
when either absolute XY component exceeds double-promoted `0.0001f`, then
advance the timer. No speed recomputation or zero-vector angle is invented.

Scalar component updates retain excess floating temporaries and duplicated
timer calls (257-byte COFF, 255-byte LTCG). Natural vector multiplication and
`operator+=` recover the native stores/reloads and single timer call. Both
retained primary PE/MAP/PDB owners are 225/native231, with all five native and
candidate fields decoded and uniquely bound; full-extent diagnostic replay has
211 differing/missing positions, including six missing bytes. The native
eight-byte aligned EBP frame and first X-add operand order remain open. Direct
`atan2f`, the float overload and moving the body out of a shared inline wrapper
did not close that gap. Strict comparisons reject both; neither enters the
exact ledger. Their vtable entry references are 4A0680/4A06D8 and their reviewed
boundaries/indeterminate origins remain unchanged. Product and runtime closure
are not established by these static comparisons.

## Laser deceleration slots and sound-manager initialization

Line/curve virtual `Slot34` (00429400/0042D6E0) now have complete natural
member source. Control 3 at +120 supplies a duration, reset speed, angle
increment, repetition limit and count. Before expiry, polar speed is
`speed - speed * fraction / duration`; expiry requests the nonnegative follow-up
sound (+638 line, +630 curve), increments the repetition count, adds the angle,
restores speed and resets the timer with `SetFrame(-1)`. Reaching the limit
publishes final XY velocity, clears flag 10h and returns 1 without advancing
the timer. Otherwise publish XY velocity and advance once. Negative durations,
counts and speed are not clamped; angle is not normalized here.

A local reference to the control record gives a 235-byte owner with a separate
saved ESI timer. Re-reading the control through the object instead reproduces
the complete native 279-byte layout, the inline timer initialization and both
polar calls. In the actual provider context both primary PE/MAP/PDB owners
decode all five fields and replay with only two differing bytes (+27/+33):
sound argument ECX versus native EDX. All other bytes and fixed destinations
agree. These are nonexact frontiers, like the existing record bounce driver;
no register mask or fake ABI grants credit. Their vtable references are
4A0688/4A06E0; reviewed boundaries and indeterminate origins remain unchanged.
Private sound-source experiments moved the slot pointer inside an indexed loop,
then removed it in favor of direct array indexing. Both retained exactly the
same two slot-owner differences and ECX sound input. The canonical sound source
is unchanged; no historical sound-provider cohort needs replay for these
discarded experiments.

`InitializeSoundManagerQueue` (00454B30) is cold normal-COFF exact across its
complete 80 bytes and all six relocations. It clears 52A0h bytes, then initializes
60 runtime records at +1988 with 18h stride: +4 becomes -1, +C the record index,
and +8 the matching 14h-stride descriptor. The native descriptor search tests
the first integer and advances while the pointer is nonnull; it has no count
or invented sentinel bound. The new initializer uses a separate complete
52A0h-byte field projection. The existing public queue view still ends at
5274h; canonical global allocation and product integration must cover the full
owner before executing this initializer. No runtime-parity claim follows from
the exact codegen.

## Sound-queue cold context audit

A fresh cold `queue-menu-sound` build gives a complete 134/native135-byte
primary PE/MAP/PDB owner. All nine native and candidate fields bind uniquely;
full diagnostic replay has 114 differing/missing positions, including one
missing byte. The candidate uses ECX sound/EDX slot, an integer-index bound and
a folded counts address; native uses EDX sound/ECX slot and signed pointer LFTR.
Thus fixing the two caller register bytes is not by itself full provider
acceptance. The existing source and accepted contexts remain unchanged.

TH10's real `QueueSoundSample(int sound, int sample)` member motivated two
private, meaningful source hypotheses: a real pan parameter used by both queue
writes, with all probe callers passing zero, and a member receiver specialized
to the global owner. In minimal two-call contexts they produced 134- and
132-byte owners respectively, both still ECX sound. A TH10-style while loop
with a named active ID in the actual joystick graph gave 129 bytes, also ECX,
and no pointer LFTR. These are bounded negative results, not disproof of the
original nominal interface. No unused parameter, fake register ABI, flag sweep
or retained production-source mutation follows from them.

A later isolated shared-body check uses a private queue operation with three
meaningful inputs: sound, actual pan and the descriptor value read before pan
conversion. Both zero-pan and positioned wrappers call it; production source
and historical contexts are unchanged. Ordinary `inline` leaves a29-byte
zero-pan wrapper calling the shared operation. A forced-inline diagnostic
removes that extra call, as required by the native complete owner, but still
gives134/135 with ECX sound,
all9 role-bound fields and114 full differing/missing positions. A common queue
implementation does not by itself restore native pointer LFTR or the EDX input.
Both private variants are discarded; do not repeat this as a source fix.

Two private iterator-bound checks preserve the scan semantics but do not
recover pointer LFTR. An independent three-way request caller reproduces the
baseline134/168/131-byte owners. Replacing the twelve-slot loop bound with the
signed distance from its start gives146/172/138; distance from the end with
pointer-first advancement gives148/170/136. Complete role-bound diagnostics
reject all three owners in both cases; the compiler keeps additional scaled/
aligned induction arithmetic rather than the native direct pointer-end test.
These variants are discarded and production source is unchanged. A signed
source distance alone does not establish the native LFTR transformation.

## Exact sound-manager worker stop and effects reset

`StopSoundManager`00453030 now cold-compares its complete173-byte normal COFF
owner with all13 relocations and zero differences. The target uses no input
arguments and returns zero. Its two real callers include runtime shutdown at
44FBA4 and the effects reset at453CF8. Existing51-instruction/173-byte boundary
review and indeterminate origin are retained; no library/authorship inference
is added.

The manager's worker pair is at+527C/+5280, outside the existing public queue
projection. If the first handle is null, return without touching the second
handle or stop flag. Otherwise set+5288 to1 only when it was zero, wait for the
first handle and then the second using100ms timeouts, and sleep1ms/reload each
handle while the result is exactly WAIT_TIMEOUT. Failed/abandoned waits are
not retried here. Close both handles, ignore close results and clear both slots.
Do not copy the prepared-music closer's different wait predicate, add a second
null guard, normalize an already-nonzero stop flag or clear thread IDs/window/
completion state. This owner does not release DirectSound or prepared music.

`ResetSoundManagerEffects`00453CD0 now cold-compares its complete187-byte
primary PE/MAP/PDB owner with all6 linked fields and zero differences. The
ordinary meaningful receiver pointer naturally acquires native ESI. Its
actual normal-COFF stop provider also compares all173 bytes/all13 bound fields
inside this linked image. The actual796-byte effect loader454580 and its
wave-chunk finder are now exact as described below; setup remains a frontier.

Reset all twelve passed-manager request IDs to-1, leaving counts/pans alone,
then stop the **global** manager worker pair. A zero passed-manager+10 returns
-1; a null device at+0 returns0 while leaving volume fields unchanged. Only
with both present, sign-extend main-runtime bytes+1E8/+1E9 into manager+5294/
+5298. Disabled effects store-10000 at+529C. Otherwise divide volume by double
100, round to float, then separately float-round `1-x`, its square, its square
again and `1-x`. Publish `-5000 - int(double(x) * -5000.0)` with native truncation.
Do not collapse the quartic into one double expression, clamp signed config
bytes or replace these five observed float storage boundaries. The field
projection allocates no global data; canonical52A0h storage and original-game
runtime remain separate obligations.

## Sound-manager setup worker and callback boundary

[SoundManagerThread](SOUND_MANAGER_THREAD.md) supplies the previously omitted
4530E0..453118 entry. Target-attested read-only span review and independent
canonical CFG cover14 instructions/57 bytes, with3 preceding/7 following INT3
bytes, both local loop edges and no external interior entry. Its separate
reviewed boundary and indeterminate origin extend the provisional inventory;
there is no original-symbol or authorship claim.

The worker takes no actual input, ignores Setup's result, waits with Sleep(1)
while global stop state is0, publishes finished1 and returns with plain RET.
The HWND comes from global+528C; Setup receives global manager/ECX and HWND/EDX.
Both stop1 and cancellation2 end the wait. ESI is saved only on that wait path.
Do not invent a DWORD result or unused formal from the Win32 callback type.
The maintained no-argument/void declaration is explicitly cast at CreateThread;
zero-argument WINAPI versus cdecl spelling is not established by plain RET.
This follows the local TH10 worker/cast precedent using TH12's own native review
and VC9 profile. Callback execution and thread-exit status remain runtime work.

The new graph includes the real address-taking startup as normal support and
independent setup/loader/parser/log inputs. The root's new operations use
negative selectors so the parser's existing independent positive selector
remains reachable. Actual setup/provider bodies and native bindings are checked
over their complete extents; synthetic roots are never run as games.
The worker is now accepted complete exact57/all7. Startup's corrected cast
retains complete canonical normal-COFF66/all8 exactness and its full normal
linked support body. Both producer graphs also retain loader796/all39,
finder71/all1, log211/all12 and primary-format272/all3 complete zero-difference.
Adding the actual worker context leaves Setup's787/791/all28/full284 frontier
unchanged. Keep startup/worker/setup comparisons separate from callback runtime.

## Exact sound wave-chunk finder

`FindSoundWaveChunk`00453620 now cold-compares the complete71-byte primary
PE/MAP/PDB owner with its one actual `_strncmp` field and zero differences.
The retained logical source order is data pointer, output-size pointer,
unsigned remaining bytes and tag. Ordinary stdcall source naturally yields native ECX data,
EAX remaining, EDI output and one stack tag/RET4; no fake parameter, forced
register or padding is needed. Keep the existing34-instruction/71-byte boundary
review and indeterminate origin. Calls at4546CB/45470C in the supplied
effect loader454580 request the real `fmt ` and `data` chunks.

Each nonempty iteration reads the eight-byte chunk header and publishes its
unsigned payload size **before** comparing the tag. The actual bound callee at
46DC03 has the four-byte `strncmp` protocol, including NUL termination; do not
replace it with a DWORD equality or memcmp. A match returns header+8 without
validating that payload size. A miss re-reads the output-size word after the
call, subtracts payload+8 from the unsigned remaining count and advances by that
same unpadded amount. It does not round odd chunks to RIFF word alignment or
add an eight-byte minimum/header/payload bounds guard. Zero initial remaining
bytes leave the output word untouched; exhaustion keeps the last published
size. Malformed lengths retain native wrap/unchecked access, separately from
future portable parsing.

The real caller starts after the RIFF/WAVE prefix and supplies the header's
length field minus12 at4546B8. Preserve that observed caller window when
reconstructing the loader rather than substituting a conventional RIFF length
calculation. This owner supplies no audio data, format validation or DirectSound
resource lifetime. Select only `find-sound-wave-chunk` after TU edits.

## Exact sound-effect loader and read lifetimes

[Sound-effect loading](SOUND_EFFECT_LOADING.md) now supplies the complete
796-byte454580 owner, including signed earlier-record reuse, ignored duplicate
HRESULT, lazy raw-data wait/cancel2, unchecked RIFF/WAVE/fmt/data parsing,
18-byte format copy, two-region buffer copy and both cleanup paths. Disabled,
duplicate and cancellation paths return0; parse/Create/Lock failures retain
native cleanup and-1. The field views reuse existing manager/record storage.
Actual data/descriptor/device lifetimes and audio runtime remain separate.

The cold complete primary PE/MAP/PDB owner now compares796/796 and all39
fixed fields with zero differences. The actual parser's meaningful source
order data/output-size/remaining/tag preserves its complete exact71-byte body
and closes both EAX/EDI preparation sites in the actual loader. The previous
data/remaining/tag/output order left12 caller differences despite an exact
callee. This follows TH10's real-formal-order experience, without a fake ABI,
unused argument or modified native binding. Original nominal interface remains
unproved. Explicitly decrementing the saved length instead gave777/796 with748
full differing/missing positions and was discarded; the real snapshot and
minus12 call expressions remain.

Parser71/all1 and log211/all12 support owners are completely zero-difference
in this producer; the real RET-only trace stays a normal support object. Both
canonical parser and loader passed selected fresh cold comparisons after the
source-order change; no historical sound/VM cohort was replayed.

A physical shared cleanup call originally gave767 bytes and incoming ECX.
Inlining the native free/null operation recovers ESI and808 bytes; capturing
the actual raw-data pointer once before testing/freeing it removes two extra
six-byte table reads and recovers796. Re-read the descriptor/index after free
when selecting the slot to clear. This is a real read-lifetime obligation, not
an alias barrier or fake ABI. Only `load-sound-effect` needs replay for this new
TU; parser edits additionally select `find-sound-wave-chunk`.

## Sound-manager setup and initialization failure scopes

[SetupSoundManager](SOUND_MANAGER_SETUP.md) now supplies all791 native bytes'
behavior at00453120, with source presence separated from exactness. Its cold
contribution is787/791, all28 linked fields bound,284 complete differing/missing
positions including4 missing. The strict comparator rejects it; no accepted
ledger entry was added. Real loader796/all39, parser71/all1, log211/all12 and
normal primary-format272/all3 support remain completely zero-difference.

Initialize sixty records and twelve IDs in the passed manager, allocate and
publish the four-byte device owner, configure DirectSound, create/lock/clear
the fixed8000h silence buffer, then set percentages and timer/window. The later
sixty-load loop uses global manager records and stop state, with descriptor+4
filename indices. Device-creation/cooperative-level failures log and delete the
freshly reloaded owner. Buffer/lock/cancellation/load failures retain earlier
resources. Preserve the fresh filename lookup on the load-error path and ignore
the same HRESULTs/timer return as native; adding a universal cleanup changes
behavior. These are static native contracts, not a runnable game/audio claim.

The best retained descriptor/error-label source still differs in stack
initialization scheduling, filename temporaries and error-block placement.
Native has the load-error block after device cleanup/general failure; candidate
has it before them, shortening that branch by4 bytes. The loader's two-argument
source-order trial kept its body exact but left setup unchanged, so it was
reverted and the canonical loader cold-verified. TH10's natural device-success
helper and descriptor-first aggregate lead did not transfer to this VC9 owner;
see the topic note for all complete trial results. Do not change bindings or add
padding/register controls to hide those differences. Setup and worker now
supply one another's actual context: select `setup-sound-manager` and
`sound-manager-thread` after either TU changes; include `start-sound-manager`
when its source or callback declaration changes.

Follow-up with the actual worker/startup graph: setup stays787/791/all28/full284.
Making it a natural nonvirtual manager member also leaves the complete result
unchanged, as does a separate inline owner-delete operation on device failure.
Worker57/all7, startup66/all8, loader796/all39, finder71/all1, log211/all12 and
primary-format272/all3 support stay zero-difference. Both variants were
discarded; all source/probe/recipe bytes are restored to the verified worker
checkpoint, and their artifact families are deleted rather than given new
receipts. Do not repeat those interface/encapsulation forms without new evidence.

## File-music stream construction and buffer-length lifetimes

[File music](FILE_MUSIC_STREAM.md) now supplies initialization4537B0/214 and
binds the previously unmapped CreateFileMusicStream4657A0/713 to its existing
C++ owner. Target-attested read-only review reconfirmed both complete boundaries
and no external interior entry. Reviewed/indeterminate origin stays separate.
The creator is accepted complete primary PE/MAP/PDB exact713/all15, including
its actual owner-qualified EH static and ten compiler alignment bytes. The
initializer is now likewise complete exact214/all11 with its real private EAX
manager input and fixed creator binding.

The caller copies archive path before disabled checks, closes the passed
manager's existing music, caches its first track/format, computes wrapped
notification bytes, publishes an event/thread, then creates the file controller.
Preserve manager+516C/+1984/+5270/+18/+526C, the main-runtime+58 thread context,
unsigned notification rounding, late owner+10 read, and partial publication on
failure. This is distinct from the exact69-byte existing-decoder file starter.

Creator failure/decoder/buffer/interface/array/constructor lifetimes are fully
reviewed in the topic note. Retain an ordinary local16-notification count for
buffer length, allocation, fill and SetNotificationPositions. Capture computed
buffer bytes before COM calls and pass that snapshot to the constructor rather
than re-reading the address-exposed description.bytes. Those natural quantities
restore native checked array allocation and all713 bytes from the initial
675/713/all15/full636 including38 missing. No extra formal is needed. Strict
comparison also required the actual scalar allocation/deletion symbols used by
VC9 for this POD array; guessed array-symbol bindings were rejected, not aliased.

Initialization initially gave233/214/all11/full224 including19 extra. A direct
receiver expression defers owner capture to the native call window and recovers
222/214/all11/full29 including8 extra. Separate ordinary owner/device guards,
as observed natively and in TH10's analogous initializer, recover early failure
placement and final status/epilogue order. Both complete owners now pass cold
strict comparison; no padding, fake formal or manual instruction is involved.

Both producers preserve complete zero-difference decoder-open164/all5,
close154/all4, streaming-thread177/all7 and stream-stop129/all1 support. The
controller48/all2 still has27 differences; its native labels are corrected to
EDX self/EAX decoder/ECX bytes from actual465A0F. Base-constructor116/119/all3 and
refill569/570/all8 remain separate frontiers. Select initialization and creator
units for this shared actual context; do not replay a historical music cohort
merely because the source/header is shared. Runtime/product closure stays open.

The48-byte constructor's next read boundary is immediately after the base call:
native loads notification stride into ECX before zeroing+60/+64/+68/+6C, then
writes the derived vtable and stride+70. Candidate loads that stack word later
into EAX and stores stride before vtable. Investigate a real early/post-base
stride snapshot; do not change register declarations or input labels to force
it. Select `music-controller-constructor` plus the two actual file producer
units after that shared-source change. Base119 and refill570 remain separate
closure obligations, not accepted because their file parent now matches.

The constructor's post-base stride snapshot is optimized away, as is replacing
its assignments with a full member-initializer list:48/all2/full27 stays.
Refill and reader natural member forms also leave the canonical playback
results unchanged. Parenthesized unsigned and ordinary byte-pointer clamp
forms retain reader160/192/all2/full185 and the same caller frontiers. All
variants were discarded; maintained source/probe/recipe bytes return exactly
to the verified file-path checkpoint. See [full exclusions and register
evidence](MUSIC_PLAYBACK.md#receiver-and-reader-register-follow-up).

The base constructor's116/native119 gap is specifically EBX save/move/restore
for the native refill receiver versus a pushed stack receiver. Reader's
native ESI decoder/EAX count plus two stack pointers/RET8 instead of candidate
EDX destination/EBX output/RET exposes an upstream protocol difference: the
candidate output pointer occupies the native refill receiver register. Do not
assume a clamp rewrite or class spelling fixes it, or hide it with fake formals,
padding or volatile spills. Native bounds, actual parameter uses, frame layout
and per-TU optimization context remain the next evidence to recover.

## Memory-music cache reads and shared inline binding

[Memory music](MEMORY_MUSIC_STREAM.md) supplies complete source mappings and
native-bound recipes for StartPreparedMusic453AE0/277 and
CreateMemoryMusicStream465AA0/665. Target-attested read-only review reconfirms
both boundaries with no external interior entry; indeterminate origin remains.
Complete cold primary PE/MAP/PDB comparison gives277/all29 and665/all11 zero
differences, including the startup's external file-mode tail jump and creator's
actual owner-qualified EH static. Full lengths include all internal alignment.

Startup checks three separate guards and observes loaded-cache state before
trace. Cache arrays are record+1880, loaded+18C0, playback+1900 and bytes+1940,
then playing index+1980. Preserve wrapped `(rate * alignment * 4U) / 16U`,
event/thread publication and unsigned remainder rounding without a zero guard.
After those API calls the creator argument reloads cached record, unlike the
file initializer's earlier snapshot. Typed fields with offset assertions remove
the getter version's premature byte-count capture/EBP save and recover complete
277 bytes from280/277/all29/full269 including three extra bytes. This records a
real field/read-lifetime finding without artificial register declarations.

The memory creator shares ordinary inline binding with its standalone43-byte
entry. Calling that wrapper produced649/665 and an additional field absent from
native; sharing the existing operation restores the original inlined writes
while preserving the independent binding entry. Keep local16-notification count,
captured computed buffer length and actual scalar operator symbols, as in the
file creator. Ignore the binding operation's E_NOTIMPL result and do not add file
or close-on-stop initialization to this memory path. Retain partial failures,
notification release/delete and controller publication as documented.

Select only the two new contexts and actually affected binding/file/thread
providers after shared changes. Fixed native callees remain mandatory even
while constructor48, base119, refill570 and reader192 are open dependencies;
exact parent bytes do not close whole-game playback or runtime behavior.

## Prepared-music preload and fresh record-table reads

[Preload](PREPARED_MUSIC_PRELOAD.md)4538E0/505 now has a complete native-bound
source mapping and45-field recipe. Read-only target-attested review reconfirms
its complete boundary and no external interior entry; origin stays indeterminate.
Native uses EAX filename, stack index and RET4. Preserve filename copy before
disabled checks, loaded-cache reuse/free, distinct archive path+516C, unchecked
I/O/short reads, two different lock-release paths and final cache publication.

Existing source retained one record pointer across external calls and gave
467/505,42/native45 fields,341 full differences including38 missing. A generic
runtime/index probe operation prevents slot2-only specialization of the real
RuntimeCritical.cpp provider; this gives481/505 and201 full differences including
24 missing, with all bytes before+302 exact. Keep this meaningful generic call
path separate from fake ABI formals. The runtime helper is37/all1 with one
commuted scale-one SIB byte at+31, not exact.

Retain the selected track index, reloading manager+1984 for the offset, malloc
length, ReadFile length and cached-record publication after runtime leave.
Those fresh reads restore505/all45 but leave54 full differences. An ordinary
PreparedTrackBytes accessor for the two independent length reads restores the
native temporary schedule and complete505/all45 zero differences in strict cold
primary PE/MAP/PDB comparison. TH10 provides the analogous fresh-index/size
accessor clue, while TH12's VC9 profile, offsets, trace and lock contracts remain
independent. The helper's SIB byte and playback/product closure remain separate.

## Gameplay loader boundary and document dependency

[Gameplay loading](GAMEPLAY_DOCUMENT_LOADING.md) adds the actual previously
unmapped document owner42E8F0/89: acquire front.anm in slot5, return-1 after its
shared broken-data log if absent; otherwise acquire bullet.anm in slot6, return-1
after its distinct error log if absent, else return0. Do not undo slot5 when
slot6 fails. The actual logger is AppendLog, without an ErrorLog flag write.
The complete cold primary has89 bytes/all10 fields and two differences at+6/+48,
both Acquire's EAX-versus-native-ECX slot inputs. Its first graph had a129/native
124-byte provider and450/native454-byte BeginLoad. No exact
credit follows from equal size or87 matching bytes.

TH10's corresponding wait uses ordinary do/while, also matching TH12's native
stop-before-Sleep/busy-afterward CFG. This recovers canonical acquisition124/
124/all8/full69; BeginLoad remains450/454/all20/full281 and the caller89/all10/
full2. Entry renderer/index registers stay reversed. A filename-first meaningful
parameter-order trial leaves124/full69 and worsens the caller to89/full16; all
source/probe/recipe bytes are restored to index-first. Actual renderer-member
ownership/TU context is the next evidence, without unused self formals or
register constraints. The retained loop improvement grants no exact credit.

The actual loader thread42E9B0..42EB03 is newly tracked as a reviewed340-byte
owner, with indeterminate origin and no source mapping. Attested read-only span
and independent canonical recursive CFG cover97 reachable instructions, fifteen
calls, thirteen local branches and two RETs. Five preceding/twelve following
INT3 bytes, full-PE pointer/fixed-control and neighboring canonical-control
review find no external interior entry. Startup pointer fields42EBD3/42EBDC
reference its entry. Preserve its global scene snapshot, separate ASCII failure
cleanup, mode3/update-chain failure tail, continuing null-format error path,
file/memory archive split and ignored document/workspace results. Its current
borrowed callback prototype remains a source obligation. ASCII initialization
401090/391 is the next missing real dependency, not a stub to add.

Its two draw-chain callbacks are now complete normal-COFF exact:4014D0/9 and
4014E0/7, each with its actual sole REL32 and current cold source/tool/target
receipt. Ordinary one-input fastcall forwards context, selector0 where present
and each actual callee's EAX result. The observed draw targets consume two stack
arguments/RET8 and one/RET4; no unused register formal or constant return is
introduced. Separate attested spans and independent straight-line/control/
pointer review add reviewed boundaries and indeterminate origins. An unaligned
rdata4A977D entry-value pattern is not established as a pointer. See
[full callback contracts](ASCII_DRAW_CALLBACKS.md). The340/101-byte drawing
bodies and391-byte initialization remain separate source obligations.

## Exact sound-manager resource release

[ReleaseSoundManager](SOUND_MANAGER_RELEASE.md)00453500 now cold-compares its
complete275-byte primary PE/MAP/PDB contribution with all25 linked fields and
zero differences. Its reviewed94-instruction boundary and indeterminate origin
remain unchanged. The actual close-prepared154/all4 and stream-stop129/all1
support owners also remain completely zero-difference in this producer.

Free/null the global soundtrack records, release/null sixty effect buffers,
then free/null forty-nine raw effect slots. Only if the global device owner
exists, kill timer1 on HWND+C, close prepared music, clear the borrowed device,
Stop the unguarded silence buffer and release/null it, re-check/delete the music
controller, re-check/release/delete the device owner, and free/null sixteen
loaded-music allocations at+18C0. Leave playback aliases at+1900 and other cache
metadata alone. The actual caller writes stop state2, waits through
StopSoundManager and only then calls release; this owner does not join those
workers itself. Preserve Setup's timer0 versus Release's timer1 arguments.

The direct manual owner-release/delete source gave274/275/all25/full81 with1
missing byte. Moving the capture into the null-test block changed nothing.
Ordinary inline `DeleteDeviceOwner` naturally begins the saved object's lifetime
after the parent null test and recovers the exact native EAX-test/ESI-snapshot
sequence. Keep the fresh owner reload after virtual controller deletion and
the same object across its device release and scalar delete. Select only
`release-sound-manager` after its separate TU edits; no unrelated historical
cohort was replayed and no runtime equivalence is claimed.

## Typed laser rectangle-contact overrides

The three 278-byte `Slot24` owners (line 0042AA60, infinite 0042C080, curve
0042E5B0) now have complete source. Their actual interface is ECX receiver,
stack position pointer and float radius, RET8. This replaces the two opaque
integer words in the base and all three derived declarations. The base method
keeps its physical five-byte return-zero owner. All 21 accepted base-default
owners from its affected TU cold-compare exactly; unrelated header cohorts
were not rebuilt. Concrete vtable references are 4A0678/4A0728/4A06D0 and their
reviewed boundaries/indeterminate origins remain unchanged.

Subtract the laser position, rotate XY by negative angle with independently
float-rounded sine/cosine, then form lower/upper bounds by subtracting/adding
the radius. Reject ordered lower-X > length, lower-Y > half width, upper-X < 0,
or upper-Y < negative half width; otherwise return 2. Width/length are +70/+6C.
There is no corner-distance refinement, state transition, negative-size clamp
or extra NaN rejection. The radius-expanded rectangle accepts its boundary.
Z follows the source vector projection rather than an invented zero; the
generated machine owners eliminate all Z reads/writes. Native observations
establish XY consumption, not a new third-coordinate caller obligation.

Scalar bounds initially gave 292-byte COFF. Vector operators recover the
separate stored bounds and native float precision boundaries. Three-component
vector storage plus the double negative-angle local narrowed through the float
math entry points recover the native 24h aligned frame. The retained complete
primary PE/MAP/PDB owners are **278/278, all three linked fields bound, four
byte differences each** (+88/+94/+102/+108). All 100 instruction boundaries and
mnemonics agree; only the ordering of cosine/X and sine/Y input loads differs.
Operand commutation, product-promotion changes and free/member rotation helper
forms did not close these four bytes; a coefficient-object variant gave 29
differences and was discarded. No masked or numerical-equivalence acceptance
is granted. Product/runtime closure remains separate.

A later local-declaration-order review retains the same four differences.
One targeted `/fp:strict` check instead gives 308 bytes and a 64-byte-aligned
frame, rejecting that profile hypothesis. The original `/O2` recipe/source
remain restored; no algebraic equivalence or forced spill is accepted.

## Host counters and quantized reference input

`ResetSessionHostTimedAnimations` (00421430) is cold complete 126-byte primary
PE/MAP/PDB exact with all four fields. Snapshot the host singleton, signal
event1 to the IDs at +6CAC/+6CB0, clear flag200h at +6D18, then use the existing
lazy `SceneVmTimer::SetFrame(-1)` operation at +6D1C. Its conditional timer
initialization and scale binding are part of the exact comparison. The genuine
event service/lookup context naturally retains the native BX event argument;
no register-forcing declaration is used. The identified caller is 4227F7 in
the still-unsourced 989-byte owner 004227C0. Original nominal ID roles and
authorship remain open; boundary/origin review is retained.

`UpdateSessionHostLives` (0041CE60/210) and `UpdateSessionHostBombs`
(0041CF40/213) now have complete natural source over the existing host's first
and second arrays of eight VMs (+10/+25B0, stride4B4). Notify the first `active`
entries with 2; if an array slot remains, notify it with the signed low word of
`fragments + 7`, then notify the rest with 3. Negative active counts skip the
first loop but still select slot0; counts beyond eight are not clamped before
the first loop. Call the current VM callback before overwriting its event word.
The callback receives the sign-extended short in EDX and VM in ECX; it is not
an interpreter-execution request.

The new inline `SceneAnimationVmView::Notify` expresses that actual operation
without adding storage or a vtable. The separate physical 25-byte private copy
0040D6E0 still needs its real record-update caller context; the inline source
alone does not claim that owner's codegen. Native counter boundaries/origins
remain reviewed/indeterminate. Complete primary PE/MAP/PDB owners are 210/210
and 213/213 with exhaustive empty field lists and 21/24 differing bytes, all in
the fragment-slot address/event scheduling block. Normal COFF and a linked
context with the genuine `SpendSessionBomb` caller give the same frontier.
Named event temporaries, direct argument expressions, signed addition and
free/member Notify forms did not close it. Updating the fragment parameter
itself gave a 209-byte life owner and was discarded. No fake callback or callee
binding is substituted; the older bomb-spend recipe is unchanged.

A later indexed postincrement spelling reproduces the native fragment address
and event-value allocation, but advances the index before the callback rather
than after it: the complete life owner remains 210 bytes with 12 differences.
An inline helper returning the next slot retains the original 21 differences.
Both experiments were discarded; the original source cold-compares again with
21/24 differences. The movement narrows the issue to evaluation order and local
liveness rather than a different VM layout or event contract.

The counter frontier is now closed: both complete primary PE/MAP/PDB owners
cold-compare with zero differences and exhaustive empty linked-field lists.
Capture the fragment VM reference **before** computing the short event value;
then invoke its live callback, advance the local index and publish the event
word through the captured VM. Capturing the VM after conversion, even with the
callback/index/store sequence expanded explicitly, retains the original21/24
operand/scheduling differences. Capturing first recovers native EAX fragment,
EDX host, ECX offset and the full instruction stream without changing the ABI,
header, compiler profile or other callback users. The first/full-slot loops
still use the shared inline Notify operation. Existing boundary review and
indeterminate origin attribution remain unchanged; product/runtime gates are
separate. Replay only `update-session-host-lives` and
`update-session-host-bombs` after edits to this TU.

The rectangle-contact rotation's by-value input variant also retains the same
four operand differences as the const-reference source. It was discarded;
the maintained rectangle source is unchanged.

`SetQuantizedSecondaryReferencePosition` (0043ADD0/110) now has complete source
for the inverse input path: copy two signed integer words to +988/+98C, restore
float XY at +97C/+980 with double 1/128, and assign the eight refresh cells to 1.
The sole identified caller at 43C6DD supplies a pair at record+30 and reloads
the global after the call, rather than consuming a return value. Z is untouched.
The natural stdcall source acquires the observed private ECX input in LTCG.

The full retained owner is 110/110; both fields bind uniquely in the full
diagnostic and 52 bytes differ. The coefficient is at native offset30, candidate
24; the strict linked field-layout gate rejects it. Integer/float/refresh store
scheduling is the same open issue as the earlier 133-byte quantizer at412570.
Moving refresh or restoration to inline helpers does not fix it; pair aggregate
copies give 130 bytes. Strict floating mode leaves the same schedule; one
size-optimization check gives 108 bytes and an incorrect EAX input. Both profile
experiments are discarded and `/O2` restored. No volatile access, fake ABI or
masked field replay grants exact credit.

## Bomb-stock reset and counter caller boundary

`ResetSessionBombStock` (00422F60/37) now has complete source and a cold exact
primary PE/MAP/PDB comparison with all four linked fields. The ordinary pointer
argument is assigned native EAX by LTCG; no private-register declaration is
used. Its actual caller in00436BA0 loads the settings singleton before the call
at00436F0F. The independent probe preserves a variable pointer input rather
than specializing the body to that singleton.

Write2 to the **passed** settings' bomb stock at+60, leave fragments+64 alone,
and refresh the host only when the host singleton is nonnull. The refresh
reads both stock and fragments from the **global** settings owner, which is a
separate source obligation even though the identified caller passes that same
global. It calls the actual now-exact213-byte host bomb display provider with
three stack arguments; neither the provider nor the singleton check is replaced
with an invented return. Full37-byte boundary review and indeterminate origin
are retained; this result adds no runtime or whole-product claim.

## Stock acquisition and fragment exchange owners

`SessionStockAcquisition.cpp` supplies the complete four adjacent owners:
`GrantSessionLife`00422CE0/76, `AddSessionLifeFragments`00422D30/64,
`GrantSessionBomb`00422DD0/56 and `AddSessionBombFragments`00422E10/112.
Their existing settings fields are signed stock/fragments at+58/+5C and+60/+64.
Native inputs are EAX settings for each owner, plus ECX amount for life
fragments; all return without stack arguments. Ordinary meaningful pointer/
amount declarations retain those logical inputs rather than inventing register
parameters. The sole identified pickup caller00425C20 supplies those real
inputs at426BC5/426BDE/426BF7/426C10. Boundary reviews and indeterminate origin
classifications remain unchanged.

Life acquisition increments and caps at8. The non-clamped path queues sound18
and dispatches the actual host event4/value0 before refreshing the life display.
Bomb acquisition increments and caps at9, queues sound48 only when not clamped,
and refreshes the bomb display. Neither acquisition adds a null-host guard.
Life fragments accept a variable amount; the actual bomb-fragment owner adds2.
Negative amounts and stored counters are not normalized.
When starting stock is at least9, either fragment owner clears its fragment
word and returns **without** a display refresh. Otherwise reaching5 fragments
clears the entire word and awards exactly one stock, discarding excess instead
of looping or preserving a remainder. The successful exchange refreshes inside
the award operation and then again at the fragment owner's common exit.

Like the exact bomb reset, these owners modify the **passed** settings but
read stock/fragments from the **global** settings at each display call. Do not
cache the global fields across sound/event/award calls, collapse the two
refreshes, replace signed thresholds with unsigned clamps, or infer a portable
arithmetic contract from VC9/i386 codegen. No canonical data, product or runtime
parity is established by source presence.

The retained producer includes the real event dispatcher and its independent
VM/factory inputs, plus the unmodified sound producer and an independent sound
input. Without the real dispatcher, life acquisition was71/76; supplying it
recovers native ESI host/EAX event and76/76, but shrink-wraps ESI around the
success arm instead of the native common save/restore. Life fragments remain
61/64 with the native four-byte scratch slot's push/pop absent. Do not invent
padding, a volatile local or a fake argument to fill either frame gap.

Current complete cold results, with every candidate field role-bound:

| Owner | Candidate / native | Fields | Full differences |
| --- | --- | --- | --- |
| GrantSessionLife | 76 / 76 | 7 / 7 | 36; fixed field layout rejected |
| AddSessionLifeFragments | 61 / 64 | 5 / 5 | 58, including3 missing |
| GrantSessionBomb | 56 / 56 | 5 / 5 | 1 at+20; strict full comparison |
| AddSessionBombFragments | 112 / 112 | 9 / 9 | 1 at+51; strict full comparison |

Both bomb owners differ only in B9/BA: the actual sound provider receives ECX
instead of native EDX. Both are still rejected, without masks or exact credit.
The sound support itself remains134/135 with all9 fields and114 full differing/
missing positions. The new actual callers alone do not repair its ABI or loop.

Preserve the bomb stock snapshot read on entry to the fragment owner. Its
exchange body increments and publishes that snapshot before the sound request;
re-reading the stock in a shared award call does not recover the native cache.
With ordinary `/Ob1`, that call stays out of line. A private shared inline award
operation and a main-TU-only `/Ob2` check both recover the two display calls but
give the same109/112 owner with108 full differences: ECX holds9 rather than the
entry stock, and the code increments the memory field instead of the cached
value. Both forms are discarded. The retained source expresses the observed
snapshot and exchange directly under the unchanged `/Ob1` profile; it needs no
new shared header or register convention. Select all four acquisition units
when changing their TU; do not replay the historical sound/VM cohort merely
because this graph uses those unchanged providers.

### Recover the actual stock sound-call boundary

The native sound producer already has its reviewed two-input fastcall
declaration, with the sound ID in EDX and an ignored context in ECX.
At the successful stock-award calls, ECX holds the updated stock count.
Use that captured count rather than the one-input compatibility wrapper
or a new artificial ABI. The constant-zero context control emitted an
extra two-byte ECX clear; the captured-count source restores the observed
call sequence. Retain the existing independent normal-COFF ABI anchor.

In the complete fresh selected cold graph GrantSessionBomb and
AddSessionBombFragments are **56/56 and 112/112 exact**, with all five
and nine native fields and zero differences. The prior one-byte
sound-register discrepancies are resolved. GrantSessionLife remains
76/76 with seven linked roles but shifted field offsets; the fragment
owner remains 61/64. Neither receives exact credit. The separate score
caller graphs have not been rebuilt.

The focused real-CRT bomb fixture executes the actual stock, sound
queue and host-counter providers. Six cases cover a grant and clamp,
fragment accumulation/exchange, the cap early return, discarded
excess fragments, distinct passed/global settings, one queued sound
and one or two complete host refreshes. The existing actual score
fixture also passes with the updated sound-context observation.

## Complete memory-file seek source

`PbgMemoryFileView::Seek` (0044CE10/109) now has its missing definition in a
separate TU. The two real table references are 4A23EC/4A2434. It uses the normal
ECX receiver, stack signed offset/unsigned origin, AL result and RET8.

Origin 0 accepts only nonnegative offsets strictly below length; origin 1
requires signed `(buffer + length - cursor) > offset`, without a lower-bound
check; origin 2 accepts nonpositive offsets whose unsigned absolute magnitude
is strictly below length. Thus set-from-start rejects EOF while seek-from-end
accepts EOF for a nonempty file. Negative current-relative offsets are not
clamped. The explicit unsigned subtraction preserves the native INT_MIN NEG
bits without relying on signed overflow. Failure leaves the cursor unchanged.

The retained complete primary PE/MAP/PDB owner is 113/native109, has no linked
fields and 17 full differing/extra positions including four extra bytes. The
actual member address is exposed by the probe because native tables publish
it; no sole-caller private receiver is substituted. Native saves ESI before
the first switch branch and shares one failure return; candidate shrink-wraps
the save and duplicates the case-0 failure exit. Positive/break-only and common
goto forms gave 120 bytes; the CRT `abs` form gave 134. All are nonexact; the
retained guarded source is 113 bytes in both normal COFF and LTCG. No source
semantics or original-runtime parity is claimed from matching size or a partial
comparison; the strict native-size gate remains closed.

## Duplicate-body owners, trace hooks and standard-ABI leaves

A masked byte-signature scan (relative calls and absolute data/immediate
addresses zeroed) finds unsourced or nonexact bodies identical to an exact
owner. Each copy keeps its own native owner and caller family; identical code
does not merge ownership. The linked recipe uses `/opt:noicf`, so copies stay
distinct even in one TU.

- The paired x87 polar primitive (push ECX, FSINCOS, RET8) is the inline
  `__asm` form already exact at 0040D640, not C `sin`/`cos`. It closes the
  seven earlier FCOS/FSIN frontiers (004108E0, 00427D00, 0043ACC0, 0045D890,
  00465390, 00469270 and the RET12 ellipse 0041C9D0) and three new copies
  (004092F0, 0040D4D0, 004393D0). The eleven exact consumers that link those
  sources replay with zero differences.
- RET-only callees that still receive format arguments are empty `__cdecl`
  trace hooks: snapshot/scene 004319E0, sound queue 00454B00 and music stream
  00466E90. They live in a separate TU: existing exact contexts link them as
  unresolved anchors, and defining them there would let LTCG drop the calls.
- Line/infinite laser vtable slot 10h (004A0664/004A0714) are `return 0`
  overrides of `Unlink`, not the base unlink body.
- Other exact copies: wrapped angle difference (004087B0, 0040D4F0, 0043ACE0),
  chain pauses for the distortion gate and owner 4510 (0040D990, 00431EA0),
  the secondary-actor playfield test 0041C780, and singleton releases of
  owners 43C4/4524 (00406BD0, 0043DDF0) in the actual lower-cleanup context.
- RTTI names the runtime worker `ThreadInf`; 0044D110 is the deleting
  destructor of `D3DThreadInf : ThreadInf`, whose implicit destructor stores
  only the base vtable before the private ESI `Stop`.

Standard-ABI leaves without private callees compile as normal COFF:
meter reduction 00439440, stage-variant advance 004217E0 (signed comparison
of the unsigned variant), master slot scan 00449F20, the three-chain pause
0044A0F0 and the extent-aware playfield tests 00409900/00409970.

`FirstMusicBuffer` (004662F0) is the DirectX sample `GetBuffer(DWORD index)`
after LTCG propagated the constant index 0: native `cmp count,0; jbe` is
`index >= bufferCount`, not a signed `count > 0` test.

Open frontiers from this batch:

- Score publication 00431B30: natural local-score forms compile to 31 bytes;
  native copies the score from ECX to EAX before the high-score compare (33).
- Arc shot update 0043AB60 (table 4AEBE8): an inline velocity-to-polar helper
  reproduces the native reload and single float rounding, but native also has
  an 8-byte aligned frame (133/141). `atan2f` in LTCG produces the frame but
  adds a second rounding. No flag sweep was attempted.
- `QueueMenuSound` 00453D90 is native `__fastcall`: ECX is an ignored context
  and EDX carries sound. Its isolated source overload now has the right ABI and
  a135-byte complete PE/MAP/PDB extent with all10 linked fields. Strict replay
  retains9 bytes: native copies EAX to ECX before the append ID store, while
  the candidate copies afterward. Existing one-argument source calls still use
  a stdcall adapter; recover real caller contexts before migrating them. See
  [sound enqueue](SOUND_ENQUEUE.md).

## Gameplay scene startup and record wall bounce

`InitializeGameplayScene` (0042EB10, RET4 stack scene) is exact only with its
actual creator `CreateGameplayScene` and independent chain-registration
callers in the link; with the startup as the sole caller LTCG passes the scene
in EBX and constant-propagates both chain priorities. The worker start
(Stop, entry, active, stop flag, `_beginthreadex`) is inlined here; an
out-of-line private copy exists at 00464CB0. The loader thread procedure
0042E9B0 is outside the provisional inventory. Its two fastcall chain thunks
0042EF70/0042EF80 are exact. The ESI loading bodies 0042EEA0/0042EF00 remain
open: `CaptureRuntimeSurfaces` and `CreateSceneAnimationVmId` need contexts
that give them their native EAX/ECX register arguments.

The record update 004099E0 dispatches the control-flag handlers 0040B670 to
0040C480 with each record in a different register (EDX, EAX, EDI). Those ABIs
come from the real caller. The 400h travel worker at 0040C480 uses that EDI
context and projects normalized rays from the record to the four sprite-expanded
field corners on both axes of its heading. Keep the two ordered half-plane
reductions separate. A corner directly ahead belongs to both; an outside
record missing a forward corner on at least one side completes immediately. See
[record tick](SESSION_ACTOR_RECORD_TICK.md#control-400h-offscreen-travel).
The wall-bounce helpers are an exception: top and
bottom (0040BE50/0040BE90, ECX) and right and left (0040BDE0/0040BD70, ESI)
are exact with a small probe. Timed control 4 holds the replacement speed,
count, limit and wall mask (1 top, 2 bottom, 4 left, 8 right, 10h count only).
The bounce context must link `AngleMath.cpp` as a normal object; under `/GL`
LTCG stores the pi literal in AngleMath's internal `kPi`, leaving no public
symbol to bind. Native shares that storage at 004A3CD8.

## STL instantiations and second leaf batch

The game's own COMDAT copies of VC9 `std::basic_string<char>` members
(destructor, `_Tidy`, `_Eos`, `erase`, three `assign` overloads), `std::bad_alloc`
(message and copy constructors, deleting destructor) and
`char_traits<char>::_Copy_s/_Move_s` (0044D280-0044F180) are exact as normal
COFF from a plain explicit instantiation `template class
std::basic_string<char, ...>;` in `src/StlStringInstances.cpp`. No forcing
helper is needed. The prebuilt library copies near 004916BF/0046C9CF remain
distinct excluded owners. Two members remain open:

- `std::_Allocate<char>` 0044F0A0 ends in `RET4`: LTCG dropped the unused
  pointer parameter and made it callee-pop. A probe-only caller instead gets an
  ECX count with constant-propagated range knowledge.
- `_Copy` 0044EF10 is split by the provisional inventory into body, two catch
  funclets and a continuation (0044EF91/0044EFBE/0044F027). A single COFF
  symbol cannot be compared against those partial owners.

Second leaf batch (all standard ABIs):

- Loops whose index only addresses records (`records + i`) compile to the
  native signed pointer bound (`cmp ptr, end; jl`) by strength reduction, as in
  the exact `StopSessionSoundEffects`. The new resume loop 00435670 follows it.
- Inline timer setters: the master frame reset 00421C60 is exact as COFF.
  The contact grace setter 00406F60 loads its frame argument before the
  initialization test only in LTCG codegen, so it is a linked unit.
- Six explicit byte tests (0043F180) are not a loop: VC9 does not unroll the
  loop form.
- Curve laser controls: records at +84h+34h*n are timed controls (timer,
  magnitude, angle, vector, duration, limit, count), consistent with the
  constructor's timer clears; flags are at +430h. `Slot50` (0042D980) is exact
  when the timer is re-read through the object; a local reference lets LTCG
  reuse ESI after the call. `Slot30` (0042D800) now matches all 137 bytes and five linked fields:
  publish `AddAngles` through the actual stored angle and reload it for
  `SetPolar`, retaining the captured rounded speed. Both control fixtures pass;
  see [the turn/wait checkpoint](LASER_FAMILY_INITIALIZATION.md#match-the-curve-turn-control).
- The 43C4 selection follow-up 00406ED0 keeps a native one-word frame and an
  explicit `case 0` test that natural switch forms do not reproduce.

## Laser family vtable slots

Line/infinite drawing slots `LaserLineInf::Slot0c` (00429AF0) and
`LaserInfiniteInf::Slot0c` (0042B100) are now cold complete 182-byte primary
PE/MAP/PDB exact, all 12 fields each. `LaserDrawing.cpp` adds 32 then 192 in
double precision to X, 16 in double to Y, and copies Z. The first VM receives
`AddAngles(angle, float(pi/2))` in rotation Z and flag4 before drawing. Draw the
second VM only when physical float +78 equals zero; NaNs skip it. Both VM bases
and the constants/calls/global accesses remain independently bound.

The first direct-member source already had 182 bytes but did not retain the
first VM base across `AddAngles`, shifting the instruction/field layout. A
normal local VM pointer, used for rotation, flags and drawing, recovers EDI's
real liveness and the complete native schedules. The context includes the
actual drawing service and its existing fogged/world/primitive graph, plus
normal non-GL AngleMath/SecondaryScriptMath support; no private ABI declaration
is substituted. Drawing-service exactness and full product/runtime parity
remain open. Curve slot0C (911 bytes) remains unsourced.

Native vtables: line 004A0654, infinite 004A0704, curve 004A06AC. Base
defaults are exact in `LaserDataDefaults.cpp`. "Open" marks overrides that are
still unsourced or nonexact.

| Slot | Line | Infinite | Curve |
| --- | --- | --- | --- |
| 00 | 428B00/1604 open | 42C1A0/179 open | 42D030/1712 open |
| 04 init | 4287C0/758 source | 42AB80/543 source | 42C3F0/815 source |
| 08 | 429610/1233 open | 42ADA0/852 open | 42C770/1327 open |
| 0C | 429AF0 exact | 42B100 exact | 42CCA0/911 open |
| 10 Unlink | 429BB0 exact | 42B1C0 exact | 42C720 exact |
| 14 Transition | 42A800 source | 42BD90 source | 42E3E0 source |
| 18 | 429BC0/1583 open | 42B1D0/1395 open | 42D9C0/1336 open |
| 1C ApplyArea | 42A1F0 source | 42B750 source | 42DF00 source |
| 24 | 42AA60/278 source | 42C080/278 source | 42E5B0/278 source |
| 2C | 429520/231 source | base | 42D890/231 source |
| 30 | base | base | 42D800/137 open |
| 34 | 429400/279 source | base | 42D6E0/279 source |
| 40 | 429150/677 open | base | base |
| 50 | base | base | 42D980 exact |

The 182-byte drawing siblings are exact; the 278-, 231- and 279-byte rows
remain sibling frontiers. Control slots follow the timed-control layout in
[STL instantiations and second leaf batch](#stl-instantiations-and-second-leaf-batch).

## Complete laser line initialization before live concrete splitting

Actual4287C0/758 now has complete nominal `LaserLineInf::Slot04` source. Cold
primary PE/MAP/PDB candidate673 decodes completely, all16 fields uniquely bind
with native target multiplicities, and full729 differing/missing positions include
85 missing bytes. It is not exact. Same-context VM107/Reset315 and preserving
bind185/selector59 providers independently replay fully exact; genuine Stage
member arrays preserve the VM constructor's real address-escape ABI. Sound is
168/native164 here. No whole-owner or runtime credit follows from lower matches.

Copy the full1E8 input before VM work; retain descriptor snapshots+450/+452,
first preserving bind, second reset bind, bind execution then callback/event2/
execution ordering, exact flag masks, protection time30, optional x=0 sound,
other timer resets and live copied motion inputs. Second VM tail16 writes occur
before reset binding and are cleared unless scripts set them; do not restore
them afterward. Velocity z+64 and first base timer+14 stay untouched. Nominal
initializer/concrete dispatch is still unexecuted. The line transition and
actual area owners are now supplied, and4286F0/95 is exact. Other concrete
virtual/data owners remain prerequisites for live split execution; see
[full initializer contracts](LASER_LINE_INITIALIZATION.md).

## Exact preserving binding and newly discovered laser sprite selector

Actual4287C0 first requires454EE0 preserving binding and selector428AC0. Both
now have full exact source: linked-PE185 with all4 fields, and normal-COFF59
with both descriptor DIR32+4 fields. Selector428AC0 was a label omitted by the
old function inventory; actual line/infinite initializer address stores establish
its genuine59-byte/16-instruction boundary and ECX VM/EDX sprite callback ABI.
Focused ledgers add that owner, with origin indeterminate and no interior refs.

The preserving binder retains the VM, captures one script pointer for both
start/instruction, resets real timer state, executes and only then reloads renderer
for its counter increment; null script/busy file clears all4B4 bytes. Separate
assignments gave194 rather than185 due pointer-table reloads across VM writes;
the native single capture is a natural chained assignment. This is distinct
from reset-capable454D10. Selector uses signed descriptor/variant words+450/+452,
negative first mapping means identity, otherwise a17-by-3 sprite mapping within
the0D0h descriptor row. Flattening51 values yielded52 bytes/one field; the actual
triple layout yields full59/two fields. Canonical descriptor table extent/content
and nominal family dispatch remain open; complete4287C0 source is supplied above.
Actual ANM/CRT
examples pass preserved state, both timer branches, real selector/sprite binding,
identity and complete null-script/busy-file clears using synthetic descriptor
input rows; no canonical-data or concrete-family closure follows. See
[full contracts](LASER_LINE_INITIALIZATION.md).

## Exact laser base/line construction and actual RTTI hierarchy

Native Complete Object Locators, TypeDescriptors and hierarchy records now prove
LaserDataInf and its direct LaserLineInf/LaserInfiniteInf/LaserCurveInf children.
Vtables4A05FC/4A0654/4A0704/4A06AC contain21 entries through+50. Original member
types, authorship and production TUs remain separate unknowns. The compiler's
genuine base table binds all21 actual base methods in native order; these actual
empty/zero/unlink entries all replay cold normal-COFF fully, with zero relocations.
They are never used as substitutes for a missing concrete override.

Base427EC0/123 is complete linked-PE exact with all3 fields and actual ESI this.
Implicit timer construction precedes memset454h, which clears the vtable too;
only timer+14 resets to frame-1/canonical scale/flags1. Line428520/62 is complete
linked-PE exact with all5 fields and actual EAX allocation input. Its member
extension clears1E8h before two actual VMs+63C/+AF0, giving the fullFA4 allocation.
The required base123/all3 and normal ECX VM107/all1 relocation are independently
exact in this selected line context. Entry/boundary/origin/raw-interior review
found no interior candidate; origins remain indeterminate.

Retained failed contexts: ordinary base126; outlined line extension51; expanded
line62 with six private-register differences; normal VM plus /EHsc produced
line121 with unwind handling. An actual new-expression caller, normal VM support
and the selected line profile without /EHsc recover the observed boundaries.
No fake register declarations or manufactured self returns are used. Actual-base
CRT examples pass poisoned full storage/guards, cleared vtable, timer state and
middle/tail unlink, preserving this node's links/state. Concrete family dispatch
and original/reconstructed equivalence remain open. Next supply real4287C0 line
initialization, nominal override integration and area providers before4286F0.
See [full constructor contracts and recipes](LASER_CONSTRUCTION.md).

## Session area-provider prerequisites and duplicate geometry owner

Raw vtable slots bind 4A0654/4A0704/4A06AC+1C to actual
42A1F0/1537,42B750/1594,42DF00/1240. Adjacent278-byte functions are different
slots. The first two actual area services split through real constructor428520/62
and base427EC0/123 (both now exact); the node service uses42E820/93. This is the dependency order
before the actual dispatcher list caller4286F0/95, which sums slot+1C results.

`SessionObjectGeometry.cpp` now supplies that distinct42E820 owner. Complete
cold normal-COFF93, all four canonical constant DIR32 and all bytes are exact,
following full boundary/origin/caller/raw-interior review. Its actual ECX/two
float stack words/RET8 body is identical to separate40D560, but this does not
establish an original shared TU or authored origin. Native node-area callers use
half extents32. Real-CRT edge/interior and x/y-NaN examples pass both actual source
predicates. Preserve origin indeterminate, pending real split construction and
full area-provider/actor execution. See [contracts](SESSION_RETAINED_ANIMATION.md).

## Exact session-object transition list services

The complete actual 428670/121 and 428750/47 list services are now exact in
`SessionObjectListServices.cpp`. Cold normal-COFF replays both reset-service
DIR32 fields; primary linked-PE PE/MAP/PDB ownership and exhaustive sole DIR32
replay accept the filtered service. Every byte matches, following native
boundary/origin/caller and full raw interior-reference review. Origins stay
indeterminate. No helper fixture or altered callee ABI supplies the virtual work.

The reset includes state1, lazily binds or preserves timer+438 scale/flags,
resets to frame -1, captures the virtual target, clears protection and calls
(1,0); return0. Capturing the virtual target before protection assignment removes
12 initial scheduling differences. Filtered transition skips state1 and returns1
without adding callback results. Its ordinary COFF body is58, but a natural LTCG
probe recovers exact47 with actual emitItems EBX/respectProtection EDI and RET.
Dispatcher call sites 4187BB/41882E pass (1,0)/(0,0). Both save next+8 before calls.
Actual-provider list/timer/item/effect examples pass in both lock branches.
Next follow the distinct slot+1C providers required by 4286F0, then its caller
and remaining session/factory owners. See [contracts](SESSION_RETAINED_ANIMATION.md).

## Infinite/curve initialization and exact curve sprite selector

Both actual virtual Slot04 owners now have complete nominal source in
`LaserFamilyInitialization.cpp`: infinite42AB80/543 ->482 bytes/all13 fields,
curve42C3F0/815 ->736/all16. Full514/786 differing/missing positions retain
61/79 missing bytes; neither is exact. Same-context base123, constructors73/62,
VM107/Reset315, preserving185 and selectors59/19 independently replay completely
zero-difference with every field. The infinite descriptor displacement is an
indexed DIR32 and is included in the exhaustive field list.

Infinite copies208h, uses state3/unknown010=1, shared line descriptor selector,
leaves timers/velocity alone and overwrites+80 with input ID after VM/sound/
position setup. Curve copies1E0h, uses state2/unknown010=2, mallocs nodeCount*56
then*20, initializes complete20-byte position/angle/speed records and sets
protection30/second timer-1 before final motion/polar. No new[], safety clamps,
extra zeroing, old-buffer free or substituted base override is introduced.

New callback42E6D0/19 was absent from the inventory: complete cold normal-COFF
exact with zero relocations, full boundary/origin/sole initializer literal use
and raw-interior review. It returns signed owner+452 variant+480 through the
real fastcall selector API, ignoring descriptor/incoming sprite. Actual ANM/
real-CRT binder/interpreter examples pass both timer states, variant-472 ->8,
ignored incoming values/descriptor and signed-short extremes. No native-family
construction or canonical descriptor-data claim follows.
Continue the remaining dispatcher direct consumers, starting scoped owners
40CAA0/312 ->40CF60/717 after actual receiver/contract review; preserve concrete
virtual/data execution as R06 work.
See [full contracts](LASER_FAMILY_INITIALIZATION.md).

## Exact session area list caller

`ApplyAreaToSessionObjects`4286F0/95 is cold complete linked-PE exact: full primary
PE/MAP/PDB identity, sole master DIR32 and every byte zero-difference. The natural
caller retains actual center ESI and radius/flags/protection stack words/RET12.
Capture first, copy center raw bits to manager+470, save each next+8, skip only
state1 and sum the real slot+1C result. Per-node saved next is not a snapshot of
the entire list. An initial float-field assignment spelling produced95 bytes/
15 differences with FPU loads/stores; aggregate copy restores the native raw
moves. All9 actual call sites and full boundary/origin/raw-interior review
pass. Actual real-CRT empty/state1/raw-center/guard examples pass without a
callback or native-family vtable fixture; live native-family execution stays
open. No exact credit transfers to the three area providers. See [area](LASER_AREA.md).

## Actual session laser factory source and caller frontier

`SessionLaserFactory.cpp` supplies the full428450/208 owner through all three
real constructors and virtual initialization. Signed capacity<256 precedes
serial increment/clamp; invalid family consumes a serial without allocating.
The new node ID/previous/last->next/count/last are published before Slot04, and
the captured manager live serial is returned after the callback. Cold complete
primary217/native208 has all7 fields uniquely bound; full87 differing/missing
positions include9 extra bytes. Settings remains stack/RET8 versus native EDI/
RET4, and the candidate reloads last instead of native caching. No exact credit.
All five actual bound constructors in this same context replay fully exact:
base123, line62, infinite73, curve62 and normal ECX VM107 with all3/5/6/5/1 fields.
The real infinite543/curve815-byte initializers now have source and full
nonexact frontiers below; other concrete virtual/data owners still prevent
family/runtime closure. Revisit the
factory ABI in genuine callers after dispatcher source, without fake register
parameters. See [construction/factory contracts](LASER_CONSTRUCTION.md).

## Remaining laser family constructors before the session factory

Actual infinite428560/73 and curve4285B0/62 now have complete natural source
in `LaserFamilyConstruction.cpp` and cold zero-difference primary PE/MAP/PDB
comparisons, all6/5 exhaustive linked fields. Same-context base123/all3 and
normal ECX VM107/all1 also replay fully exact with actual allocated-EAX inputs.
Native RTTI, entry/RET/adjacency, sole factory callers and raw interior-reference
scans were reviewed; origin remains indeterminate. Infinite clears208h and
initializes extension+2C=8 before its VMs+660/+B14, leaving+65C untouched. Curve
clears1E0h before VMs+634/+AE8, leaving+F9C/+FA0 untouched. Native-family virtual/
data/runtime closure remains open. Next actual428450/208 uses all three real
constructors; preserve serial consumption on invalid family and publication
before virtual initialization. See [construction](LASER_CONSTRUCTION.md).

## Actual laser area bodies before the slot+1C list caller

Complete nominal line42A1F0/1537, infinite42B750/1594 and curve42DF00/1240
source is now in `LaserArea.cpp`/`LaserCurveArea.cpp`.
Cold complete1606/1537,1632/1594,1160/1240
comparisons bind all40/50/43 candidate fields (native42/49/43) and retain
full1489/1445/1116 differing/missing positions, including69/38 extra bytes and
80 missing bytes respectively. None is exact. All return the initial selected
count (RET16),
not void. Their item/ANM providers and genuine line new-expression are supplied;
other concrete virtual/data owners still prevent native split execution.
Line has inclusive16-unit sampling, flags bit0 and unconditional effects;
infinite has strict sampling, bit0 plus a second ordered distance test for
items, and radius32 effect clipping. Curve treats any nonzero flag alike and
processes every third node; its first-hole algorithm preserves later selected
islands rather than compacting every hit. Area+7C is separate from state+C.
Actual-provider real-CRT curve examples pass both locks, all first-hole paths,
flags2, unordered selection and full node record copies. Physical direct-call
inputs do not supply family construction or a native vtable.
See [complete area contracts](LASER_AREA.md) for all branch/data/publication
ordering, copied versus zeroed child settings and remaining acceptance gates.

## Actual session-object transitions before dispatcher list services

The complete slot+14 owners 42A800/604,42BD90/741,42E3E0/460 now have source in
`SessionObjectTransition.cpp`. The line body now belongs to nominal
`LaserLineInf::Transition`; the physical-view method only forwards and has no
native mapping. Cold complete candidate extents 583/689/450 have
29/32/24 uniquely bound fields versus native 28/31/24. Full 579/721/418 differing
or missing positions include 21/52/10 missing bytes; none is exact. The extra
line-owner field is canonical float 16 versus native retained double 16. Ordinary
inline and /Ob2 both left outlined helpers at 404/518/282; explicit expansion
restores actual lower-call boundaries. Original headers/TU/flags remain unknown.

All inputs are actual two-integer thiscall/RET8 contracts. Respecting nonzero
protection+44C returns zero without changing state; otherwise all three finish
with state+0C=1. Line owners sample at 8 then every 16 units and count all visited
samples. 42A800 emits off-screen effects; 42BD90 clips radius 16 but still counts
clipped samples. Both emit effects before eligible radius-32 type-9 items.
42E3E0 visits a captured 14h-stride node array+F9C with live count+470, processes
every third node, emits items before effects and returns zero. Signed short
scripts+47A/+4A6/+46E select twice the value plus 4. Preserve ordered boundary
rejection, live length/count rereads, genuine polar and real ANM/item providers.

Actual ANM/real-CRT examples pass both locks, protection, sampling/clipping,
signed script and node stride, item ring/velocity and mixed retained-constructor
list execution through all three real bodies. Synthetic input vtables do not
close native family construction or original/reconstructed runtime equivalence.
The following list-service package supplies exact 428670/428750; next follow the
distinct slot+1C dependency for 4286F0 and remaining factory/session owners. See
[complete transition contracts](SESSION_RETAINED_ANIMATION.md).

## Retained animation construction and actual virtual state

Both 41F900/732 and 41FBE0/180 now have complete natural source, reusing actual
ANM, lookup, record/master cleanup, destruction and settings owners. Complete
cold initial 663/native732 and 162/native180 primary PE/MAP/PDB owners have all
24/eight canonical fields; full 715/46 differing or missing positions include
69/18 missing bytes. They are not exact. A settings-TU /Ob2 caller context gave
182 bytes; changing to the earlier boolean-change spelling gave 192. Neither
hypothesis is adopted. See [retained construction](SESSION_RETAINED_ANIMATION.md).

Four creations are scripts 0..3 at layer 23 from runtime+588, not script 23.
Renderer snapshots are per pair; two real lookups per ID write+49C/+49D=16,
without a missing-ID fallback. Host publication and index/settings assignment
follow the complete constructor. Relative table offsets are loaded as part of
the new-expression arguments, after allocation. Actual ANM/CRT examples cover
both locks, field defaults, old-ID release, publication timing, settings
preservation/reset and real transitive cleanup. The following transition package
adds mixed-list source execution; the complete actor cycle remains open.

The+0C word is **transition state**, not the constructor's class-family selector:
42A800 and 42E3E0 store 1 at their tails, and 42BD90 does so at 42BE61. The constructor
skips state 1. Concrete vtables still lead to the real 604/741/460-byte providers.
Their item/ANM callees already have source; the paired 42E880/30 polar leaf is now
cold normal-COFF exact, zero relocations, after complete caller/boundary/origin
review. Preserve 42A800's complete 604-byte extent, not Ghidra's 601 instruction
bytes. These actual providers now have source and full comparison frontiers as
recorded above. Actual 428670/428750 call slot+14;4286F0 calls
slot+1C and sums results, so it is a separate service. Ghidra's float second input
for 42A800 is not evidence: integer input stack+8 is overwritten by the FST at
42A828 and reused as float scratch later. Native stack lifetimes govern types.

## Session actor-record cleanup chain

The actual retained-constructor chain 40D560/93 ->40C8B0/494 ->40D230/96 now has
complete source. Boundary predicate 93 is cold normal-COFF exact with four double
fields and ECX/two-float/RET8 ABI. Transition 291/native494 and sweep 95/native96
are fully owned/decoded with all five/three candidate fields bound; complete
comparison 478/53 differing positions includes 203/1 missing native bytes. Neither
caller is exact. See [UI/cleanup contracts](ACTOR_INSTRUCTION_UI.md).

This is the existing 9F8h actor-file record pool, not master actors or item drops.
Inside transition writes state 3 before callback; outside writes it after callback,
event and flags OR 8. Inside alone creates actual layer 23 ending animation and
resets its first timer. The sweep's guard uses distortion+78 values 96..99 and
flag mask 1, its filter treats any nonzero alike, and its range excludes the 2001st slot.
Real-ANM/CRT checks exercise an active final slot so an accidental extra visit
would be observable. Actual provider execution passes all bounded examples.

Next 41F900 ->41FBE0 remains source work. The constructor's virtual+14 loop must
also be traced through actual vtables 4A0654/4A0704/4A06AC and providers 42A800/
42BD90/42E3E0 before mixed-list execution can close. Original names and nominal
classes remain hypotheses; do not substitute base hooks or an empty-list result
for that gate.

## Instruction UI and retained-animation prerequisites

The [UI/cleanup package](ACTOR_INSTRUCTION_UI.md) supplies 421740,422C40,
43E250 and 414C60. The complete 69-byte coordinate cache is exact with all nine
fields. Corrected host publication is 52/native55 with four bound fields and 35
full differences; popup is 225/native225 with two bound fields and 119 differences;
master cleanup is 125/native350 with four bound fields and 343 differences,
including all 225 absent bytes. Equal lengths and complete source do not grant
exact credit.

Native 4615A0 uses EAX **layer**, ECX **position**, then stack file/hidden output/
script/flags. The older 421740 label mistook EAX 23 for a script. Actual 421740 is
script 0/layer 23, and 41F900 creates scripts 0..3/layer 23. The first draft and its
mirrored expectation were corrected by tracing the actual callee; that draft's
passing fixture did not prove native semantics. The general factory topic now
retains this physical ABI. No fake register declaration was introduced.

414C60 captures next before real animation interpretation, applies the native
eligibility mask/override, emits actual ending animation when script>=0, marks
bit01000000h without unlinking, and always advances the initialized master timer.
It uses existing ending settings, real factory and timer providers. Retained
constructor 41F900 still needs 40D560/93 ->40C8B0/494 ->40D230/96 first. Reuse the
existing 9F8h session actor-file records: the sweep visits 2000 of 2001 entries,
checks the distortion guard, and has no master-actor receiver. These are concrete
prerequisites for 41F900 ->41FBE0, not an unrelated adjacent-function queue.

## Instruction presentation and angle package

The next five direct owners now have source, with full cold comparison results
in [instruction notes](ACTOR_INSTRUCTIONS.md). Perspective selector 402410 is
separate from existing 406550: the real callee is 430A70 rather than 430910.
Its 62-byte candidate has eight receiver-register differences. Natural delete
emits the exact 21-byte 402F20 scalar deleting destructor, including EAX self;
the ordinary guarded void wrapper is a different contribution. Both angle
constructor 4061B0/20 and double-normalizing motion setter 408910/32 are exact.
Random angle 409310/63 is also exact with all six fields when its actual RNG
provider retains generic input and AngleMath keeps its real normal-COFF ABI.
Global-only RNG specialization instead yielded 54 bytes. The RNG result
concatenates pre-rotation halves; confusing those with saved rotated seeds
caused the first fixture expectation failure, corrected from native steps. Float-rounded double
pi and both float-rounding points are required. A raw apparent interior pointer
at 45328A is instruction encoding inside MOV 453289, not an exterior data entry.
The new driver exercises actual providers and Wine SDK math, with no owned
substitutes. Remaining pending animation/projection and drop/session/projectile
rows still precede the complete dispatcher; source presence is not product closure.

## Instruction host and object helper package

All seven follow-up helpers 4126F0/412720/4127B0/4128E0/412900/412960/41A680
now have complete natural source. Five have cold complete exact acceptance.
The distinct receivers are session host 43E4, distortion gate 43CC and intrusive
object-list owner 44F4, reusing existing lifetime projections. The 208h local
record constructor's actual default is 8.0f at+2C; the selected vector member
copies raw bytes at+460. Native threshold setup writes frameLimit and both
script pointers after the caller's lifeThreshold store/nonnegative check.
Distortion release remains 29 bytes with seven reordered byte positions;
threshold setup remains 26/native32 with stack limit versus native EDI/RET.
Neither receives exact credit. Natural direct indexed host writes recover 26
bytes where a pair reference generated 24. Complete contracts, failed hypotheses,
all fields and bounded real-CRT examples are in
[instruction notes](ACTOR_INSTRUCTIONS.md). The next queue is the actual
animation/projection, drop/session/projectile dependency register, then the
complete dispatcher and its genuine private-ABI callers.

## Master actor-ID lookup package

Both 412500/42 and 412530/39 now have natural complete source and cold exact
normal-COFF replay, including each master-global DIR32. Native caller and table
review binds actual opcodes 455/456 and two exterior callers at 43A870/44A743.
Zero ID returns before reading the master; missing pointer results remain
unchecked in both position consumers. A post-search node return recovers the
39-byte pointer owner; immediate return yields 36 bytes under normal COFF and
bounded LTCG. See [instruction contracts](ACTOR_INSTRUCTIONS.md). The next
412960 search belongs to session owner 44F4's intrusive object list, not this
master's actor nodes. Source presence and full-project completion stay separate.

## Actual actor instruction setup leaves

The [actor animation factory](ACTOR_INSTRUCTIONS.md) now supplies41C6A0 with
actual allocation, binding and primary-front publication. Its full cold174/
native181 candidate has all11 uniquely bound fields with native multiplicities;
private call registers and direct hidden-result publication remain frontiers.
Native first captures the unlock flag, then copies its local ID to caller output;
the candidate writes caller output directly before that test. Both do so before
unlocking, but this scheduling difference must remain visible. Real ANM/CRT
coverage includes both locks, negative layer retention, zero offset, list repair,
ID/counter wrap and cleared missing/busy publication. The selected output/test/
receipt families are removed after verification.

Latest actor instruction setup findings are in
[the dispatcher package](ACTOR_INSTRUCTIONS.md): both raw external-XY control
copies, pair timer reset, paired x87 polar operation and normalized motion tilt
are complete cold exact owners. Session settings+78/+80 assignment remains a
21/native19 register frontier; a bool temporary had introduced SETNE/TEST and
24 bytes. Preserve raw payload copies, pair timer+20, actual settings receiver,
and tilt normalization before its +28 store. The now-supplied41C6A0 publishes
primary front and writes the returned ID before releasing its runtime guard. Full raw
text and unaligned pointer review finds no exterior interior candidate for this
seven-owner packet. Completed selected setup output/receipt family is removed.

## Raw-artifact cleanup policy

The operator requested discarding historical evidence and rebuildable comparison
caches after the handoff. Old `.analysis/` paths below describe past experiments;
their reports, scripts, dumps and frozen summaries are no longer retained.
`build/` outputs and receipts were also removed as whole generated caches.
Findings remain in maintained source, recipes, ledgers, these notes and Git.
Cold-build a selected unit before a fresh comparison; do not refill every old
producer merely because its cache is absent. Private inputs, tools, Wine
prefixes, the analyzer project and operational Java configuration are preserved.

## Original 1.00b identity

The supplied Japanese `th12.exe` is 737,280 bytes, SHA-256
`d8d644d2e64957a3031b1a1399d0502e1ddaa5252d2c4e492770ad6717827628`.
The fixed thcrap database classifies this exact digest as original v1.00b. The
bundled Chinese `th12c.exe` has SHA-256
`15aeca37d7d4ec8089c5227b0871caba0b0d908b1c1d23365e6713ea7f0bd403`.
Both have the same size, so filename/size alone is insufficient.

## Historical compiler candidate

Direct PE parsing gives linker 9.0. Rich build 21022 dominates, with product IDs
131/132 and 138 present alongside linker/resource/library records. This supports
VC9 RTM, including normal C/C++ and LTCG compiler inputs, independently of TH10.
The existing pinned compiler candidate reports 15.00.21022.08. Original flags,
TU grouping, `/GL` ownership and link order remain unknown.

## Mapping and runtime dependencies

PE32 i386 image base is `0x00400000`; entry is `0x0046E81D`. The four sections
are `.text`, `.rdata`, `.data`, `.rsrc`, and relocations are stripped. `.text`
has 617,173 virtual bytes ending at inclusive `0x00497AD4`; use that size for
mapped-memory attestation rather than the 617,472-byte padded raw section.

Observed imports include DINPUT8, DSOUND, d3d9, **d3dx9_40**, WINMM, KERNEL32,
USER32, GDI32 and ole32. A runtime baseline needs the original DAT/BGM and the
appropriate D3DX9 implementation as well as the EXE. Existing Wine supplies the
runtime candidate; no system DirectX installation is required by this bootstrap.

## Infrastructure transfer

Workflow and acceptance rules follow TH10. The VC9-capable frontends and
comparators come from the local TH11 implementation, with TH12 names, target
binding and isolated runtime state. No game function source, address mapping or
accepted match is transferred. A copied linked-Oracle graph test depended on a
TH11 source file; the TH12 test uses a temporary synthetic source instead.

The local query operation `list_functions` takes `OFFSET LIMIT FILTER`; pass an
explicit empty string to list without filtering. The frontend requires a
completion marker and rejects script exceptions even when Ghidra exits zero.

## Shared core and register-assignment limit

The first shared-core recovery is documented in [BORROWED_CORE.md](BORROWED_CORE.md).
TH11's selected normal-COFF source transfers efficiently after independent TH12
boundary, IAT/global/callee and complete byte review. Preserve its separate
repeat-state layouts: UI counters +14 versus replay counters +94. For the
Pbg streams, Seek returns AL-only; Read returns the actual byte count and Write
checks whether the full requested length was written. ReadWhole retains the
native unsuccessful-seek path without adding a compensating free.

The two MemFile-like destructor pairs are distinct physical owners. Their
bodies share MemFile-to-IFile vtable transitions; the live MemFile and
Win32-resource vtables choose different scalar-deleting entries. Identical
cleanup code alone is insufficient to assign the class owner.

The stage-marker helper is a useful limit on source borrowing. Its native
EDX parameter can be mimicked by an unused first fastcall formal, but that does
not recover the original source ABI. The maintained one-argument semantic
source stays nonexact until the original LTCG context is understood.

## Linked shared-core findings

[LINKED_SHARED_CORE.md](LINKED_SHARED_CORE.md) records the `/GL` source groups and
TH12 bindings. The random functions' ESI receiver emerges from an ordinary
source parameter and a real call graph; there is no need for an artificial
fastcall argument. The 32-bit random result packs pre-rotation words while
updating the stored seed after each step.

`MainRuntimeView` at `0x004CE8E8` supplies a common physical explanation for the
previous file globals: flags +590, critical sections +810 (24-byte stride) and
depth bytes +930. Slot 2 agrees with the earlier file lock; chain/log/random use
slots 0/3/10. Keep these as aliases of existing target storage when later closing
the product data graph.

The replay match-search and delete owners are adjacent at `0x0044CB00` without
padding. The predecessor has six internal alignment bytes. Boundary review
therefore follows complete control flow and neighboring owners, rather than
requiring an arbitrary padding pattern.

## Resource pipeline and next animation lead

The reviewed resource pipeline connects `LoadResourceFile` (`00463C10`),
`ReadArchivedFile` (`0044B7B0`) and case-insensitive directory lookup
(`0044B920`). Archive entries are 16 bytes; packed length comes from the next
entry's offset. The filename-byte sum selects one of eight 12-byte cipher rules
at `004AE530`. `ScatterXorBlocks` (`004639D0`) and the decompressor (`0044C710`)
remain separately open owners even when the caller is exact.

The animation texture producer needs TH12-specific behavior. At
`CreateAnimationFileTexture` (`0045F880`), the resized path calls D3DXCreateTexture
instead of the inspected TH11 source's device method. A nonzero surface-copy
result reports `D3DXLoadSurfaceFromSurface error\n` through `004622E0`, with the
selected D3DFORMAT as another argument, then continues cleanup. These changes
produce the full 503-byte owner through natural C++; all 15 linked fields and
all owned bytes match after canonical replay. The surrounding chunk, document
and sprite owners are covered in [ANIMATION_RESOURCES.md](ANIMATION_RESOURCES.md).
The error-path instructions are retained in private
`.analysis/borrow-linked/animation-file-texture-assembly.txt`.

## Stage tweens and inline easing table

The small natural stage producer recovers the complete vector tween, fog
arithmetic, factor wrappers, timer setter and easing switch; see
[STAGE_TWEENS.md](STAGE_TWEENS.md). The easing owner at `00464F80` is 764 bytes,
including its sixteen-entry absolute table at `0046523C`. Auto-analysis had
retained only the seven-byte entry. Independent target traversal and references
justify the repaired boundary: 698 code bytes, two alignment bytes and 64 table
bytes, with no external interior entry. Canonical linked replay includes every
local table pointer as well as all floating constant references.

The timer advance illustrates why equal contribution size is insufficient: its
natural ESI-receiver source has 83 bytes but twelve byte differences in the
near-unit increment path. The 737-byte fog step currently becomes 794 bytes
because of addition inlining and aggregate temporary allocation. Both remain
source-present frontiers. Do not import the TH11 naked timer or force private
registers with dummy arguments to erase these differences.

## Music buffers and TH12 command layout

The music-stream lifecycle and decoder positioning source transfers through
small natural VC9 graphs; see [MUSIC_AUDIO.md](MUSIC_AUDIO.md). TH12's sound
manager at `004CF4E8` places enabled at +10, effects at +20, track records at
+1984, commands at +1FEC and filename slots at +416C. Both the native queue
entry and manager dispatcher independently support these offsets. The TH11
manager offsets are unsuitable even though many stream methods transfer exactly.

The manager dispatcher remains open. Its effect path uses 24-byte records
rooted at `004D0E70` and calls playback helper `004544B0`, rather than directly
indexing the borrowed pointer array. Its initial body also omits an eight-entry
inline table at `0045448C..004544AB`; review complete ownership before acceptance.
The music base virtual table at `004A3B1C` selects deleting entry `00465DC0`,
which calls the physical destructor `00465F50`, providing an independent
lifecycle identification. The trace helper at `00466E90` is a one-RET body;
stream playback, runtime audio comparison and uncredited producer bodies remain
separate work.

## Text workspace and clock arithmetic

The text-workspace layout at `004B0D48`, its six-format table at `004AEB20`,
font names and independent random state are recorded in
[TEXT_CLOCK.md](TEXT_CLOCK.md). Creation owns all 396 bytes, including three
internal alignment bytes. It builds a -65-height top-down DIB but records a
64-pixel logical height and pitch * 64 image length. These native values are
retained. Text initialization uses runtime lock slot 10.

The frame clock at `004508B0` uses runtime lock slot 5 and a frequency/counter
base/origin at `004CF408`, `004CF410` and `004CF448`. Its timeGetTime fallback
retains `(value - origin * 1000.0) / 1000.0`, including the preceding comparison
and possible origin store. Do not substitute a redesigned fallback when
reconstructing the complete native owner.

## TH12 render batch cache and camera

The native flush at `0045A3C0` is 213 bytes and adds a stage-operation cache
branch absent from the inspected TH11 algorithm. It reads/writes byte +4B5647
through the global batch pointer, while submitting/updating the explicit ESI
receiver. Preserve that distinction. TH12 queue/vertex/next/start fields are
+4B56A0/+4B56A4/+8356A4/+8356A8; TH11's earlier offsets are unsuitable.
[RENDER_DEVICE.md](RENDER_DEVICE.md) covers complete source, layout and bindings.

The camera's tangent call uniquely identifies the 31-byte owner at `004317D0`,
rather than assigning one of several identical unary-math leads by size alone.
Its runtime callee reaches FPTAN in the native fallback. The two camera D3DX
thunks join the actual d3dx9_40 IAT entries. Camera, viewport reset, back-buffer
priming, fog disable and surface release compile through small natural caller
graphs; unrelated VM/device/frame-loop producers are unnecessary for this group.
The shared camera-vector header was checked by cold replaying all nine affected
canonical stage owners.

## Animation factor disambiguation and random conversion

The animation factor owners at `00459300/330/360/390` are selected through their
integer-vector, integer-scalar, float-pair and float-scalar step callers. Their
byte shapes can coincide with stage or secondary factors, so caller field/value
roles are required. [ANIMATION_MATH.md](ANIMATION_MATH.md) records the complete
source and call sites. The scalar float step and timer reset transfer exactly;
the other three natural step bodies retain specific code-generation frontiers.

All four random unit/range wrappers compile exactly through a small ordinary
switch probe plus the existing random generator. The wider TH11 interpreter
graph is unnecessary here. Preserve unsigned-integer-to-float rounding before
double 2^-32 scaling, or double 2^-31 scaling followed by subtraction of 1;
these explicit intermediate rounds affect the possible endpoint values.

## Sound storage aliases and dispatch table

Receiver-relative cleanup at `00453C30` independently joins manager +526C/+5270
to the controller/event cells `004D4754/58`. Model those as the same C++ storage.
With the corrected alias model the WINAPI worker at `004548A0` has the complete
native 177-byte body; independent globals had produced 167 bytes. Track lookup,
file-backed prepared start and prepared cleanup also pass complete canonical
comparison; see [SOUND_DISPATCH.md](SOUND_DISPATCH.md).

The dispatcher at `00453FA0` owns the eight-entry table at `0045448C..004544AB`.
Independent flow/reference review proves 1257 reachable code bytes plus three
alignment bytes and 32 table bytes, repairing its boundary to 1292 bytes. The
current candidate is 1408 bytes and remains nonexact. The 200-byte effect helper
now follows the actual 24-byte record, signed definition volume/play flags, saved
pan and playing state, but its volume-test/store scheduling still rejects strict
replay. The source no longer uses the borrowed TH11 buffer-pointer array.

The alias evidence is specific to controller/event storage. Absolute volume
setters at `004426BE/DB` do not prove manager-relative volume membership, so those
cells remain separate globals. Prepared load/start sources constrain the graph
but still require their own full native comparisons before source/exact credit.

## Pbg lifecycle callbacks and mode scanning

The session array constructor at `00497820` and registered teardown at
`00497A20` independently identify 20 objects at `004CF2B0`, stride 16, using
constructor `0044B5F0` and destructor `0044B600`. An ordinary dynamic C++ array
producer preserves the corresponding callback entries. These are code-level
vector lifecycle references, not exception metadata table entries. Session
release, archive size lookup, disk opening and path resolution also pass complete
canonical comparison; see [PBG_SUPPORT.md](PBG_SUPPORT.md).

The file vtable at `004A22DC` independently selects the standard member-call
Open entry at `0044BDA0`. Its loop rechecks the current mode byte after selecting
a mode, including after DeleteFileA. Removing that read changes register
liveness, the stack frame and the complete owner. Preserve the native behavior
instead of compensating with artificial ABI parameters. Decompressor and byte
cipher probes remain nonexact and uncredited.

## Script list roots and stack frame limits

Thread lookup at `004691B0` starts at manager +1030 and includes that root's VM;
stop at `004691E0` starts at root.next and clears only attached VM instruction
pointers. The ID is VM +1010 and the instruction pointer is +4. Preserve this
different starting point when integrating the interpreter. The complete lookup
owner includes seven alignment bytes outside the initial analyzer body ranges.

The 4096-byte stack uses top +1000 and frame +1004. Frame entry accepts a new
top <4096, while its raw frame push separately requires top +4 <4096; it can
update frame without pushing the old frame near capacity. Frame exit always
sets top to the saved current frame, even when it cannot pop an old frame.
Natural TH11-derived source for both operations, thread lookup/stop and binary
subroutine lookup passes full canonical comparison; see
[SCRIPT_SUPPORT.md](SCRIPT_SUPPORT.md). The wider interpreter and nominal class
layout remain open.

The distinct typed script-call transfer at `00466F00` uses two incoming
skip reads, a count guard before creating the transfer cursors, and a
live argument count after callbacks. Keep the checked integer stack index
until the joined last-word store. The [cold frame record](SCRIPT_CALLS.md#guard-the-transfer-cursors-and-retain-the-checked-metadata-index)
confirms the physical suffix without granting slice credit or accepting the
nonexact transfer or interpreter.

## TH12 parent geometry and drawing tables

TH12 quad geometry uses parent +3C, scale +40/+44, size +58/+5C, position +424,
offset +430, extra offset +43C and flags +47C. Anchor selectors moved to bits
19/21. Both builders multiply by parent scale, then add separately recomputed
parent vector sums to each corner. Native parent-Z additions precede the final
overwrite of every Z with the child's summed Z. Keep these stores and reloads
when preserving output/VM aliases. [ANIMATION_DRAWING.md](ANIMATION_DRAWING.md)
records complete source and the remaining private-ABI/frame differences.

Submission caches the four XYZ corners at VM +448 before UV updates and culling.
Blend/filter use flags +47C bits 5..7 and flags2 +480 bit one. The draw-state
owner at `00459CF0` includes its seven-entry table at `00459E2C..00459E47`:
315 reachable code bytes, one NOP and 28 table bytes, totaling 344. Its former
interior references are local to that complete owner. Separate case bodies and
native case-six-before-five ordering recover all 344 bytes, including the table,
through ordinary C++ switch code and complete canonical replay.

UV conversion, channel scaling, draw state and complete quad append pass canonical replay.
Geometry, submission and reset retain explicit compiler frontiers.
The native submission uses FRNDINT in the current x87 mode; ordinary `_frnd`
calls remain different, and pinned VC9 rejects `_frnd` as a supported intrinsic
with C4163. Do not replace this with assumed nearest rounding or custom assembly.
The independent-corner mode caller at `0045CDF0` now owns all 108 bytes, including
its three alignment bytes and four-entry table. Its mode is flags bits 23..27:
zero rounded, one rotated, two/three unrounded, other values leave output alone.
Both that selector and rotated builder `0045AF10` have reviewed source; see
[ANIMATION_GEOMETRY_MODE.md](ANIMATION_GEOMETRY_MODE.md). Rotation adds parent
angle +2C, parent XY translation and parent scales before anchoring/rotation,
and finishes with the child's summed Z. Precise/fast and explicit-double compiler
probes do not reproduce native FSINCOS; the canonical graph retains native
float-rounding points instead of accepting fast mode's shorter candidate.

## Music gap owners and locale reference artifacts

Eleven complete music helpers occupy gaps missed by the initial function
inventory. Independent read-only span reviews, CFG traversal, adjacent bytes and
field/IAT/virtual-role evidence establish them without changing the analyzer
database. They include query/play-state, four fades, decoder memory binding,
file close, controller forwarding, saved-position storage and device setup.
The controller vtable at `004A3B24` independently selects the now accepted
36-byte deleting entry at `00466680`.

One apparent interior reference in device setup is data: `0049F1FC` contains
ASCII `SVF\0` following the name pointer for `swedish-finland` in the CRT locale
table. Its integer value happens to be `00465653`, the final immediate byte of
the zero store at `0046564E`. It is not a second entry. Retain and explain that
reference instead of treating every analyzer pointer hypothesis as code or
discarding the whole 66-byte owner. [MUSIC_PLAYBACK.md](MUSIC_PLAYBACK.md) records
the independent proof and full canonical comparison.

Memory binding returns E_NOTIMPL after updating decoder state. File read reduces
remaining bytes before calling ReadFile and ignores its BOOL result. The body
and its two actual callers are now reviewed source, but its 160-byte candidate
still differs from the 192-byte native owner. Source presence does not close
that ABI/spill frontier. Equal-size controller construction and first-buffer
lookup also remain nonexact; their moved field/branch arrangement is retained.

## TH12 animation document lifecycle differences

The loader at `0045FC90` allocates and clears 138h bytes. The destructor at
`004604E0` frees and clears an extra pointer at +134, leaving +130 unclassified.
The 32-slot table is renderer +4B50C0, not the inherited TH11 +4350C0. Fields
used by previously reviewed chunk/sprite/texture owners keep their offsets.

Invalidation at `00461BE0` traverses lists +8856B8/+8856C0, compares VM file +3F8
and ORs 10000000h into flags +47C. The TH11 source's 04000000h is not applicable.
The historical MarkMenuFileAnimations reconstruction label does not limit the
operation to menus. Native callers also include document and scene teardown.

The slot updater at `004603D0` retains an unchecked slot reload after clearing a
pending-destruction slot. Treat the matching compile graph as compiler evidence,
not proof that this path is safe to execute or that the full game is linked.
Full boundaries include loading's three alignment bytes and six each in cache
acquisition and destruction. See [ANIMATION_LIFECYCLE.md](ANIMATION_LIFECYCLE.md).

## TH12 transparent pixels and byte-index tables

The native owner at 0045EE00 handles A8R3G3B2 (format 29) in addition to the
three inherited TH11 branches. Its fourth neighbor sum tests the high alpha
byte, then extracts low-byte red/green/blue as 3/3/2 bits. Alpha is preserved.
The complete extent is 1866 bytes, not the initial 1813: the final RET is followed
by alignment, five DWORD case targets and a 30-byte format index map. Incoming
case DATA references become internal to that reviewed owner. Four adjacent
out-of-line accumulator gaps are reviewed independently of their inlined copies.

An undecodable final table byte must not be sliced away. The linked Oracle now
recognizes a strictly guarded/relocated byte-index switch tail and still compares
all bytes. The equal-size fixer remains nonexact: moved local case destinations
are rejected even after valid table recognition. See [ANIMATION_PIXELS.md](ANIMATION_PIXELS.md).

## Texture upload owners and an omitted pixel-processing caller

Read-only span review closes the 237-byte loader at 0045F550..0045F63C. Its direct
call at 0045F610 makes four reviewed physical transparent-pixel callers, although
the initial Ghidra graph showed only three. Empty incoming-reference lists do
not close instruction gaps or prove runtime unreachability.

Both whole-surface (0045F640) and region (0045F740) uploads clear texture flag bit
zero before publishing sourceSize, unlike the inspected TH10 upload source. The
region external-image bottom is the destination surface height; the embedded
bottom is serialized height + top. Neither path publishes an owned source pointer.
The neighboring file loader publishes one on success and frees its input on
D3DX creation failure. All paths retain unchecked native COM/upload behavior.

Retain the resource loader's real body plus a dynamic mode caller. A context with
only the new file loader specializes mode to one and chooses a different private
ABI. Correcting that graph recovers its full 237-byte extent but does not by itself
prove exact bytes. See [ANIMATION_TEXTURE_LOADING.md](ANIMATION_TEXTURE_LOADING.md).

## THA1 directory ownership and stream reloads

TH12 0044B960 reads four uninitialized header DWORDs; only the decoded-buffer
cell is initially zero. Keep that distinction from the initially borrowed TH11
source. After earlier virtual operations, native code reloads session +C for
subsequent operations, and file reopening does likewise after directory load.
An old stream cache changes observable behavior if a virtual operation replaces
that field. Restoring the reload makes the complete 134-byte file opener exact.

The complete 363-byte parser constructs count+1 16-byte entries with a genuine
vector cookie and constructor/destructor callbacks. Its nine-byte constructor
at 0044BCC0 was an inventory gap and only clears name; the other words remain
uninitialized until parsed. Name-allocation failure stores null and continues.
The sentinel receives physical directory start at +4 and zero at +8, leaving
+C untouched. The bound EH handler checks the cookie and reaches the one-state
FuncInfo at 004AB72C; unwind cleanup deletes the allocated array block.

Standard strlen/strcpy generate the complete native 47-byte path duplicator.
Array allocation in the parser must bind the actual new[] symbol even though
its native allocator address aliases scalar new. The resource opener's moved
vtable store and larger directory frontiers remain rejected. See
[PBG_DIRECTORY.md](PBG_DIRECTORY.md) for extents, source scope and reports.

## Complete block transforms and shared codec history

Scatter/gather at 004639D0/00463AF0 each own 284 bytes; their signed short-tail
and parity exclusions are additive. A nine-byte buffer with eight-byte blocks
processes seven bytes. The TH10 cursor representation and remaining-size/limit
updates before cursor publication restore complete VC9 byte equality. Every byte
key increment wraps at eight bits.

The full 472-byte decoder at 0044C710 uses a 13-bit shared ring and four-bit match
length plus three, with bytewise overlapping copies and offset-zero termination.
Output size is only an allocation hint. Native input refill fetches before the
signed limit test. Eight bytes between analyzer ranges (dead bridge and identity
LEA) belong to the full comparison, rather than a separate helper or crop.

Decoder history and the replay encoder/search/reset window are the same physical
004CC550..004CE54F storage. One g_ReplayCompressionWindow definition now serves
both; a separate g_ArchiveHistory would give the final product incorrect state.
The decoder resets only its cursor, whereas compression reset clears the bytes.
See [ARCHIVE_CODECS.md](ARCHIVE_CODECS.md) for canonical acceptance and bounded
owned-source runtime examples.

## Thread release/reset and typed stack slots

TH12 00411DF0 deletes each auxiliary VM then its node, retaining next before
deletion. It does not clear the embedded root links. Both real actor-update
sites call 00411E40 immediately afterward to restore main/current/root state.
Reset clears flags bit zero, time, instruction and one VM word, but preserves
stack contents/top/frame, difficulty and other flags. Combining the two into
one helper would hide their distinct native contracts.

Typed push checks only top+4 before optionally adding a four-byte tag slot and
copying a four-byte value. Typed pop similarly checks only its value decrement,
then optionally removes a tag slot. Type zero is raw; stored i/requested f and
stored f/requested i convert, while unknown tags preserve bits. Do not insert
an additional tag-capacity/underflow policy into the recovered native owners.
The complete 83-byte pop at 00469660 was an initial inventory gap. It has no
identified entry references, so do not invent an interpreter call binding for it.
Its only external field is __ftol2_sse at 004931E0. See
[SCRIPT_THREAD_LIFETIME.md](SCRIPT_THREAD_LIFETIME.md) for full evidence and tests.

## Script value reads and write targets

TH12's sixteen-byte instruction header supplies a WORD reference mask at +8
and DWORD argument cells at +10h. Marked nonnegative values address bytes in
the VM's frame-relative stack, not element indexes. Float offsets and global
references pass through native float-to-integer conversion. Negative -1 pops
for reads; other negative values use global read slots +4/+C. Every negative
write target, including -1, uses global pointer slots +8/+10 instead of popping.
Opcodes 43/45 perform the typed pop into that destination. The raw store
precedes the top/tag update, and conversion reinterprets the live destination
without an intermediate float spill. See [the alias cases](SCRIPT_INTERPRETER.md#pop-directly-into-the-live-assignment-destination).

Empty-pop fallback differs by owner: standalone readers retain the incoming -1,
integer argument reads retain the index, and float argument reads retain the
float interpretation of the index's bits. Keep these seeds rather than adding
zero initialization. Limiting the float seed to the pop branch restores the
first two linked field positions without changing the interpreter's emitted
body. A declaration-only interface suffices to model reviewed
thiscall dispatch; do not import returning-zero virtual bodies from a wider
borrowed interpreter. The natural stack address member and direct parameter-cell
access recover native lifetimes. See [SCRIPT_VALUES.md](SCRIPT_VALUES.md) for
the exact owners, remaining complete-owner frontiers and bounded source examples.

## SCPT ownership and base construction

The full base program at TH12 00411F30 occupies 1098h bytes. Its constructor
writes the base vptr and tail zeros before memset clears the entire object,
including that vptr. A derived constructor can restore its own dispatch table;
do not silently move the native store after the clear. The destructor at
00411F60 reinstalls the base table and frees only subroutines, not input blobs.

SCPT installation publishes the current file cell before validation and clears
only that cell on magic/version failure. First-file names keep their supplied
order. Later names merge using case-sensitive comparison, with new duplicates
before old equal entries. The shift spans the entire new allocation. File count
advances before extension dispatch, and the extension return is ignored.

Initialize stores the program and always returns zero; Select retains the old
manager program and returns the missing-instruction predicate. The derived
LoadFile owner at 00412450 is virtual slot +8, bound at 0049FC74. A nonvirtual
declaration produces a different private filename ABI; the correct virtual
declaration and dynamic resource context recover its complete native body.
See [SCRIPT_PROGRAM.md](SCRIPT_PROGRAM.md) for proofs, open owners and examples.

## Derived extensions and host timer anchors

TH12 00412DD0 is one complete 238-byte virtual owner, not the analyzer's 25-byte
entry and 213-byte apparent helper. The latter is an internal branch sharing the
entry's stack state. Keep all eight dead bridge/alignment bytes. Merge that false
ledger split only after reviewing the whole span and external references.

ANIM acquisitions use slots index+8 and publish through the freshly reloaded
master at +44+index*4. Null is stored before logging failure. The signed name-tail
distance rounds to four before optional ECLI script loads. Their virtual results
are ignored. Do not cache the master across acquisition or substitute the base
default handler for this derived parser.

Host startup copies its actor file from the separate 004B43C8-rooted view, stores
the derived program at +64 and registers priorities 18/21. Its +50 timer reset
finishes with previous=-1, current=0 and fraction=0; it differs from SetStageTimer.
The global master is the same 004B43DC cell already used by the flag accessor.
No fixed document-array capacity or complete master allocation follows from
these accesses. See [SCRIPT_EXTENSION.md](SCRIPT_EXTENSION.md) for exact owners,
the remaining one-byte private-callee mismatch and bounded source examples.

## Master lifetime: 7Ch construction and unconditional slot release

TH12's factory allocates 7Ch, extending TH11's 78h extent by an unknown final
word. Actual typed construction preserves timer-flag clearing before the full
memset, state flags OR 2 and publication before initialization. A raw allocation
rewrite has a different result/register lifetime; no dummy arguments or returns
are needed when the real construction is modeled.

Precleanup compares both VM lists against renderer slots 8..11, including null
slots, and uses TH12's 10000000h VM bit. It saves each actor node's next before
virtual deleting-destructor dispatch at +14h. The actor may unlink/free embedded
node storage; the helper adds no independent node deletion or list reset.

The parent frees all 32 program file cells and the program, then always destroys
slots 8..11. TH11's stage-flag guard is absent. It reloads program per file cell
and the live document slot after document destruction. Destroy clears the global
but does not free its own receiver; singleton/factory wrappers deallocate their
captured pointer afterward. See [MASTER_LIFETIME.md](MASTER_LIFETIME.md) for full
extents, remaining compiler frontiers and bounded source examples.

## Master scheduling flags and live-node reloads

The TH12 master tick at 00413190 tests actor bit 01000000h at +26F8, skips
state update when set, and otherwise calls state+1040. A zero result reloads
node.actor and clears only 00020000h; a nonzero result reloads/tests that pointer
before virtual deletion. Both bits differ from TH11's 00200000h/00004000h.
Saved-next traversal tolerates the current actor changing its node linkage.

An ordinary C++ bitfield view of the tested bit produces the native byte test
at +26FB and the complete 102-byte owner. The whole-word-mask form produced
105 bytes. This supports a faithful VC9 representation without establishing
the original nominal declaration. The update/draw callback addresses come from
actual host registration, distinguishing the draw callback from a nearby
identical six-byte function. See [MASTER_SCHEDULING.md](MASTER_SCHEDULING.md).

## Integer counter arithmetic and partial reset

The complete 61-byte counter subtraction at 00412050 is shared with TH11.
Flag +14 bit zero selects wrapped decrement of scaled +C, followed by signed
truncation of `(scaled - wrap32(7*baseline))/7` and wrapped baseline addition.
With that bit clear it subtracts directly from value +0. Input-low-bit flag
replacement is not boolean truthiness, and no clamping policy is present.

The adjacent 004120A0 reset clears only flag bit one and values +0/+4/+8,
preserving scaled +C and baseline +10. Source assignment order is observable
in complete codegen: chained assignment reverses stores and fails despite the
same extent, while three individual assignments match all fifteen bytes.
The complete counter view remains a prefix, not an enclosing allocation claim.
See [SECONDARY_COUNTER.md](SECONDARY_COUNTER.md) for exact producers and bounded
signed-limit/negative-remainder examples.

## Manager RTTI and partial initialization

The manager vtable at 0049FC34 has five actual zero-return defaults and a virtual
deleting-destructor slot +14h. Its complete-object locator at 004AA430 names type
descriptor 004B2F10, `.?AVSptInf@@`; the one-base hierarchy points back to the
same descriptor. This supplies the native class name SptInf without establishing
all original member declarations or production TU organization.

The 103Ch factory at 00469570 installs this vptr and zeros only embedded VM stack
top/frame at +1010/+1014. The current pointer at +4 is not initialized before
its later dereference. Preserve that unresolved native precondition rather than
adding a reset or failure policy. The base destructor owns auxiliary VM/node
allocations only; scalar deletion conditionally owns the receiver itself.
An inline header definition allows the actual factory TU to emit the native
47-byte base and 71-byte scalar bodies with primary-source ownership. See
[MANAGER_LIFETIME.md](MANAGER_LIFETIME.md) for full comparisons and runtime scope.

## Animation binding lookup and position propagation

The ordinary and positioned script binders both capture the script once
**after reset**, then publish it to the two VM cursors. The real normal-COFF
surface-capture caller and typed factory keep the two private calling
conventions separate. [Both complete binder owners](SCENE_ANIMATION_FACTORY.md#match-both-binders-through-the-actual-capture-caller)
are exact in the shared graph; the caller and factory owner are not.

The 79-byte lookup at 00461920 rejects zero ID before renderer access, then
searches lists +8856B8/+8856C0 in order with first-match precedence. Clear and
validate wrappers erase missing IDs; they do not allocate replacements.
Release marking sets VM flag +47C bit 10000000h and, only when marker +18 is
null, marks each direct related payload. It neither recurses nor frees a VM.

TH12's two copy bodies at 00461AC0/00461B00 and converted position bodies at
00461B40/00461B90 write only vector +430. TH11's related-node position copying
is absent from these complete owners. The copies remain separate identities
with no invented naming distinction. A pointer getter returns the actual +430
cell or null, without lifetime ownership. See
[ANIMATION_BINDINGS.md](ANIMATION_BINDINGS.md) for strict whole-owner comparison
and fixture cases that would reject the obsolete propagation behavior.

## Event callbacks can change relationship traversal

TH12 notification at 00461970 calls VM callback +494 with VM/extended signed
event in ECX/EDX before storing the event word at +3C4. The callback observes
the old event. Parent marker/head and related node.next are read after callbacks,
so saving those links first would change behavior. Propagation is one level.

The 004619E0 execution variant additionally runs the VM before inspecting root
marker/head. A related callback's event store uses the cached child pointer,
but the interpreter call reloads node.vm: replacing the payload can select a
different VM for execution. Fixed callback/interpreter trace fixtures distinguish
these identities and signed-short extension. Its source is complete but retains
a strict 113/129-byte compiler frontier; see [ANIMATION_EVENTS.md](ANIMATION_EVENTS.md).

## EnemyInf construction does not clear the complete actor

RTTI at the 0049FC50 vtable identifies EnemyInf with SptInf as its base. The
factory allocates 27B8h, but the constructor clears only state+1040 for 1774h
bytes, explicitly zeros the separate +103C word and leaves the +27B4 tail alone.
Its state member constructors first clear eleven timer initialization bits and
initialize eight 214h records with -1 sentinels. The later state clear erases
those record sentinels, which therefore end as zero in a completed actor.

TH12 has sixteen VM ID cells at state+E0, identified by the destructor's full
walk. They start zero. The constructor instead sets sixteen distinct cells at
state+1E0 to FFFFFFFFh; their original role remains unknown. The effect expands to 58h,
late timer and flag offsets move, and source role types preserve the unknown
storage without assigning it ownership. See [ACTOR_CONSTRUCTION.md](ACTOR_CONSTRUCTION.md)
for exact state construction, the actor's 825/819-byte frontier and byte-pattern
runtime cases with explicitly synthetic virtual-service fixtures.

## Actor cleanup identifies the actual VM ID array

The full destructor reads sixteen IDs from actor +1120, state +E0, and clears
each cell after lookup/marking. Constructor writes at actor +1220, state +1E0,
belong to a separate unnamed array of FFFFFFFFh values. Both arrays have fixed
offset checks and independent raw-storage runtime assertions now; constructor
field naming alone was insufficient to identify their roles.

The embedded-node unlink helper is exact over 82 bytes. Binding-block cleanup
is exact over 231 bytes: free/null +10/+14, visit only indices below count-1,
mark direct VM relationships with 10000000h, then free/null +8/+C while retaining
receiver/count/opaque storage. The actor separately deallocates the attached
block and ultimately its own deleting wrapper owns the actor allocation.
External references use 256 records of stride 78h and conditional tracking clear.
See [ACTOR_LIFETIME.md](ACTOR_LIFETIME.md) for compiler frontiers and EH scope.

The shared 34h motion records now have independent actor, moving-object and
instruction-dispatch caller evidence. TH12 angular advance normalizes twice;
ellipse reconstruction applies a one-turn signed angle difference and then
normalizes twice. Script recomposition quantizes Cartesian positions without
adding velocity. Quantization rounds scaled coordinates to float before floor,
including negative coordinates. Polar Z uses center Z plus double positive zero.

Do not copy the float-overload polar source without checking precision. Native
FSINCOS multiplies its unrounded results before final float stores. For angle
0.2f and magnitude 3.0f, the maintained double-overload source stores X bits
403C2C3B; an intermediate float cosine changes that to 403C2C3C. The native
rotation helper is different: its trig results are explicitly float-rounded,
and aliased output overwrites input X before Y rereads it. These distinctions
are covered by source examples. See [ACTOR_MOTION.md](ACTOR_MOTION.md).

World position at 00413700 computes float-rounded local+offset, then a separate
float-rounded delta from world, and invokes the actual motion composer. Direct
sum assignment is observably different under cancellation and polar mode. TH12
state flag 10000h enables strict double-half extent clamps; the TH11 flag 2000h
does not. The enabled branch recomputes local XYZ while preserving the pre-clamp
velocity. Negative extents are not reordered, and NaN comparisons fall through.

The shared reference owner at 004B4514 exposes a different quantizer: double 128
scaling, signed truncation at +988/+98C, then double 1/128 normalization into
+97C/+980. Z survives. It and the separate refresh helper assign 1 to eight
cells from +8334 to +8970 at E4h stride. Full record identity remains open. Tracking
at +8980/+8984 agrees with actor destruction; the predicate at 00412690 tests
status +C404 or flag +C414 bit 1. Independent partial views reuse the original
global's declared type. See [ACTOR_POSITION.md](ACTOR_POSITION.md).

The TH12 call frame at 00466F00 differs from TH11 by an extra post-argument
stack-top snapshot. Fresh arguments start at 16 after zero/snapshot/time/return
words; nested arguments start at savedTop+12. Same-VM typed reference evaluation
can pop the stack, so the snapshot is not necessarily the original saved top.
The destination tag is reloaded after virtual reference resolution. A missing
subroutine leaves manager.current selected, zeroes caller.instruction and keeps
published metadata. Thread start at 00469110 ignores failure after publishing
its VM/node. The scheduler at 00468D90 snapshots next before interpreter calls,
retains auxiliaries on main failure and frees failing auxiliaries. Trace at
00466EA0 is RET-only; calling arguments still evaluate. See
[SCRIPT_CALLS.md](SCRIPT_CALLS.md) for complete source and runtime fixture scope.

The complete secondary interpreter source now follows the TH12 table, not the
TH11 opcode set alone. Its physical extent is 7194 bytes: 6855 code, one NOP,
62 jump-table pointers and 90 selector bytes. The prior code-only inventory
boundary omitted both private tables. Full CFG and all table/map incoming
references were reviewed without changing the analyzer database.

TH12 opcode 89 stores the one-turn difference of target argument 2 from current 1.
Opcode 87 uses destination 0, start 1/2 and end 3/4. Squared-distance 86 retains
double intermediates. Opcode 85 applies integer NEG to the converted float word,
so float 1.0 becomes float -4.0; this observed behavior is preserved. Return 10
restores the extra stack-top snapshot. Real-bytecode tests now join actual
interpreter, call frame, thread creation and scheduling. A producer with extra
helper entry paths matched the 142-byte scheduler but produced a 7266-byte
interpreter. The retained actual-root graph improves that to 7202 versus native
7194 and retains all 90 selectors, while its 158-byte scheduler remains nonexact
in that context. Retaining the actual actor-state parent rather than calling the
scheduler at the probe root restores the EBP first-node flag and unaligned frame.
The [142-byte canonical scheduler](SCRIPT_CALLS.md#scheduler-caller-context)
cold-replays with all three fields and zero differences. This does not close
the interpreter or the actor-state caller itself.

The gameplay joystick merger at 00462A80 preserves the incoming keyboard mask
on both backends' failures. WinMM polls slot 0, maps five configured bits and
uses unsigned midpoint/quarter-band axis comparisons. Capability initialization
at 004629B0 may probe slot 1 but still requests slot 0's 194h-byte capabilities and
ignores that API's result. The axis bounds belong to that one capability object;
DirectInput thresholds are signed WORD fields of the existing runtime root.

Failed DirectInput Poll reacquires at most 401 times and never retries state in
that invocation. Successful Poll clears the 110h state before reading; the separate
button-array owner intentionally does not clear/check the state read. The native
retry hook at 004654B0 is RET-only but called. Keeping it normal COFF preserves
that call; an LTCG empty-hook trial deletes it and is rejected. Nine binding
defaults at 004654C0 write only +134..+145 of a partial receiver and return it.
See [JOYSTICK_INPUT.md](JOYSTICK_INPUT.md) for scope and codegen limits.

## DirectInput setup and missing callback owners

The full initialization/release graph and both callbacks now have natural
TH10-derived TH12 source; see [DIRECTINPUT_SETUP.md](DIRECTINPUT_SETUP.md). The
63-byte device callback passes complete normal-COFF comparison. It returns TRUE
after CreateDevice regardless of HRESULT and stops on a later occupied-slot
callback. The axis callback uses -1000/+1000 and a separate index reset before
EnumObjects; its 108-byte candidate retains ten register/scheduling differences.

Callbacks451C70/451CB0 and a duplicate79-byte wrapper451C20 were initial inventory
gaps. Both451C20 and451D20 call setup451A60, though only451D20 has an identified
incoming reference. Final linked source preserves both native wrapper bodies.
The 424/440-byte setup, 28/23-byte release and 74/79-byte wrappers retain global
receiver specialization; neither a single-wrapper graph nor member-method trial
removes it. Keep this compiler/TU boundary open without inventing register ABI
parameters. Receiver configuration mask08h is at+200, distinct from runtime flags
+590. Setup reloads cleanup pointers after COM calls and ignores later joystick
HRESULTs; source examples exercise those behaviors and both wrappers.

## Menu selection and joystick configuration

The TH12 joystick controller, five-binding assignment, selection stack/movement,
menu page/state resets and raw keyboard snapshot now have complete source; see
[MENU_INPUT.md](MENU_INPUT.md). State82 and pop48 pass complete linked comparison
in the actual recovered controller graph. Page-change95/91, push63/61,
assignment197/199, controller824/872 and snapshot115/101 remain frontiers;
Move121/121 retains40 register/scheduling differences. The controller boundary
now includes its private five-entry jump table, omitted by the initial inventory.

TH12 adds highlight updates, uses layer17h and sounds10/7/9, and closes through
the actual animation-event helper. Saving copies all18 binding bytes into
MainRuntime+1CC while preserving the adjacent threshold at+1DE. Item5 reloads
current global bindings; item6 cancel takes priority over confirm. Only the first
pressed button among0..30 is considered. Raw keyboard snapshot returns backend
kinds0/1/2 independently of API success and reacquires on every nonzero DirectInput
result, including S_FALSE. Native factory 4615A0 has five actual source inputs plus
a hidden ID result; do not reduce it to TH11's older three-input declaration.

## Joystick digit/highlight owners and sprite binding

The full2439-byte digit display,2297-byte highlight and392-byte sprite binding
owners have independently reviewed source; see [MENU_ANIMATION.md](MENU_ANIMATION.md).
Every native instruction is reachable, and no private inline tables or external
interior entries occur. Binding passes linked comparison. Digit display remains
2399/2439; direct-list highlight2279/2297 supersedes a1519-byte public-lookup trial.
All affected menu linked owners are explicitly replayed with the real new bodies.

Digit sprites add2Ch rather than TH11's2Ah. Refresh caches the renderer, locates
children by script and performs the observed second lookup by ID. Highlight
uses child pointers directly, callbacks before event stores, and immediate
interpreter execution without the global event helper's relationship broadcast.
Its three loops preserve live selection reads and actual terminal-row reuse.
Later lookups see changed root IDs/renderers. Binding retains the VM file pointer,
an independently observed TH12 difference from TH11, while resetting UVs and
matrices. Real-source examples integrate the full menu flow with these owners;
scene creation now uses actual maintained owners; interpreter and raw button
polling remain service fixtures.

## Shared sound request producers and stop scope

Zero-pan453D90, positioned453E20 and stop453F10 now have complete source; see
[SOUND_ENQUEUE.md](SOUND_ENQUEUE.md). All reuse the existing sound manager's
12-slot request queue and24-byte runtime records. The descriptor stride is20,
with signed+0A copied only for new requests into runtime+4. Neither field is pan.
Positioned requests preserve double intermediate precision;0.576f yields2,
where an intermediate float product would yield3. Positive stop writes a-1
count; any negative ID stops exactly60 buffers immediately, preserving requests.
GetStatus/Stop results are ignored, the record buffer is reloaded after status,
and all-stop saves only status bit0.

Current producer frontiers are134/135,168/164 and131/133. No extra ABI receiver,
index guard, flush or manufactured return was added. The graph now includes
the actual queue body: controller824/872 and assignment197/199 remain open;
state82, pop48 and sprite binder392 preserve exact complete comparisons.
The full menu driver now tests actual10/7/9 queue IDs/counts rather than a sound
fixture. Focused producer examples also cover stale counts, gaps, saturation,
buffer replacement and the pinned negative-count neighbor write.

## Scene VM creation, pool and publication

Ten owners covering 1924 native bytes now have independent boundary/origin and
source review; see [SCENE_ANIMATION_FACTORY.md](SCENE_ANIMATION_FACTORY.md).
TH12's VM allocation/stride is 4B4. The 4096-slot renderer pool checks at most
two slots: first-free is unchanged, second-free is reset, and two occupied slots
fall back to heap allocation/reset. Cursor advances again after selection.
Construction runs twelve timer-member masks before memset and spriteId=-1;
Reset preserves layer and raw offset bits, installs scales/matrix/color/flags,
clears ten durations and initializes both node owners.

The two lists each have front/back publication, with tails at +8856BC/+8856C4
and a shared unsigned ID counter +88ED48 that skips zero. Append preserves any
old successor and repairs its previous link. Binding resets before setting
script/file/timer fields, clears C00 rather than TH11's 600, and executes before
incrementing freshly reloaded renderer +A0. Busy/missing scripts memset the VM.
Factory 4615A0 has five source inputs: flag 1 uses double coordinate intermediates,
flag 8 also sets position, flags 2/4 select front/secondary publication. Its document
+130 increment precedes allocation, flags2 bit 0 precedes reset, and the lock flag
is reloaded after interpreter execution. Invalid binding still publishes an ID.

The integrated menu driver now uses these actual services; only interpreter and
raw button acquisition remain fixtures. Focused VC9/CRT source examples cover
all routes, pool wrap/fallback, raw offset preservation, ID wrap, callback renderer
replacement and real critical sections. Original resources and dual-runtime game
equivalence remain open. Complete cold comparison outcomes and compiler
frontiers are recorded in the owner document.

Construction107 and Reset315 pass full canonical comparison. The earlier
allocation200 constructor-receiver difference is now closed by the actual Stage
array callback uses4029BE/4029DB. No unused callback or callee waiver was added. All native absolute operands are independently
audited rather than inferred solely from PE base-relocation metadata.

## Scene VM lifetime, updates and Stage member construction

The VM destructor, Stage construction/creation, both update loops and registered
callbacks, VM removal and two interpreter-facing creation owners now have
independent source/boundary/origin review; see
[SCENE_ANIMATION_LIFECYCLE.md](SCENE_ANIMATION_LIFECYCLE.md). The two ten-byte
callback inventory gaps at 00460C30/00460C40 have explicit mapped span and
registration-reference review. No analyzer database mutation was needed.

Stage owns eight VMs at +1CC and three at +2794 inside 3724 bytes. Its actual
member-array construction passes VM constructor/destructor addresses to the
compiler vector helper. Those real uses recover allocation's required ECX
constructor receiver. Stage then clears all 3724 bytes, including the newly
constructed VM sprite sentinels, and sets flag mask 2. Initialization and full
Stage destruction now have reviewed source; see the Stage resource lifecycle
section below.

Removal updates registry heads/tails before calling VM +490, then reloads and
unlinks callback-mutable nodes. Only a draw node with null previous marks its
following VMs: clear parent +3C and set 10000000. Pool removal clears occupancy and
frees/clears +478 without Reset; heap removal destroys/deallocates. Primary update
uses the callback's nonzero result to remove before interpreting; secondary
ignores that result. Both save next before callbacks and count every visited
entry, including removals. Primary preserves the incoming count and builds
layers 0..29; secondary resets the count and clamps surviving layers to 30/31.
Thirty-two embedded layer heads occupy +8856C8..+88ED47.

Related creation binds/executes before setting parent and linking its draw node,
while inherited creation captures layer/offset before execution but reloads
rotation and source position afterward. Failed binding still publishes and
performs the later relationship/copy operations. Source examples exercise
callback mutations, both update protocols, pool/heap removal and actual Stage
member arrays. The interpreter remains an explicit fixture; Stage examples now
execute the real lifecycle in their own driver. Full original resources and
dual-runtime equivalence remain open. Renderer construction is now independently
recovered as described below; complete product ownership remains open.

## Scene renderer allocation, member reset and registered chains

See [SCENE_RENDERER_CONSTRUCTION.md](SCENE_RENDERER_CONSTRUCTION.md). The complete
45DFA0/2676 constructor now matches cold with all 126 linked fields, including
EH, real VM member callbacks, fixed globals and registration destinations.
Boundary review retains the skipped three-byte LEA at 45E10D. Allocation at
44F762 independently confirms 0x88ED54 bytes; its caller publishes g_RenderBatch
after construction, so the constructor does not replace that global itself.

The 4096 pool VMs, independent VM at 4B5180 and 32 layer heads at 8856C8 all
construct before the entire allocation is cleared. Only pool VMs receive Reset
afterward. Standalone/layer-head sprite sentinels and all batch pointers remain
zero. Four surface keys become -1; mode is one and byte 4B5644 is FF. Two global
quad templates receive RHW/UV writes, preserving their earlier fields and the
textured quad's colors. The 24-byte records at 4D4788 have an opaque prefix;
their consumers and original type remain unknown.

Thirty chain allocations preserve unknown flag bits and OR low bits 3. Update
priorities are primary 27 and secondary 8; draw registrations cover layers
0..25 and 30/31 with the documented distinct priorities. The final device call
is SetVertexShader(NULL), with ignored HRESULT. Real constructor address use
also closes the primary update callback's earlier five-byte-folding frontier:
its separate cold primary-TU owner now matches all ten bytes and one callee
field. Existing secondary acceptance is unchanged. The source driver covers
construction/real chain services with explicit callback/device/allocation
fixtures, not original-game execution. Renderer destruction at 45EA40 now has
complete separately reviewed source: all 67 instructions are reachable, including
two loop-alignment LEAs. It saves next before each real VM removal, drains primary
before secondary, then automatically destroys layer heads, the standalone VM
and the entire pool. Files, surfaces, registered chains, global clearing and
enclosing deallocation are outside this owner; the latter two occur in its
reviewed caller. The source driver covers listed heap/pool VMs, callback next
mutation, unlisted buffers and caller-owned cleanup with real CRT services.
The destructor remains nonexact at 227/229 bytes with all nine fields reviewed;
VM load/register scheduling and second-loop alignment differ. The affected
constructor and primary callback retain cold zero differences after header
replay. Wider resource shutdown and whole-product/runtime closure remain open.
The registered drawing callbacks are covered below.

## Renderer draw callbacks and camera/state boundaries

See [SCENE_RENDERER_CALLBACKS.md](SCENE_RENDERER_CALLBACKS.md). The 28 distinct
constructor-registered draw callbacks now have complete sources and cold exact
owners: 859 bytes and 72 exhaustive fields in total. Twenty-seven were absent
from the initial inventory. Native entry references, all reachable CFGs,
neighboring padding and origin were independently reviewed. The final owner
extends through 460FD4, including the active-index store and final return
beyond the old 460FC9 lead.

Twenty-three callbacks forward a constant layer. Layer 4 selects camera 2 and
disables any nonzero fog flag after flushing the live global renderer. Layer
20 zeros camera 2 and global-renderer offsets; it does not change an independent
context's offsets. Layer 21 selects camera 1, then independently reloads/flushes
the renderer for ZWRITE false and ZFUNC ALWAYS. It leaves fog unchanged. Layer
30 selects camera 1; layer 31 selects camera 0, draws and saves the result,
then selects camera 1 and returns the saved result. Every viewport submission
reloads the active pointer after ApplyCamera; the index store follows the call.

The initial reduced graph specialized Flush's receiver away and changed the
camera contract. Existing independent dynamic camera/batch calls preserve real
service inputs and close all four initial special-callback frontiers without
ABI tricks. The actual constructor/primary/destructor graphs now contain these
callback bodies; full cold replay retains constructor 2676 and primary callback
10 exact, while destructor remains 227/229. Real-CRT examples run every callback
and actual layer/camera/batch code with explicit D3DX/device/VM fixtures,
including renderer replacement between depth submissions and active-camera,
renderer and device changes across layer-31 restoration. Original D3DX numerics,
game runtime equivalence and product closure remain open.


## Renderer world-quad upload and release

See [SCENE_RENDERER_WORLD_BUFFER.md](SCENE_RENDERER_WORLD_BUFFER.md). Complete
45EB30/487 source now matches cold with all 25 linked fields. It writes four
20-byte XYZ/UV records at renderer 4B5650, spanning -128 to 128 with Z zero and
ordinary strip UVs. CreateVertexBuffer requests 80 bytes, usage zero, FVF 102,
MANAGED pool and no shared handle. The existing world geometry mode 2 consumes
the resulting slot at 4B564C with stride 20. Global 4D4858 instead holds four
24-byte position/opaque-word/UV records; its +C word is untouched.

The renderer and initial device are captured before device calls, while the
buffer field is reloaded for Lock, Unlock and stream binding. The final device
is also reloaded. Global template publication precedes CreateVertexBuffer;
the upload reads renderer data after Lock. Preserve those distinct times and
the unchecked HRESULT behavior. An overwritten old buffer is not released here.

The independently reviewed release helper at 431910/37 matches cold with one
field. It releases a nonnull buffer and then clears the captured receiver's
slot, even if a callback replaces the global renderer or original slot. Its
entry has no known static references; indirect reachability remains unknown.
The outer cleanup candidate at 42F650 contains an inlined equivalent protocol at
42F6A9..42F6C7, outside the renderer destructor. That larger 431-byte candidate
is still unsourced and its extent remains provisional. Real-CRT/device fixtures
cover both resource owners and actual
world drawing with the uploaded buffer, including valid-output E_FAIL calls,
late mutations and null/replacement release cases. GPU behavior, failed-output
safety, complete shutdown and original-game runtime equivalence remain open.

## Stage resource lifecycle

See [STAGE_LIFECYCLE.md](STAGE_LIFECYCLE.md) for the independently reviewed
initializer at 402A40, destructor at 402CC0, loader at 4044F0 and registered
callbacks. Stage remains 0x3724 bytes; the 0x90-byte STD header holds signed short
object/VM counts and a 128-byte ANM name. Cached source and mutable working data
have separate ownership; relative object pointers are fixed only in the copy.
The dynamic VM buffer at +1C8 is raw malloc/free storage, unlike the embedded
8+3 VM arrays whose real destructors run after the Stage destructor body.

Initialization snapshots the variant and publishes the primary Stage before
I/O, copies 0x118 camera bytes from the existing MainRuntime +434 projection and
registers update/draw/overlay priorities 12/2/5. Resource loading shares the
existing ECL filename scratch at 4D4F38. Each chain removal captures its manager
independently and reloads flag 8000 before leaving critical section 0. Unless
resource flag 1 retains it, reserved ANM slot `(variant & 1) + 3` is released even
when loading failed before acquisition. Final delete reloads the slot after
document destruction. Only matching primary/secondary globals are cleared.
Preserve the native signed nonnegative and unsigned upper bound predicates.

Stage drawing/overlay source now has independent review; see
[STAGE_DRAWING.md](STAGE_DRAWING.md). Stage update source is maintained in STAGE_OBJECTS.md; its script/culling/VM
services remain open. Dynamic resource
modes must remain represented in linked producer graphs: a graph with only
constant archive-mode calls incorrectly specializes away a native argument.
Source tests execute maintained lifecycle/chain/document/log code with real
VC9 CRT and explicit resource/acquisition/update/draw fixtures; original game
resources and dual-runtime equivalence remain open.


## Stage drawing and camera consumers

See [STAGE_DRAWING.md](STAGE_DRAWING.md) for the complete primary/overlay drawing
owners, perspective application, ordinary-camera selection, animation-layer
traversal and float timer offset. TH12 consumes Stage tint alpha after copying
it to the renderer, uses animation layers 26/27 in overlay setup and requests
transition `(3,30,0,0,0)`. TH11's 25/26 layers and final argument ten differ.

The first embedded VM's sprite gates the entire eight-VM pass; later sprites
alone do not open it. Stage layers 0..7 follow the perspective/fog restore;
overlay draws layers 8..11. Stage draw count/tint/accent are +2770/+2774/+2778;
renderer tint/enabled are +88ED4C/+88ED50. Copy the entire 0x118-byte camera,
preserving runtime offsets, rather than introducing duplicate globals.
Perspective uses near/far 30/1800, updates right from target cross up and then
reloads the renderer. Runtime camera selection deliberately applies the ordinary
camera first and publishes the selected index after setting the viewport.

Animation-layer traversal reads next after both the +48C callback and draw
service. A callback that sets destruction bit 10000000 still receives that
current draw. Its renderer receiver stays captured, while flag 8000 is reloaded
before unlocking critical section 9. Timer offset preserves previous, scales
outside the strict near-one interval and rounds fraction before truncation.
Overlay completion writes alpha FF, updates flags and then overwrites tint with
00FFFFFF; preserve the final overwrite. Original-resource drawing and full
Stage script interpretation remain open.


## Stage object streams, distortion and mesh publication

[STAGE_OBJECTS.md](STAGE_OBJECTS.md) covers complete Stage update, object update,
layer drawing, mesh reset and publication. Update retains thirteen owned skipped
bytes inside its 1742-byte extent; publication retains a three-byte skipped LEA
inside its 123 bytes. Neither analyzer body size is an acceptance boundary.

Object flags are +3, signed layer +2 and primitive stream +1C. VM index and
stride are signed shorts. Object update executes every nonnegative primitive
kind, samples instruction +3F0 and reads stride after execution, then clears
flag 1 only if no VM remains live. Header count reloads after each object.
Stage update runs object VMs, script, eight embedded VMs and optional three
auxiliary VMs in that order. It snapshots time scale after the main eight,
forces one before the first auxiliary call and restores only after the third.
Camera normalization precedes script execution; the final full camera copy
includes script changes without a second normalization.

TH12 wave reset height is 128, amplitude tapers from 24 by column, and a global
4B43CC/+7C gate suppresses mode one. The sphere path snapshots old radius before
subtracting two without clamping. Carried unnormalized displacement Z begins
at zero; normalized direction is a separate copy. Account for the preceding
argument push at 403603: [esp+18] at 403604 still holds phase Y, not radial work.
The shared random state advances twice for its final phase jitter.

Layer drawing uses mode mask 0F800000, coordinate/scale threshold 02000000,
fog mode 04000000 and depth-write control bit 12. These differ from TH11.
The culling offset is a local copy; accepted/rejected/drawn counters share
Stage +35B0/+35B4/+35B8 with the earlier vector projection. VM flags reload
after fog-state calls, and primitive stride reloads after drawing. Mesh reset
uses origin offsets 224/16, UV divisors 640/480, lower-only UV clamps and a
publication call even for negative rows. Publication copies complete vertices
from adjacent rows into each VM's +478 strip buffer. The six-word binding block
is the same physical mesh view; its destructor's rows-minus-one count agrees
with the publication loop. Full script/culling/VM ownership and original-game
runtime equivalence remain open.


## Stage culling predicates and sixteen samples

See [STAGE_CULLING.md](STAGE_CULLING.md) for complete 403F10/1503 source and its
actual layer caller. TH12 projects sixteen positions: eight box corners, four
middle-X/full-Z endpoints, two middle-X/center-Z samples and two quarter-Z
samples. D3DX projection retains count 16, both twelve-byte strides and the
actual camera/world matrix inputs. Translation receives a fully initialized
identity matrix before applying the offset.

Only strictly greater rounded center/eye distance rejects early; equality and
unordered comparisons continue. Projected depth includes zero and one. Min/max
updates are independent ordered comparisons, so a valid point updates both
initial bounds and NaNs update neither. Aggregate screen intersection includes
all four edges 32/416 and 16/464. TEST AH,41 with JP accepts FCOM equality;
confusing it with JNE gives a different result. Preserve the native status-mask
truth table rather than trusting decompiler boolean rewrites or TH11 branches.

The current natural C++ body retains a stack camera and an aligned frame,
1493/1503. Its real layer caller is 724/728. Fastcall, receiver-method and
argument-order private diagnostics did not restore native EAX camera input;
none grants exact credit or changes the maintained API. Controlled projection
fixtures verify all sixteen source points, float-round distance boundaries,
NaN/depth/edge behavior and actual layer counters. Original D3DX/game runtime
and exact culling calling context remain open.

## Stage script dispatch, three tweens and oscillator stack slots

See [STAGE_SCRIPT.md](STAGE_SCRIPT.md). The interpreter at 4049A0 owns 3120
bytes through 4055CF, including 104 bytes of opcode/oscillator tables after its
3016-byte executable body. All 685 instructions are reachable; 19 opcode and
seven oscillator destinations are internal instruction starts. The native
stack Stage argument and RET4 agree with the maintained ordinary interface.

Compared with TH11, TH12 adds an up-vector tween at E8, shifting fog to 134.
Opcode zero freezes the cursor and script clock while target, position, fog
and up tweens still run in that order. Reaching a future instruction advances
the script clock once. Signed instruction strides and jumps relative to the
live Stage script base remain distinct operations. Opcode 12 disables eye
offset without restoring up; opcode 14 uses the 4B4 VM stride and two real
resets across interpreter and ANM binding. Opcode 17 uses 17x7 or 17x17 meshes,
two genuine constructor dimensions, and existing binding-block destruction.

Oscillator mode 1 is normalized cosine minus one. Mode 2 uses normalized sine
and a doubled phase; mode 5 shifts phase by pi and also doubles phase for Z.
The push at 405446 shifts the stack slot read at 405453: it still contains
phase, not the sine result. Modes 3/4 leave time untouched. Synthetic source
examples distinguish these signals, retain unaffected camera components and
exercise timer wrap. Neither source tests nor size proximity establish exact
codegen, original-resource behavior or complete native product closure.

## Stage mesh allocation, row flags and draw callback

See [STAGE_MESH_CONSTRUCTION.md](STAGE_MESH_CONSTRUCTION.md). Constructor
40FF10/267 and row creation 4314D0/171 now have complete source. Constructor
address use independently exposes the previously uninventoried 40FF00/16
callback. Its only logical input is the VM in ECX; it loads the mesh at 498,
publishes the whole mesh and returns zero. Preserve its real address use and
the constructor's skipped three-byte LEA when comparing complete owners.

The runtime gate/file remain at 1AC/588, but TH11's VM offsets and flags do not
carry over. TH12 point count is 3FC, generated vertices 478, flags 47C and draw
callback 48C. Row creation requests script 51 at layer 1C and allocates twice
the column count. Only columns greater than two initialize Z/RHW/color and
point count; the smaller case only applies F07FFFFF to flags. The larger case
uses mask F67FFFFF and OR 06000000. Constructor rows additionally clear E0.

The six-word mesh allocation retains `rows*4-1` for both row arrays, plus full
rows-by-columns vertex and position arrays. It creates rows-minus-one VMs and
keeps their independent lifetime: binding destruction marks VMs for release,
while each VM owns its generated strip buffer. The integration driver uses the
actual factory, reset, binding, list publication, lookup, mesh publication and
binding destructor; only production pool allocation and ANM execution are
fixtures. Exact codegen and original-game runtime remain separate claims.

The complete 16-byte draw callback now matches cold with its actual publisher
and one reviewed linked call. Constructor 231/267 and row 153/171 still differ:
the current constructor swaps genuine row/column private placement, while
lookup/factory calls specialize their inputs in the reduced caller graph.
The interpreter with these actual callees is 3088/3120, update 1840/1742.

The separately reviewed alternate row at 431580/173 uses script 52/layer 1D
and writes point count even for columns at most two. All 58 instructions are
reachable; the owner was missing from the original inventory. No entry reference,
mapped-text E8/E9 caller candidate or file address constant was found; indirect
reachability remains unknown. No production caller is invented. Source and
bounded real-CRT examples now cover it. Independent dynamic factory/lookup calls
retain genuine service inputs and improve the cold owner from 159/173 with four
fields to 171/173 with all five fields. Factory layer/position register placement
and hidden-output/file push order still differ. The remaining 149-byte tail
agrees after field rebasing, a diagnostic that grants no exact credit. See the
alternate-row section of [STAGE_MESH_CONSTRUCTION.md](STAGE_MESH_CONSTRUCTION.md).

## Scene VM dispatch, alpha gates and renderer cache identity

See [SCENE_VM_DRAWING.md](SCENE_VM_DRAWING.md). The dispatcher at 45C900 owns
1264 bytes through 45CDEF, including one alignment NOP and two tables omitted
by its old 1151-byte analyzer span. Its 21-way selector and seven-way nested
selector retain all 28 internal destinations. The layer invokes draw callbacks
before dispatch; the dispatcher itself does not invoke them again.

TH12's active/visible gates are common, but primary alpha is branch-specific.
Basic quad/world paths require it; unknown modes return zero, fan dispatch has
no alpha gate, and primitive families capture geometry without that gate.
World state is applied before live mode/colors/count are reloaded. Immediate
parent XY, scale and Z rotation contribute to primitives; the composed position
helper preserves two float rounds per component. World-with-fog mode enables,
draws, disables, returns zero and does not restore a previously enabled state.

Strip state uses the receiver's texture/geometry but the live global renderer's
texture-stage cache at 4B5647. Fan unconditionally flushes the global batch,
disables depth writes, and then tests/sets the receiver's geometry byte at
4B5642 to one. These are different caches even when the pointers happen to
coincide. Native count subtraction and doubled point count wrap as unsigned;
no new guard is added. Source examples deliberately separate the two renderers
and replace the global during a D3D stage callback to exercise the final reload.

Complete fog enable (54 bytes/two fields) and fan drawing (246 bytes/ten fields)
now match cold with their actual maintained draw-state/flush callers and callees.
Strip 309/294, dispatcher 1276/1264, position 91/115 and actual Stage layer
720/728 retain full-size rejections. Native byte alpha reads, early shared
returns, aligned dispatcher locals, position temporaries and private rendering
helper context are concrete remaining codegen leads.

## World-state blend operation, matrix phases and wrapper differences

See [WORLD_VM_DRAWING.md](WORLD_VM_DRAWING.md). World state at 459A60 owns
648 bytes: its 617-byte code body, a three-byte skipped LEA, and a seven-entry
absolute table. World drawing at 45BCE0 retains the complete 1123-byte body.
TH12 blend mode 2 selects SRCALPHA/ONE and REVSUBTRACT; all other handled modes
publish ADD. Blend and filtering reload VM flags after their cache-change flush;
texture factor retains the color captured before its flush.

World drawing copies base 2FC to saved 33C when dirty 0C is set and override
8000 is clear. Scale precedes rotations X/Y/Z; flag 08 clears before the matrix
calls and 04 after them. Anchoring uses absolute rounded half extents. XY are
captured before world-state calls, while Z is reloaded with extra offset after
them. Texture invalidation checks U twice, ignores V alone, and includes UV
scales 50/54; texture matrix 37C receives those scales and the first UV corner
plus offsets. World geometry uses stride 20/FVF102 and the global texture-stage
operation cache independently from receiver texture/geometry caches.

Both adaptive wrappers call rotated geometry unconditionally in TH12, removing
TH11's zero-angle selection. Billboard failure bypasses submission; projected
submission preserves status while restoring all four RHWs. Owned-source tests
exercise real state/draw/wrapper bodies with explicit D3D/D3DX and lower drawing
fixtures; marker matrices establish call protocol rather than original numerics.

World drawing now matches the complete 1123-byte cold primary owner with 21
linked fields, including its actual state and D3DX bindings. Existing fan
246-byte exactness survives the actual world graph. State 624/648 and wrappers
47/45, 47/45 and 39/33 retain full-size rejection. The projected wrapper is
48/48 with seven differences after full replay. Dispatcher becomes
1396/1264 with an aligned 64-byte hexadecimal local frame versus native 24
after actual primitive integration;
actual Stage layer becomes 724/728. Register placement and original TU context
remain separate from source-semantic test success.

## Billboard depth masks and transform-only projection preparation

See [PROJECTED_VM_DRAWING.md](PROJECTED_VM_DRAWING.md). TH12 45B210/976 builds
a camera-facing quad from projected origin and camera-right distance. It
captures angle/translation, reloads camera for the second projection, and reads
dimensions/anchors afterward. The AH,05/JNP depth masks reject ordered outside
depth but permit unordered depth. NaN reaches the second projection and quad
writes; a positive ordered source gate changes behavior. Native uses the shared
exact square-root owner 408860 and two FSINCOS pairs for the captured angle.

TH12 45B930/338 only prepares the renderer world matrix, unlike TH11's larger
quad-emitting helper. Its name is corrected to PrepareProjectedAnimationVmTransform
in source, wrappers, test fixtures and bindings. Saved-matrix X/Y translation
is augmented; Z is replaced by composed VM translation. No quad or projection
write is added. Fixed receiver offset 4B5140 at 45BA48 must not be replayed as
an image address. Source tests verify untouched vertex fields, matrix-only
effects, depth edges/NaN, camera replacement and late dimension reads. Full
review of fog conversion control words corrects the earlier current-mode claim:
the FISTP operations temporarily select chop, then restore the saved control
word. See [FOGGED_VM_DRAWING.md](FOGGED_VM_DRAWING.md).

Transform preparation now matches its complete 338-byte primary owner and six
D3DX fields cold, including the fixed receiver offset. World 1123 and fan 246
remain exact in the actual renamed graph. Billboard is 926/976; the projected
wrapper is now 48/48 but seven bytes differ due to VM/renderer register and
submission-flags placement. Equal size grants no exact credit.

## Immediate scene primitive buffers and state

See [SCENE_PRIMITIVES.md](SCENE_PRIMITIVES.md). TH12 45CE60 through 45D8AD
now has maintained rectangle, gradient, two-pass expanded rectangle, filled
circle, outline, polyline and polar sources. Six dispatcher services return
zero; their previous void interfaces and binding symbols are corrected.
Untextured vertices are 20-byte XY/Z/RHW/color records through renderer
+8856B0, distinct from the 28-byte textured batch. The pointer-member address
is the strict capacity sentinel for outlines/polylines. Equality skips the
entire operation; rectangles/filled fans have no corresponding guard.

Texture-stage mode is checked/cleared on the live global renderer; geometry
is checked/updated on the supplied receiver. SELECTARG2 selects diffuse;
FVF 44 is unconditional. Rectangles/fans flush the global textured batch
after writing vertices, then disable Z writes. Submission reloads the buffer
pointer after callbacks. Outlines/polylines do neither operation. HRESULTs
are ignored. Polyline and outline submit original count-minus-one and count;
decompiler reuse of loop/stack variables must not replace those stack loads.
Fan and outline angle steps use stored float-rounded two-pi and the actual
exact AddAngles owner. Fan includes reachable six-byte loop alignment; the
outline owns a three-byte gap inside its complete 375-byte extent.

Cold complete comparison retains exact world 1123, transform 338, fan 246 and
fog enable 54 with every linked field and zero differences in the actual
primitive graph. New primitives remain nonexact: solid 520/562, gradient
526/566, expanded solid 148/148 with ten differences, expanded gradient
170/169, fan 392/413, polyline 303/313, outline 368/375 and polar 39/30.
Dispatcher becomes 1396/1264 and its aligned frame is 0x64 versus native 0x24.
All 22 affected owners have current cold reports and complete field inventories.
The bounded normal polar /fp:fast diagnostic is 32/30 with separate FCOS/FSIN;
it does not recover the native single FSINCOS or change the canonical profile.

## Fogged drawing and truncating color conversion

See [FOGGED_VM_DRAWING.md](FOGGED_VM_DRAWING.md). Complete read-only review of
45B610/791 and 45BAC0/534 corrects the earlier current-mode FISTP interpretation.
Each product conversion saves the x87 control word, ORs 0C00 into a temporary
word, loads it for chop conversion and restores the original word afterward.
Natural unsigned-char casts emit that protocol; no `_frnd` approximation or
inline assembly is required. The source driver verifies all four incoming
RC modes and restoration with the real VC9 i386 CRT.

Billboard first truncates each fog channel to int, then mixes RGB and fades
alpha. It uses the active camera eye, applies renderer tint and rejects full
fog before color writes/submission. Projected mixing retains fractional fog
channels and alpha, ignores renderer tint, measures transformed local vertices
from the first runtime camera eye and uses the current active camera's packed
color on the full-fog branch. Its captured range/color survive transform
callbacks that change the active camera, VM color or global eye. It writes
colors rather than projected geometry, and restores RHWs after submission.

Cold complete primary owners are 794/791 and 548/534, with 20 and 19 candidate
fields. All seven selected owners have complete current reports/inventories;
fan 246 remains exact, while dispatcher 1396/1264, strip 309/294, position
91/115 and Stage layer 724/728 remain nonexact. Neither new owner receives
exact credit. Incoming-mode tests do not establish unmasked exception,
out-of-range conversion or original-game runtime equivalence.

## Runtime worker stop and outer cleanup receiver

See [RUNTIME_SHUTDOWN.md](RUNTIME_SHUTDOWN.md). Complete worker stop 464C40/101
and pause record cleanup 41CA70/95 now match cold with all 14 fields and zero
differences. The worker reasserts stop/active flags before each one-millisecond
Sleep after a 200-millisecond wait times out. It reloads the handle for later
waits and CloseHandle; every non-timeout result, including WAIT_FAILED, reaches
close and clears handle/entry afterward. A null handle preserves all fields.
Neither thread ID nor the opaque +14 field is cleared.

Pause cleanup captures the element at receiver+0C and the global chain manager
before entering critical section zero. It independently retests runtime flag
8000 after actual chain removal; callbacks can therefore change which leave
path executes. The byte depth wraps naturally. The global pause record pointer
is cleared last and unconditionally, even after replacement or with no element;
the record allocation and its element slot are not cleared by this owner.

The outer cleanup 42F650/431 now has a reviewed contiguous boundary and all
148 instructions reachable. Caller44FB69 explicitly supplies EBX=MainRuntime,
confirming DirectInput8/keyboard/joystick receiver offsets 0C/20/24. Four font
releases are GDI DeleteObject calls, not CloseHandle. The complete outer source
is described below; five-owner cleanup42F830, worker startup/ownership and complete
production linkage remain open. Source/CRT fixtures cover these lower release
protocols, not concurrent-worker or original-game runtime equivalence.

## Complete main runtime shutdown source

The complete owner at 42F650/431 is now maintained in `MainRuntimeShutdown.cpp`;
see [runtime shutdown](RUNTIME_SHUTDOWN.md). Its ordinary dynamic receiver
naturally compiles to the observed private EBX convention. Actual worker,
pause/chain, sound enqueue and Pbg release bodies retain their private callee
relationships in the new producer. Runtime VM deletion uses the actual inline
vertex cleanup, and a reference to the world-buffer owning slot preserves the
native slot capture across Release and global replacement.

Cold complete primary ownership is 431 bytes with 35 linked fields. Canonical
comparison still rejects the first field at candidate offset 1 versus native
4: the three register saves move from before the sound-drain loop to after it.
A separate full-extent source-bound diagnostic finds only offsets 0..11 differ;
this is not exact or partial-match credit. Keep the original field manifest,
prologue/caller/TU frontier and full function extent intact.

The complete source/CRT driver verifies cleanup order, input reloads after
Unacquire, callback replacement of the renderer/global/owned slots, late VM
selection, vertex cleanup before delete, and null resources. Pause cleanup
clears its global before the enclosing allocation is deleted, so replacement
during that delete survives; VM globals are cleared after deletion. Four font
handles remain published, and each is loaded when its DeleteObject call is
reached. The five-owner dispatcher at 42F830 is now sourced as described below;
four cleanup bodies remain open. Source presence and these bounded fixtures do
not establish native product or game equivalence.

## Ending teardown and real worker lifetime

See [RUNTIME_SCENE_OWNERS.md](RUNTIME_SCENE_OWNERS.md). The five-owner dispatcher
42F830/141 now has complete source and fixed bindings to all five cleanup
owners. It reloads each global when reached, deletes the captured allocation
and leaves global clearing to those cleanup bodies. The title is now sourced
as described below; three bodies remain open. The ending parent/child at 410EA0/405 and 410A50/178 now match cold exactly.
The ending role follows the initializer's e00.msg/e01.msg/... selection, not
an assumption from its four renderer file slots.

Ending cleanup captures each chain manager separately, then deletes its child
and releases document slots 28..31 with a fresh renderer for each slot. Destroy
uses the initially captured file; delete reloads the pointer from that captured
slot afterward. Tail script/global clearing overwrites callback replacements.
The child captures the renderer after its first worker stop, searches primary
before secondary, marks five IDs and eligible related VMs without unlinking,
then clears each ID. Automatic member destruction stops the worker again.

The worker's single-slot native vtable, 21-byte constructor, 16-byte virtual
destructor and 36-byte scalar deleting destructor support a real C++ virtual
lifetime with unchanged physical offsets. All three now match cold. The
constructor fills a reviewed prior inventory gap with no known entry reference;
its source does not invent production reachability. The two compiler alias
spellings of the deleting destructor share one entry and receive one owner
credit. All five new exact owners cover 656 bytes and 46 linked fields.

Affected Stop remains exact. The dispatcher remains 139/141 because native
also saves/restores ECX, and actual dispatcher/ending bodies leave the outer
shutdown's 431/431 first-12-byte scheduling frontier unchanged. No padding,
unused ABI input or shifted-field acceptance is used. Three source/CRT drivers
pass real chain, VM and document cleanup with explicit Win32/four-lower-owner
fixtures, live replacements and null cases. Original-game equivalence and
complete product ownership remain open.

## Title lifetime and native RTTI names

See [TITLE_SCENE_LIFETIME.md](TITLE_SCENE_LIFETIME.md). Native RTTI identifies
TitleInf with a TaskInf base and independently names the worker ThreadInf.
The title's sole vtable slot is a size query, not a virtual destructor. The
0x5C38 extent agrees across allocation, that method and the full constructor
memset. Source uses a nonvirtual title destructor and actual worker member.
It preserves the constructor's final whole-object clear, including wiped
selection defaults and vptrs, followed by flags set to 2 and global publication.

Cold complete constructor201, size6 and release28 now match with all seven
fields and zero differences. A bounded support-TU `/Ob2` candidate allows the
actual worker constructor to inline as native does, while the title primary
stays `/Ob1`. This does not recover original production flags or TU partition.
The 440-byte destructor retains exactly two register operand differences at
358/363 (EAX versus native EDX for the exit ID), despite complete ownership and
all 36 fields. No equal-size or register-masked acceptance is granted.

Destruction stops the worker, freshly removes both chains, frees file slots
24/25, visits exactly 100 replay pointers, signals event1, then frees current
pending storage and clears the title global before automatic worker destruction.
Callbacks can replace later replay selections or pending storage and rearm the
worker for its second stop. Each file Destroy/delete pair captures its slot but
reloads the allocation pointer after Destroy; later slots use fresh renderers.
The global release helper deletes its original captured scene despite global
replacement. Three actual source/CRT drivers pass these paths; existing exact
ending/worker owners remain exact in rebuilt affected contexts, both caller
frontiers remain nonexact, and three lower owned cleanup bodies remain open.

## Replay cleanup, POD heads and automatic cursor lifetime

See [REPLAY_SESSION_LIFETIME.md](REPLAY_SESSION_LIFETIME.md). Replay allocation
extent 2E0 and eight cursor members at A8/stride24 follow actual factories.
Input chunks allocate 18B0 and end in a 12-byte link at 18A4. The channel helper
saves next before deleting each value; empty-value nodes survive, and neither
head nor chunk count is forcibly reset. Channel heads must stay POD: assigning
them the owned-link destructor would add native-absent automatic unlinking.

Session teardown deletes metadata without clearing it, then eight channels,
payload and eight buffer pointers, clearing only payload/buffer members. It
freshly removes update, auxiliary and draw chains, taking each manager before
critical entry and independently retesting the leave flag. The global replay
pointer is cleared only when still equal to self. Eight automatic cursor
destructors then unlink in reverse order before the caller frees the owner.
Actual title and dispatcher sources now call this C++ lifetime, leaving only
the secondary-session and gameplay cleanup bodies declared. Bounded real-CRT
examples cover traversal, late replacements and conditional singleton cleanup;
whole-game runtime equivalence and production linkage remain open.

The channel helper93 and cursor constructor51/destructor37 now have complete
cold zero-difference primary PE/MAP/PDB comparisons with all linked fields.
A natural `previous = next = 0` owned-link assignment recovers both standalone
cursor and inlined chunk store order. The session candidate needs `/EHs` to
retain native EH/stack-receiver code under the current whole-program graph;
`/EHsc` proves the frame away even after separating helper source. This is a
candidate compile context, not recovered production flags.

Session destruction now compares over all 429 bytes and 38 linked fields with
four remaining register operand differences: payload load/push uses candidate
ECX and buffer load/push uses EDX, versus native EAX. It receives no exact
credit. All eight affected earlier exact owners remain zero-difference; title
destruction still differs by two operands, dispatcher remains 139/141 and the
outer source-bound diagnostic remains confined to its first 12 bytes.

Replay integration exposed a context-dependent ABI change: `/EHs` on replay
support alone still permits an EAX receiver in the title graph, growing title
to 441. Uniform `/EHs` restores replay stack passing but leaves an eight-byte
EH-state store at title's final worker stop (448 bytes). Retaining `/EHsc` on
actual worker/worker-lifetime support while using `/EHs` in the caller context
restores 440 and its prior two operand differences. The three exact title
owners remain exact. These are candidate compiler contexts, not original TU
provenance or whole-product closure.

## Gameplay cleanup reveals embedded VMs and AsciiInf

See [GAMEPLAY_SCENE_LIFETIME.md](GAMEPLAY_SCENE_LIFETIME.md). Native RTTI names
the 4B43B8 owner AsciiInf with a TaskInf base. Its 18FC4 extent contains separate
VM members at14/4C8 and three chains at0C/10/18FC0. Final frees940/48C are VM
member cleanup in reverse order. Construction clears the entire object after
member construction, wiping vptr and VM defaults before publishing defaults.

The provisional gameplay owner4B44F8 allocates4F8, with worker10 and VM30. Its
4A8 free is automatic VM cleanup, followed by worker destruction and a second
Stop. Body order is worker stop, update/draw removal, document slots5/6 then1,
capture ASCII/clear gameplay/delete captured ASCII, fresh slot0, recording save,
fresh recording-workspace capture and cleanup, then automatic members. Gameplay
is cleared before nested cleanup and is not cleared again after later callbacks.
ASCII is cleared before its automatic VM cleanup. Both timing points matter.

Recording finalization43D2E0 actually compresses/packs and writes files; the
caller ignores failure. Its639-byte body and startup42EB10/238 remain declared
boundaries. The recording view only projects its two cleanup pointers, not the
full allocation or format. Cleanup keeps its captured workspace even if freeing
the first pointer changes the global, then clears that global unconditionally.

All six complete ASCII/gameplay owners now match cold with exhaustive linked
fields. Actual Stage array construction supplies the genuine VM-constructor
callback use needed to preserve native ECX under LTCG; a direct-only context
changed it to ESI, grew the gameplay factory to119 and changed same-size ASCII
constructor code. No fake ABI is added. Actual source/CRT examples test nested
cleanup, live replacements, ignored save errors and rearmed worker teardown.
Whole-product/runtime closure and original per-TU profiles remain open.

The dispatcher context also needs gameplay/ASCII support on `/EHs`; its `/EHsc`
support variant changes replay's call to EAX and produces 140/141. The bounded
`/EHs` variant restores native stack passing and 139/141, without fake ABI
declarations. All eleven earlier affected exact owners stay zero-difference.
Title/replay remain two/four operand differences; outer shutdown remains 431/431
with its source-bound diagnostic confined to the first twelve bytes.

## Complete runtime session cleanup source

The final top-level declared cleanup, `422290/1135`, is now maintained in
`RuntimeSessionLifetime.cpp`; see [session lifetime](RUNTIME_SESSION_LIFETIME.md).
This adds source presence for the five-owner dispatcher, while twelve lower
cleanup/retention services still require bodies. No runnable native product or
runtime equivalence is claimed. The provisional session factory allocates 78h;
its `+8` is an update chain, correcting the older dialogue-state interpretation.

Mode-dependent retention preserves the target's unguarded owner dereferences,
exact `666FC0h` clear at pool+14, two separately cleared counters, replay
auxiliary/draw-only resume and post-callback mode/variant reads. Overlay uses
ASCII file18FB4/id18FBC, script12h/layer17h at (480,392,0). Audio cleanup visits
60 records, clears only queue ids[0], ignores status HRESULT and reloads the
buffer after GetStatus. Final color uses resource flags after those callbacks.
Cell 4CE55C is a scalar status word (ending0/session1), not an owned pointer.
Main+9C0 is recorded as a larger partial projection, without enlarging the
unproven original main owner. Settings at 4B0C40 similarly project existing
storage; signed continue count+84 saturates at 9 without a lower clamp.

The new source-semantic driver links actual session/helpers and maintained
Stage/replay/master/VM/document/chain owners with explicit lower-service
fixtures and larger aliased main backing. Actual session/helper and dispatcher/outer producers link the full new
body. The independently controlled ending/worker/title/replay/ASCII/gameplay
recipes retain their prior lower boundaries and are cold-rebuilt for changed
headers/types. The integrated ending graph changed the private EBX receiver to
stack and grew 405 to 413, while child178 stayed exact; that diagnostic receives
no exact credit. Controlled owner exactness and native product closure remain
separate claims. Private
EAX/EBX receiver calls remain evidence for reconstructing actual lower bodies,
not grounds for fake ABI parameters. Current private reports are under
`.analysis/runtime-session-lifetime/`.

The final controlled replay retains all 17 affected earlier exact owners.
Continue26 and sound-stop77 add 103 exact bytes with three complete linked
fields. Title destruction remains 440/440 with two operand differences and
replay429/429 with four; session1138/1135, overlay83/88, dispatcher138/141 and
outer439/431 remain unaccepted. Both CRT drivers pass, and the final receipt
audit finds no missing or stale configured family. The integrated ending413
experiment and its receipt remain as compact context-sensitivity evidence;
current controlled ending405/child178 are cold zero-difference owners.

## Session child ownership, registration and retention

See [session child lifetimes](SESSION_CHILD_LIFETIMES.md). Actual distortion
cleanup40D9C0, replay owner cleanup431ED0 and retention preparation41DBC0 now
replace lower boundaries of session422290 in integrated caller recipes.
Factories40DAA0/431FB0 allocate C0/2E0, publish globals after whole-object clears
and preserve captured allocations across startup/failure cleanup. Both factories
have real callers in startup421CD0. Distortion timer24 and replay timers10/24
construct before memset; repeated D8h state partitions at38/110 explain paired
pre-clear zero/one/999 stores without proving original nominal types.

Distortion registration229 uses update23/draw10; replay registration264 uses
update9/draw61. Actual dynamic priority inputs restore the former from an
incorrect217-byte fixed-only compiler context. The inline distortion constructor
recovers factory94. A controlled /EHs replay-owner context retains nested replay's
native stack receiver and recovers cleanup216 from a217-byte EAX-call candidate;
constructor104, initializer264 and factory70 remain exact. These are compile
candidates, not recovered original TU/exception flags.

Replay owner cleanup deletes exactly25 raw slots at204, reads later slots when
reached, leaves their words untouched and clears its global unconditionally.
Retention captures host 43E4 without a guard, releases eight child IDs40..5C,
deletes captured child6D30 and then rereads resource flags. Bits0/3 retain
renderer slot27, host retained-file pointer6CE4 and data6D34. Otherwise document callbacks can
replace the captured slot allocation, renderer/global host and data; deletion
uses the reloaded captured slot, while retained-file/data use the captured host and
late data pointer. Seven complete cold owners total1106 exact bytes/57 fields;
distortion cleanup215 and child-ID cleanup101 remain complete nonexact bodies.
Independent exactness, source runtime examples and whole native product closure
remain separate. Current private evidence: `.analysis/session-child-lifetimes/`.

## Host VM members and retained-file pointer

See [host/references lifetimes](SESSION_HOST_LIFETIMES.md). Host factory41DF40
proves6D50h. Constructor242 constructs arrays8/8/2/4 at10/25B0/4B50/54B8 and a
standalone VM678C before whole-object memset. The VM's +478 free explains6C04;
this is automatic member cleanup, not a separate temporary. Two timer flags at
6CD0/6D2C also clear before memset. Flags2/global43E4 publication follow.

New468-byte precleanup evidence identifies6CE4 as the retained animation-file
pointer passed to MarkMenuFileAnimations. Its first resource9 decision precedes
child6D30 deletion; its second decision about data6D34/cache4CE8A0 is fresh after
that callback. It unpauses update, releases three IDs, clears ten state words,
marks/clears ten IDs and sets flags1C0/state0. Full destruction repeats ID cleanup
after chain removal, captures renderer/file6D44 for final marking, clears its
global, then destroys standalone VM and arrays4/2/8/8 in reverse order. Late
singleton publication during VM frees survives both destructor/global release.

References destruction uses actual VM members14/4C8, file10/dataA2C, resource
bit1, captured slot7 and cache4CE8A8. A lifetime prefix suffices for that full
415-byte owner; the complex C59Ch constructor266/startup1557 remain open and
are not replaced by a simplified constructor. Host constructor242, factory150
and global releases28/28 have full cold zero-difference owners (448 bytes and
30 fields). Startup339 retains two private EAX/ECX operand differences; host
precleanup468, destructor775/742 and references417/415 remain unaccepted.
The /EHsc references candidate removes extra /EHs member-state stores but does
not close its slot-address frontier. Source/runtime fixtures, native codegen,
nominal provenance and product closure remain separate claims.

## Host state loading and cache consumption

See [host state loading](SESSION_HOST_STATE.md). Complete loader41D3B0/334
acquires slot27 using table4B452C entry12, then consumes cache4CE8A0 or selects
the path at `6 + 2*[4B0C90] + [4B0C94]`. Table/index reads after acquisition
remain fresh. The cache path copies data to host6D34, calls the observed RET-only
trace421980 with format/path and clears the cache. The load path clears shared
workspace4D4F38, concatenates the selected filename and calls LoadResourceFile
with null size output/archive mode0. Its result overwrites data6D34. Failure
keeps the acquired file and does not perform the success-state reset.

Success resets timer6CC0 to frame-1, writes-1 to6D38/6D40 and snapshots score
4B0C44 at6CDC. A cache published during loading survives because the cache branch
was already selected. The source uses existing allocation/lifetime views and
an independent field projection; it adds no invented constructor or resource
cleanup. Original table/selection identities and whole native product linkage
remain open. The real-CRT driver uses bounded acquisition/load/log fixtures and
actual loader/trace; these examples are separate from original-game equivalence.

## Actor-file records and projectile asset lifetime

See [session actor files](SESSION_ACTOR_FILES.md). Factory4097F0 proves4DEBE0h;
records64..4DEBDB are exactly2001 elements of9F8h. Each contains a real VM at8,
so destructor4094F0's generated-storage pointer480 is the VM's own478 field.
Construction clears timer flags at4F4/508, thirteen710+34*i fields and9E8.
Those thirteen partitions have their timer first; using an existing tween type
would incorrectly move the flag to728. Complete comparison caught that error.
Parent construction builds the array, then raw-clears the full allocation and
publishes4B43C8, overwriting VM sprite defaults and timer initialization state.

Startup loads slot6 `bullet.anm`, points10 at the first record, sets the final
record's word532 to5 and registers update21/draw31. Reset marks the file's VMs,
raw-clears all2001 records without destructor calls and restores that pointer/word.
Cleanup4096D0 captures a fresh manager for each chain, independently reloads lock
flags, then reads renderer/file after chain removal. It clears the singleton
before automatic reverse destruction. Late member-buffer and singleton
publication follow actual C++ lifetime order; global release frees its captured
owner and preserves a replacement. Slot6 document release is a separate owner.
The asset identifies projectile use; original class names and usable capacity
remain unproven. Source examples, independent exact codegen and whole product
closure remain separate.

The bounded retained-pool follow-up425A00/270 proves2664 records at14 of stride
9D8: their666FC0-byte product equals the existing retention clear. Child cleanup
425900/63 frees92C then478, consistent with VMs4B4/0; the parent clears4B44F0
before reverse array destruction. These were unsourced leads at that checkpoint;
the following section records their subsequent implementation.

## Retained pool and VM constructor address use

The subsequent [retained-pool reconstruction](SESSION_RETAINED_POOL.md) now
sources those owners. Records have two actual VMs at0/4B4, timers988/99C and
stride9D8; all2664 records fit exactly in the666FC0 retention clear. Parent
construction clears666FE4h, sets flag2 and publishes4B44F0. Startup registers
update22/draw27. Destruction clears the global before reverse record order and
secondary/primary VM cleanup. Inline parent construction keeps factory198 and
the independent constructor57, both with full zero-difference comparison.

All seven complete owners now match in their documented cold contexts, totaling
845 bytes/all53 fields. The first record-constructor context emitted44/40 because
VM construction selected ESI instead of native ECX. Actual host VM arrays take
that constructor's address for vector construction. Retaining both actual
factories in a controlled diagnostic preserves ECX and recovers full40/40,
without changing source declarations or constructor body. This is caller/TU
evidence, not a recovered original combined entry point or native-product proof.
The old44-byte context remains a nonaccepted diagnostic.

The same genuine host address use also recovers actor-file recordCtor4094B0
from61/59 to full59/59 with its sole call field, without source or declaration
changes. Actor-file startup remains253/248 in that context; its private
acquisition/log frontier is not resolved by this VM-specific finding.

The real-CRT driver checks dirty record construction, timer offsets and all5328
reverse generated-buffer frees with late pointer/global publication. Actual
session tests now use the pool body and complete allocation for retention;
fixtures and original-game equivalence remain separate.

## Final direct session cleanup services

The [lower session cleanup reconstruction](SESSION_LOWER_CLEANUP.md) now
sources4280D0/231,43DC30/273,44A120/267,40FA30/193,406930/482 and settings
helper422D70/90. Three full cold primary PE/MAP/PDB owners match with691 bytes
and all73 fields: list231, three-chain267 and file193. The two VM owners remain
281/273 and490/482 with an extra EH-state store and remaining scheduling/ABI
differences; settings stays86/90 with
its honest logical notification boundary. All complete candidate fields are
separately source-bound, granting no exact credit to these three frontiers.

The list saves its next element before virtual slot10, rereads the current
links for unlinking after that callback, deletes the captured element and leaves
its head unchanged. Three-chain cleanup clears4B4534 before releasing captured
ID3C, then clears that field. File cleanup40FA30 marks file10 animations before
its two chain removals; this corrects the earlier omitted marker. Owner406930
has three removals8/C/520, not four. It captures bindings504 before global clear,
deletes the captured child, clears504, then loads raw data500 late, and finally
runs actual VM4C cleanup. Member/free callbacks can republish globals or fields;
unconditional post-call clears and captured allocation deletion are retained.

Its selection case releases/clears ID40, adjusts settings by10, then reloads
ID40 before the ordinary three-ID release. Settings current8/limit90/step94
extend beyond the old88h prefix. A cap already reached suppresses even negative
amounts; strictly exceeding it clamps and notifies event2/value0. Quotients use
current and step reloaded after notification, not cached pre-adjustment state.
The real-CRT fixtures provide98h settings backing through a linker alias.

Read-only review finds420F90's13-byte analyzer body is only the entry to a
switch through421334, without a return. Its maintained boundary now explicitly
needs review; no stub or exact claim is supplied. The complete switch,
constructors/startups and callbacks remain open. The dedicated CRT driver checks
saved/fresh links, late chains/flags, file marking, replacement publication,
settings reloads and actual binding/VM destruction; the expanded parent driver
uses all five real lower bodies. Original-game equivalence is still untested.

A single primary-TU `/EHsc` follow-up, with all support profiles fixed, removes
43DC30's EH frame and emits209/273. For406930 it yields482/482 and all45 bound
candidate fields, but the manager DIR32 is at133 instead of native130. The full
Oracle rejects that equal-size owner; no exact credit or canonical recipe
change follows. Compact recipe/receipt/decoding findings retain this failed
hypothesis without retaining another disposable producer family.

The complete integrated session/dispatcher/outer owners are1140/1135,138/141
and439/431 with all116/16/35 candidate fields bound and no exact credit.
Continue26 and sound-stop77 remain exact; overlay remains83/88. Both source
CRT drivers and lightweight CI pass; every configured receipt is current, with
none missing or stale. Current comparison families and compact findings remain;
reproducible test executables are pruned.

## Complete host event switch and flag-bit helpers

The [host event reconstruction](SESSION_HOST_EVENTS.md) closes the false13-byte
420F90 boundary: the complete owner is960 bytes through42134F. Explicit span
review, seven destination CFG traversal and neighbors account for263 reachable
instructions, three loop-alignment bytes, two tail-alignment bytes and a28-byte
absolute jump table. No maintained owner overlaps; no external interior
references were found. No analyzer database mutation or inventory refresh was
used to replace the maintained boundary hypothesis.

Seven ordinary C++ cases now preserve label/digit/separator/effect ownership.
Event0 releases/clears/recreates eight digits from the current ASCII file and
binds spriteF3+digit through each VM's own file. A sticky nonzero state controls
bit1; zero does not force a final digit. Separators use original input thresholds
1000000/1000 and sprite101. Events0/1 set6CB8 before creating effect4E into6CB4,
without releasing the previous effect ID. Case5 is a no-op shared epilogue.
Host/file/renderer/ASCII/slot mutation during actual factory callbacks is
observable at the subsequent native loads and returned-ID stores.

The newly sourced64-byte461D40/461D80 owners set/clear mask2 in flags47C and
related VMs when marker018 permits. Neither changes a missing caller ID.
Complete cold primary candidates match size and both fields but differ at
operand bytes1/8: native ECX versus candidate EAX ID load/push. No exact credit.
Dispatcher is828/960 with32 bound external fields and eight differing local
fields. The full canonical comparison retains fixed local destinations and
rejects the candidate; no cropped or masked acceptance is used.

Actual event/factory support restores the settings helper's native EAX settings,
EBX amount and ESI host/EAX event call without changing its body. The helper
remains86/90: native saves ECX/ESI/EDI at entry; candidate saves EDI then ESI
only after the cap check. This is genuine callee/caller context evidence, not
recovered original flags or exactness. Original other incoming callers and the
VM interpreter remain open. The dedicated real-CRT driver uses actual factory,
pool, script binding/publication, lookup, sprite binding, release, flag-bit and
settings/event sources, with explicit interpreter/Win32 fixtures. It passes all
seven events, thresholds, callback replacements and real settings notification;
original-game runtime equivalence remains unproven.

The complete dispatcher inventory also isolates the missing two external fields:
VC9 shares the factory/store tail of cases2/3/4, emitting9 factory call sites
instead of native11. All other external identity counts agree. The native
seven-entry table and all candidate local destinations remain explicitly
recorded; the differing fixed offsets are never normalized for acceptance.

## Handoff cleanup and current-state guidance

The operator requested handoff after host-event work. The already-running cold
builds and complete affected checks finished; no further reconstruction was
started. [The handoff](RE_HANDOFF.md) is now a compact current-state document,
with original constraints, authoritative ledgers, controlled-context distinctions,
known nonexact owners and focused resume commands. Older statements that direct
session cleanup services or420F90 still lack bodies are superseded. Historical
compiler results remain tied to their named producer contexts.

Setup now recommends `ghidra.py initialize` for a missing private project;
`import`/inventory export are unreviewed bootstrap operations, not resume steps.
That earlier conservative cleanup retained configured families/receipts while
removing superseded support objects and scratch outputs. The operator later
superseded that retention rule: all rebuildable families and receipts are now
disposable after verification. The former `.analysis/handoff-cleanup/` audit was
removed; no current report or backup archive is promised at that path. Private
inputs, both Wine prefixes, the analyzer database and operational configuration
remain protected under [the current artifact policy](RE_ARTIFACTS.md).

## Operator-requested removal of historical evidence

The earlier conservative cleanup retained every configured comparison family
and compact raw reports. The operator subsequently clarified that historical
evidence was unnecessary. All generated `build/` comparison caches, including
receipts, and historical `.analysis/` reports/experiments were then removed.
Operational state under `.analysis/factory-runtime/` and the small ignored
`.analysis/helpers/` conveniences remain. The earlier
`.analysis/handoff-cleanup/` audit and storage files were discarded as well;
there is no secondary archive. The prior acceptance events remain recorded in
source/recipes and ledgers, while fresh validation requires rebuilding a
selected owner. This policy supersedes earlier statements that raw evidence or
current compiled families must always be retained.

## Candidate origin and boundary review closure

The current pending inventory review is complete; the decisions and repaired
extent tables are in [ORIGIN_BOUNDARY_REVIEW.md](ORIGIN_BOUNDARY_REVIEW.md), with
totals generated in [PROGRESS.md](PROGRESS.md). Canonical-byte CFG and incoming
reference checks were separated from archive provenance, source presence and
exact acceptance. Unknown authorship remains explicitly indeterminate. Pinned
VC9 section fingerprints classify library-family exclusions at medium confidence;
COMDAT aliases and unchecked relocation fields supply no exact credit. Original
PE import descriptors independently bind the import-thunk exclusions.

Private switch tables/maps now belong to their reviewed owners. The most serious
overgrown spans were floor at `493290`, which absorbed unrelated code through
`493EB8`, and cos local continuation `493A48`, which extended to remote shared
exit `49570A`. Their physical ends are `4933B0` and `493AD8`; fallback `493DE4`
and exits `4956FE`/`49570B` remain external. The floor fallback is a separate
inventory-closure lead.

The two interleaved-table copy bodies at `47A330`/`47A6A0` each account for 711
code, 120 table and 38 alignment bytes. Negative table indexes are genuine and bounded.
Both fingerprint memcpy/memmove, so the exact public symbol remains ambiguous.
Library funclets, shared exits and assembler labels can overlap parent spans;
reviewed exclusions must not become standalone exact owners merely by counting
them as reviewed candidates. No maintained source, exact recipe or historical
acceptance record changed. The read-only analyzer project and target were
preserved; temporary exports/audit scripts were discarded under the artifact
policy after retaining these findings.

## Reconstruction dependency order

The [roadmap](RE_ROADMAP.md) replaces isolated-function selection with bounded
dependency packages. The next package maps the animation VM at `00455630` to
actual lower providers and callers, fills its missing shared services, then
reconstructs helpers, the complete interpreter and its consumers. This owner is
still declaration-only despite existing calls from binding, update, events,
menus and Stage source. The generic secondary interpreter at `00467170` already
has maintained source and is a separate reuse boundary.

Subsequent batches assemble rendering/Stage, generic scripts/actors, session
owners, game systems, audio/replay/UI and scene transitions before native
product closure and runtime comparison. Host-event caller leads remain in R05.
Dependency readiness requires supported behavior and ABI; exact acceptance
still requires its own complete cold zero-difference comparison. Existing exact
producer contexts are preserved while actual caller/TU questions are revisited.
The roadmap changes the work order, not ledger states or whole-build closure.

## R00 native animation VM dependencies

[The R00 register](ANIMATION_VM_DEPENDENCIES.md) now supplies the complete direct
callee/caller and parameter-helper contracts for `00455630`. Independent raw
decoding finds 271 direct calls to 40 entries, plus three dynamic calls. Existing
source covers 21 target entries, CRT providers cover five, and fourteen owners
remain missing. Those missing dependencies establish R01 A/B/C and R02 A target
groups; broad file/input/device reconstruction is not a prerequisite for this VM.
Related/inherited VM creation recursively enters the interpreter through real
script binding, so its producer context is not a simple acyclic graph.

A whole-text E8/relative-target scan adds four actual caller gaps to the
analyzer's direct-call set: `00406440..00406446`, `0041B490..0041B4C5`,
`004219C0..004219DE`, `00458960..0045898D`. Generated draw callback
`0045DF30..0045DF49` is also untracked. These are explicit ownership leads;
R00 does not insert source/exact mappings for them.

VM +4AC is a sprite-selector callback with ECX VM/EDX input and an EAX result
used by sprite binding. VM +4A8 returns status: its nonzero branch bypasses the
usual animation-scale restore. Both differ from event +494, update +488 and
draw +48C, and their concrete installation provenance remains R05/R06 work.
The generated-storage owner has known update/draw targets and uses real
allocation/free, RNG and a separately located FSINCOS helper.

[Architecture](ARCHITECTURE.md#startup-and-storage-roots) records the actual CRT
XI/XC order and game-entry/data roots. In particular, startup registers callback
`0042F560` through `AddToUpdateChain`; that callback sets animation scale and
seeds the two distinct RNG states using the low word of timeGetTime. Runtime
vector aliases and scalar precision are retained without inventing original
class members. R00 leaves all reconstruction/acceptance ledgers unchanged and
advances the next package to R01 A, not to a claimed implemented VM.

## R01 A timer services and wrapping integer conversion

[The timer package](ANIMATION_VM_TIMERS.md) supplies complete source for
`00406340/52` and `0043ADB0/20`. Both cold VC9 linked-PE owners are exact with
complete PDB ownership and one external field each. Ordinary declarations
naturally produce EAX tween and ESI timer/EAX frames, without synthetic ABI
arguments. The timer-reset prefix is physical, not an original class claim;
initialization preserves other flags and an initialized timer's scale pointer.

Frame subtraction wraps integer NEG before conversion to float, including
INT_MIN. The real-CRT i386 examples cover this edge, both reset branches and
scaled offset behavior. The called offset provider was a 106/96-byte
frontier at this checkpoint; its supported ABI allowed the two helper
bindings without granting the provider exact credit. It later matched in the
[Stage drawing graph](STAGE_DRAWING.md#exact-timer-offset-at-00464a20): both
paths must reread the published float before truncation, and the near-unit
addition must load the fraction first. R01 B's six tween initializers were
the next source package.

## R01 B typed tween setup and capture frontiers

[The initializer package](ANIMATION_VM_TWEEN_SETUP.md) supplies complete source
for the six VM pair/color/alpha setup owners. Both scale owners (138 bytes each)
and secondary alpha (118 bytes) pass cold full-extent zero-difference comparison
with exhaustive scale bindings and native private ABIs. Two 216-byte color
owners remain nonexact with 50/46 byte differences in capture/register/store
scheduling. Primary alpha remains 130/132 with candidate DL mode/RET8 versus
native stack mode/RET12. Equal size never grants the color owners exact credit.

Color inputs are captured after control clearing and before endpoint stores;
real-CRT checks cover both alias scenarios, byte zero-extension, pair payloads,
control preservation/clearing and timer initialization. Inline three-argument
vector construction did not restore native capture scheduling. R02 B's actual
VM context is the next discriminating producer for these three frontiers; retain
the independent context and carry unresolved questions to R09 if necessary.
R01 B's source dependency gate passes; R01 C is next.

## R01 C generated storage and the native x87 primitive

[Generated animation](GENERATED_ANIMATION.md) now has complete creator/update/
draw source and two distinct polar members. The formerly untracked draw owner
`0045DF30..0045DF49` is reviewed and registered without changing the analyzer.
Its callback publication is the sole mapped incoming entry reference and both
neighbors are separated by INT3 padding. Origin remains indeterminate.

The native polar receiver save/reload suggested inline assembly. One bounded
MSVC i386 hardware-primitive experiment reproduced all 30 bytes; retained x87
source naturally gets compiler-generated receiver storage and RET8. Both selected
polar owners are cold exact, with complete primary PE/MAP/PDB ownership and no
external fields. This is supported native FSINCOS behavior, not raw target-byte
storage, fake ABI parameters or a claim about original class names. Earlier
C++ cos/sin candidates were 34 bytes with two CRT calls. Other historical polar
frontiers remain unchanged until their own packages select a replay.

Creation consumes 65 secondary RNG draws, preserves allocation/publication order
and initializes 31 ring points. Update wraps negative UV by shifting all 33
vertices, uses the same drift for U/V, accumulates ring Z and closes the fan with
a complete vertex copy. The real-CRT test covers these behaviors and replacement;
only the fan draw service is a fixture for callback forwarding. Creator/update/
draw remain full 775/805, 604/598 and 29/26 frontiers. Their next discriminating
contexts are the actual VM in R02 B and fan-provider callers/TU in R03, followed
by R09 convergence where still unresolved. R02 A is the next source package.

In the actual interpreter graph, the native generated creator uses one
rounded position snapshot for both the center and the ring-point update.
Writing that snapshot by reference removes a second return temporary and
recovers the native 28h local frame without changing the interpreter or
callback bytes. See [the current creator frontier](GENERATED_ANIMATION.md#retain-one-position-snapshot-across-generated-creation).

## R02 A selector maps, writable fallback and x87 return precision

[Animation VM arguments](ANIMATION_VM_ARGUMENTS.md) now have four complete owners.
Integer read and both destinations are cold exact at 211/162/104 bytes, including
all table/map bytes, 21/14/11 linked fields and fixed local destinations. Unmatched
destinations retain the exact writable operand pointer; guarded selector gaps do
not automatically reference a VM/global cell. Primary `g_PrimaryRandomState` and
secondary `g_TextRandomState` remain distinct storage, and globals are actual
MainRuntime aliases without duplicate definitions.

A real-CRT precision check exposed that integer arms of the float reader retain
16777217 in ST0 until a caller narrows it to float. The maintained double-return
prototype expresses that supported contract; RNG unit/range values are float,
while raw unsigned random words retain all 32 bits. The revised reader remains
544/568 with three missing post-call float store/reload pairs. Native providers
already return rounded floats. A single strict-profile experiment produced 868
bytes and was rejected; no volatile stores or padding were introduced to force
size. The full candidate decoder covers all 48 fields, with no exact credit.

The source driver passes writable operand scenarios, truncation, precision,
position/rotation/global aliases, both RNG state routes and nonconsuming fallback
paths using real provider source. R02 A's source dependency gate passes. R02 B's
complete VM is next, and supplies the actual context to revisit the float reader
alongside retained R01 helper frontiers.

## R02 B instruction references include the high byte

[The execution checkpoint](ANIMATION_VM_EXECUTION.md) adds the VC9-checked
instruction/operand layout without a stub interpreter or acceptance changes.
Opcode 100 tests word masks 100h/200h at `004567B0`/`004567CD` for operands 8/9.
The +6 reference field is therefore a 16-bit word, correcting R00's low-byte
projection. Reference resolution remains specific to each opcode and operand.
The complete VM body, full comparison and actual caller-context replays remain
pending in R02 B; its source dependency gate is not yet passed.

## R02 B complete execution source and first native frontier

[Animation VM execution](ANIMATION_VM_EXECUTION.md) now supplies all 110 explicit
arms and the complete event/frame/exit paths. The cold recipe uses real lower
services and factory/pool/publication/script-binding recursion. Its complete
primary PDB contribution is 13,744 bytes versus the 12,992-byte native owner;
all 421 candidate fields decode, with 435 native manifest fields including the
112-entry private table. The strict complete comparison rejects the size
mismatch; source examples and helper caller-context replays remain pending.
No exact ledger changes follow from opcode coverage.

Opcode 65 uses packed halfwords at instruction +8/+A. Opcode 37's native FCOM
and parity branch implement ordered greater-than, including NaN rejection;
negating the decompiler's apparent <= predicate would lose that behavior.
Wait preserves frame work while freezing the script clock, and the +4A8 hook's
terminal path deliberately leaves the forced global scale in place. Candidate
suffix merging, duplicated acos/atan sites and an unpublic pooled constant are
retained as concrete codegen questions for actual TU convergence.

R02 B's real-CRT source driver now passes entry/clock/hook, arithmetic/reference,
NaN comparison, event/wait, sprite mutation/fallback/RNG, actual child
factory/binding/publication, ribbon/arc and tween-phase examples. No owned
provider is a function fixture; six unexercised SDK math boundaries fail if
called. The child test also confirms a native ordering consequence: flags2 bit
0 is written at `0046176F`, then cleared by the reset reached through
`00461797 -> 00454D3F -> 00402520`. Its original survival expectation was wrong;
production source ordering is preserved. Helper caller-context replays remain
open before the R02 B source gate passes.

## R02 B actual caller contexts close its source gate

Seven selected frontiers were cold-built in three real VM/factory/binding
contexts, preserving independent exact producers. Both colors are 220/216;
primary alpha is 132/132 with the native three stack bytes and RET12. The strict
full alpha replay still finds 35 differing bytes in capture/store ordering.
Generated creation/update/draw are 803/805, 604/598, 29/26 with all 46/3/2
candidate fields decoded. The creator still has EDI VM/38h frame versus native
EBX/28h and different center-vector copy lowering. Float read remains 544/568
with 48 fields. All seven fail exact acceptance; no matches are added.

The complete interpreter, owned provider graph, real-CRT protocols and actual
caller replays pass R02 B's source dependency gate. R02 C is the next package:
replace or supplement relevant consumer interpreter fixtures with real execution,
including update/removal and event propagation. Preserve remaining exact
frontiers for production TU/type evidence in R09, with R03 rendering callers
also informing generated-animation helpers. ST0 observations constrain returned
hardware precision, not the original nominal float/double declaration.


## R02 C event propagation now executes the owned interpreter

[Consumer integration](ANIMATION_CONSUMERS.md) removes the event driver's
`ExecuteAnimationVm` fixture. Complete VM storage, real fallback-marker lookup,
reference assignment and wait/frame processing now drive the existing signed
notification, suppression and live-node mutation examples. The captured child
is notified, but a changed payload is executed and consumes its old event; the
unexecuted child's new event remains pending. Real member observer inputs
preserve the existing trace checks without replacing owned providers.

The cold actual-execution event contexts are 106/102 and 130/129 with all 2/4
candidate fields decoded. The execution variant regains its native EBP/aligned
frame and unconditional EDI save. Stack event/RET8 still differs from native
BX event/RET4, so complete strict acceptance fails. The independent 102-byte
exact notification context is preserved. No exact rows are added. Update/removal
and outer factory/host integration remain open in R02 C.


R02 C's actual update/removal/factory source examples now pass. Primary update
honors its callback result before execution, while secondary update ignores it
and still runs the VM. Both remove actual opcode-2 terminations before the
execution observer. Real pool/heap cleanup, saved cursors, layer ordering,
critical-section conditions and related/inherited/outer binding paths are
exercised without owned-provider substitutes. Script-set rotation is overwritten
by inherited source rotation after binding, while its position write survives.
Complete actual-context primary/secondary update owners are 241/227 and 243/243,
with all 12/11 fields decoded. Secondary strict replay binds all 11 fields but
finds 46 differing bytes; primary still lacks the native EBP/aligned frame and
has different tail-loop lowering. No exact rows change. Outer host coverage is
still pending before R02 C's source gate passes.


## R02 C host integration closes the scoped source gate

All seven host events, five digit/threshold inputs, transition replacement and
settings equality/overflow/already-at-limit paths now pass through actual VM
execution. Distinct attached/ASCII file inputs and script-written marker cells
prove that real binding/interpretation/publication took place. Existing narrow
reentrant boundary examples remain separate from the new integration driver.

The cold actual-execution dispatcher is 884/960 with all 42 candidate fields
and 11 factory sites, versus the independent 828-byte/nine-site context. Native
also has 42 fields and 11 sites; ESI host/EAX code/stack value/RET4 is retained.
Full-size acceptance still fails, so no exact rows are added. R02 C's source
gate passes for the scoped event/update/removal/factory/binding/host graph.
R03 A renderer state and buffer submission is next; original hook installation,
whole-product convergence and original/reconstructed runtime remain R05/R06,
R09 and R10 obligations respectively.


## R03 entry register identifies the actual missing foundation

[Rendering dependencies](RENDERER_DEPENDENCIES.md) now distinguish existing exact
state/submission/lifecycle owners from unmapped frame/presentation/recovery
paths. A complete cold reset replay remains 56/56 with 23 differing bytes. One
natural grouped-assignment experiment generated identical complete code and was
reverted; no maintained source/profile or exact status changes.

The three actual reset callers at 450080/337, 4503F0/397 and 450600/286 lack
maintained source and require three post-frame helpers plus shared services.
Crucially, chain executors 4624C0/352 and 462620/284 have only borrowed probe
implementations. Their target-reviewed maintained owners, actual remover and
shared lock fields are R03 A1, ahead of renderer integration. Presentation helpers
also reach unmapped device/conditional scene recovery leads, so full presentation
moves after the relevant drawing/Stage/recovery providers instead of gaining
new service stubs. Existing exact producer inputs remain independent.


## R03 A1 promotes actual chain execution and closes draw codegen

[Chain execution](CHAIN_EXECUTION.md) now has maintained owners using the real
remover and shared MainRuntime flag/critical-section/depth fields. The independent
borrowed probe is unchanged. Complete draw dispatch is cold exact at 284 bytes,
with all 24 fields, six switch cells and fixed local targets. Update remains a
complete 312/352 frontier with 27 fields; its current stack manager/RET4 differs
from native EBX/RET. Actual later frame callers provide the relevant ABI context.

Real-CRT/Win32 examples pass all callback outcomes, negative/default codes,
retry after flag changes, restart, paused/auxiliary paths, captured traversal and
manager identities, and live locking flags. Main callbacks run outside the lock;
auxiliary callbacks can clear the live flag while depth remains one, preserving
the native missing exit release. R03 A1's source gate passes. Renderer state/
buffer/lifecycle integration with these chains and R02 VM owners is next.


## R03 A2 integrates renderer execution without owned-provider fixtures

[Renderer execution](RENDERER_EXECUTION.md) now connects 56 actual providers,
including constructor/destructor, reset/state/submission, both chain executors,
two update/28 draw callbacks and the complete VM graph. Both locking modes pass
real-CRT examples. Actual script termination reclaims a pool slot; surviving VMs
publish in layers 0/31 and submit two quad batches through real cameras, layer
walking and drawing. Destruction releases actual generated storage and invokes
input observers before the test caller separately unregisters all chains.
Device/SDK numerics are explicit input boundaries; no owned provider is replaced.

Complete cold alternate constructor/destructor contributions are 2530/2676 and
227/229, with all 126/9 candidate fields decoded. Strict full-size acceptance
fails. Native registration passes ESI element/EBX priority with RET; the combined
candidate uses ESI element/stack priority with RET4. Constructor itself retains
its stack receiver/EAX result/RET4. This is concrete TU/private-ABI evidence;
the independent exact constructor remains unchanged. Reset's declaration-only
include is cold-replayed at 56/56, still 23 differing bytes after its one field
is bound. No exact rows change. The scoped A2 source gate passes; R03 B drawing
families and actual consumers now precede Stage/resource recovery and full
presentation. Whole-product and original/reconstructed runtime remain open.


## R03 B1 closes the strip through its existing packed alpha type

The native strip's third gate reads byte VM+3BF. Using the existing
AnimationDrawVmView color union's alpha byte and separate active/visible gates
replaces the former full-word shift test. Ordinary VC9 now yields the complete
native 294-byte owner, all 11 linked fields, fixed locals and zero differences.
The selected cold family also retains fan exact at 246 bytes, while dispatcher
and position remain complete 1396/1264 and 91/115 frontiers. Boundary/origin
review is unchanged; indeterminate authorship remains separate from exact codegen.

[Actual drawing integration](DRAWING_EXECUTION.md) now runs modes 9/12/13/11
and 14/18/19/20/15/16 through real state, geometry, parent position/scale,
primitive/polar, flush and SDK submission. Checks retain the fan/strip alpha
distinction, transparent primitives, two-pass half-alpha expansion, inherited
coordinates, counts, strides, bytes and buffer consumption in both locking
modes. No owned provider is replaced. B2 quad/projected/fogged/world execution,
direct polyline consumers and rendering resources/recovery remain ahead of full
presentation and the native-product/runtime gates.


## R03 B2 closes scoped drawing integration and the billboard wrapper

[Drawing execution](DRAWING_EXECUTION.md) now cold-runs 58 actual providers with
all twenty explicit dispatcher modes, direct polyline and world-buffer lifetime.
Dirty matrix calls, stale scratch-corner submission, enqueued versus restored
RHW, partial/full fog color conversion, depth/fog rejection and actual world
buffer upload/binding/release pass in both locking modes. Controlled SDK vectors/
matrices verify owned dataflow, not D3DX numerical or original-game equivalence.

The complete actual renderer/VM wrapper contexts are 47/45, 47/45, 33/33 and
47/48, with all 6/6/2/6 candidate fields decoded. Billboard alone is cold exact,
including both real callee bindings and native ESI VM/stack renderer/RET4.
Original independent producers are preserved. The scoped dispatcher-family
source gate passes; render-target release/recreation, surface capture and device
pipeline state now precede Stage integration.

Full native inspection also corrects two previous recovery-role hypotheses.
40DD50/381 handles elapsed time and conditional records, with additional missing
40D710/82 and 40D770/56 services. 41CB70/257 handles clock/frame averaging and
shared host flags. Neither calls a device. Partial storage aliases do not prove
their original owner identity. These timing/record contracts belong in R05/R07;
R08's full frame/presentation pass must retain their conditional paths. R03 can
advance its resource/Stage graph without introducing owned-service fixtures.


## R03 C1 render-target lifetime is exact with distinct post-COM reloads

[Render-target lifetime](ANIMATION_RENDER_TARGETS.md) supplies complete 44F370/135
and 44F400/162 owners, both cold exact with all 1/6 fields. Existing document,
texture, slot and runtime views suffice. Natural indexed predicates, post-gate
row capture and pointer-before-counter loop order recover the native code from
initial complete 130/135 and 176/162 candidates. No forced ABI or comparator
change is used. Boundary review is preserved and origin remains indeterminate.

Release captures the 32-slot table but reloads its current file/texture table
after Release before clearing. Recreation retains the selected row across
CreateTexture and uses the post-call presentation format for bytes-per-pixel.
Both reread live counts/tables for later iterations and ignore SDK results.
Real-CRT examples verify file/table/global/count mutations, null/unmarked rows,
signed counts, first/last slots, old-texture overwrite and both pixel sizes.
Surface capture 431630/194 and baseline pipeline 451200/801 remain next; the
scoped C1, native-product and runtime gates are still open.


## R03 C1 baseline pipeline is exact with live device and late renderer reads

[Device state](RUNTIME_DEVICE_STATE.md) supplies the complete 451200/801 owner.
The first cold candidate is exact with all 37 fields, including the two scalar
fog constants. Natural float-word access retains the native x87 local sequence.
All 34 ordered SDK calls reload the live device and ignore HRESULTs; only after
them does the owner select the current renderer and invalidate five cache cells.
No new status return, fog-cache write or prior-state restoration is introduced.

Real-CRT examples validate every SDK input, device replacement after the first
call and renderer replacement/introduction/clearing during the last call. Only
the final renderer is changed and adjacent cache bytes remain intact. Boundary
review is target-attested; origin remains indeterminate. Surface capture and
its actual script-binding graph remain the next C1 obligation before Stage.


## R03 C1 surface capture integrates actual scripts and preserves its ABI frontier

[Surface capture](RUNTIME_SURFACE_CAPTURE.md) now uses actual file binding and
the complete R02 VM graph. The full cold owner is 198/194 with all three fields
decoded; stack receiver/RET4 and local EDI save differ from native EAX/RET and
whole-owner save. Five actual callers remain future context, without forced ABI
declarations. A nonnull primary surface skips everything; otherwise scripts
81/82/81 interleave surface capture, conditional camera-zero-to-two copy and
fresh file/VM/device reads. Real script assignments prove actual execution.

The 48-provider driver passes separate-receiver and reentrant cases plus actual
render-target release/recreation, baseline state, capture and surface release.
SDK outputs remain controlled inputs; no owned provider is replaced. C1's scoped
source gate passes while combined exact/reset/product/runtime gates stay open.

## R03 C2 reveals the missing sixth transition argument

[Stage execution's entry register](STAGE_EXECUTION.md) records native Stage call
40391D pushing (3,30,0,0,0,11), factory 4529A0/85 returning RET18h and forwarding
six words plus its allocated receiver. The existing five-word maintained
header/caller/fixture is incomplete. Initializer 452A60/1172 uses the sixth word
as actual AddToDrawChain priority; eleven is a real logical input. Correct the
consumer coherently and reconstruct the full initializer/callback dependencies
before Stage integration. Do not let a fixture matching the current declaration
stand in for native ABI evidence or silently skip the transition branch.


C2 now corrects that consumer coherently to six words, including real draw
priority eleven. Both focused Stage source drivers pass, and cold selected
comparisons retain overlay exact at 854 bytes/all 69 fields plus both seven-byte
normal-COFF callback exacts. Main draw is a complete 1134/1133 frontier with all
80 candidate fields decoded, replacing the old incomplete-call 1132-byte result.
No exact credit changes or comparator exceptions are introduced.

The initializer's actual callback-address stores expose twelve callback entries;
five lack ledger rows (451ED0,4523E0,4524C0,452580,4527F0). Reviewed draw callbacks
also call the reviewed 451F30/499 helper; cleanup 452F00/166 reaches actual chain removal.
The shared 451F30 helper was incorrectly described as untracked: its reviewed
499-byte row already exists. [Bounded transition review](SCENE_TRANSITIONS.md)
now adds the five missing callbacks with complete 93/130/123/74/361-byte extents,
target-attested read-only spans, recursive CFGs and all incoming references.
Two raw E9 candidates into 451ED0 are address-operand bytes in the preceding
viewport owner, not instruction starts. Origin remains indeterminate and no
source/exact credit changes. Reconstruct actual lower drawing/timer/cleanup
services before the callbacks, initializer, factory and Stage integration.


## R03 C2 transition cleanup and auxiliary release are exact

[Transition lifetime](SCENE_TRANSITIONS.md) now supplies destructor 452F00/166
and release callback 452960/27. Both complete cold primary PE/MAP/PDB owners
replay exactly with all 19/2 linked fields, actual chain providers and native
EAX/ECX receivers. No forced ABI or artificial returns are introduced. Cleanup
reloads manager independently for each chain, preserves live lock-flag checks
and leaves the dying object's pointer cells unchanged. Release uses real CRT
delete and returns its observed zero, including for null context.

Real-CRT examples pass partial/complete chain removal and actual auxiliary
self-deletion in both locking modes. Main callback returns seven outside the
lock; actual dispatcher invokes release while locked, cleanup recursively
removes both owned elements, and depth/list/count checks pass. No owned provider
is replaced. Rectangle submission and callbacks remain next before complete
transition/Stage integration; product/runtime gates remain open.


## R03 C2 transition drawing is exact through actual callback address use

[Transition drawing](SCENE_TRANSITIONS.md) now supplies the complete rectangle
helper and five drawing callbacks. Cold primary PE/MAP/PDB owners are exact at
499/132/74/64/74/81 bytes with all 14/11/5/3/5/5 fields. Ordinary point temporaries
and vector copies retain the stack-vertex sequence without a shared type change.
Two initial helper-byte differences identified SELECTARG1 rather than SELECTARG2.
Actual callback installation/dispatch restores native ECX entry use after the
direct-call-only producer had selected EAX; no owner ABI declaration changes.

Real-CRT examples run actual flush, lifecycle and chain providers with SDK inputs.
They check all vertices/state words, viewport preservation and late color read,
color captured before a queued flush, post-draw cache selection, live device/
global replacement and restoration. Real registered draw chains pass with both
locking modes and SDK calls outside the lock. Six update callbacks, initializer
and factory remain before complete transition/Stage closure. Product/runtime
equivalence is still open.


## R03 C2 update callbacks retain their distinct timer and lifetime contracts

[Six transition update owners](SCENE_TRANSITIONS.md#actual-update-callbacks) now
use actual timer, RNG, shared session/runtime state and chain/lifetime providers.
Decreasing alpha, pulse and linear shake are complete cold exact; the other
three retain full contribution/field diagnostics without exact credit. Unsigned
float conversion, explicit float rounds and callback address use are observable
codegen requirements; no artificial ABI/register declarations are introduced.

Repeating alpha returns zero on ending/cycle finish, so actual dispatch removes
only update and preserves draw/owner. Other finish paths return seven and invoke
actual auxiliary deletion. Real-CRT examples verify both protocols with actual
Win32 locks, fixed RNG seeds/offsets, phase/pause behavior and x87 control-word
restoration. Initializer/factory and actual Stage integration remain next;
whole-game exact and original/reconstructed runtime closure remain open.


## R03 C2 transition creation uses all six words and nine native modes

[Actual transition creation](SCENE_TRANSITIONS.md#actual-nine-mode-creation-graph)
closes the scoped sixteen-owner source graph with actual chain, timer, RNG,
drawing and lifetime providers. Factory is complete cold exact at 85 bytes and
three fields. Initializer remains a complete 1216/1172 frontier with all 54 fields,
including its nine-entry owned table; no prefix or masked credit is accepted.

All nine factory modes execute through real registered update/draw and cleanup
in both locking modes. Two shake modes create no draw chain; other modes retain
their native viewport/inset/fullscreen callback identities. Update priority is
fourteen and draw priority comes from word six. Direct initialization preserves
existing initialized timer scale/flags and opaque owner storage. Zero/seven
finish protocols remain distinct. Actual Stage integration and native-product/
original-reconstructed runtime closure remain open.


## Callback expression width and genuine priority inputs constrain LTCG

[Transition refinement](SCENE_TRANSITIONS.md#follow-up-cold-replay) closes the
complete 130-byte increasing-alpha owner exact. Its inline bool pause helper
narrowed the OR to a byte; keeping the full session expression at the callback
restores native OR ECX,EAX. A signed cycle view removes repeating alpha's extra
load, but four comparison/store-order bytes still differ in the full 172-byte
owner. Envelope shake remains 354/361; no matching-prefix credit is assigned.

Creation's first graph used only update priority fourteen. LTCG specialized
AddToUpdateChain, removing its native EBX argument and changing the initializer.
A genuine independent chain/priority input prevents that specialization without
any ABI declaration change. Initializer returns from 1216 to 1172 bytes with
all 54 fields decoded, while case/field layout still fails exhaustive replay.
Factory remains complete cold exact. Actual update examples still pass; three
transition codegen frontiers remain before later whole-product exact closure.


## Actual Stage update depends on ANM execution and two-stage strip publication

[Stage update integration](STAGE_EXECUTION.md#actual-scriptobjectmesh-update-integration)
passes actual Stage/script/object, ANM binding/execution, pool/factory/lookup and
mesh construction/publication in both lock modes. Command seventeen rebuilds
17-by-7/17-by-17 meshes, and actual cleanup marks old row VMs. Reset publishes a
baseline before distortion changes interior vertices; the installed row callback
republishes the complete deformed mesh. No owned publication/execution fixture
supplies these effects. Markers, clocks, IDs/layers, camera copy, RNG and gate
examples pass using actual maintained providers.

Command thirteen's canonical store is 4CF2A8, shared runtime +9C0h. The test root
extends its single runtime allocation past both existing partial projections;
it does not create a second global or declare a complete original class extent.
SDK math forwards to the target-imported d3dx9_40 DLL name under Wine. This is
source integration evidence, not original-game/native-SDK runtime parity.
Drawing/transition and acquisition/lifetime integration remain open.


## Actual Stage caller contexts keep complete update/script frontiers

[Cold Stage contexts](STAGE_EXECUTION.md#cold-actual-provider-update-contexts)
now include actual ANM execution, pool allocation, mesh/row creation and lookup.
Complete primary PE/MAP/PDB owners are 1789/1742, 151/153 and 3100/3120 for update,
objects and script, with all 54/1/92 candidate fields decoded. No source example,
matching field count or prefix grants exact credit. The objects candidate reuses
the dead incoming parameter slot for its live count where native reserves another
local word. Main update keeps two final phase-Y normalization call sites where
native merges their tail. Type/TU/profile/float convergence remains open; no dummy
stack storage, padding or fake calling convention is introduced.


## Stage drawing requires renderer initialization and distinct flush protocols

[Actual Stage drawing/transition integration](STAGE_EXECUTION.md#actual-drawing-and-transition-integration)
passes 72 actual owned translation units in both lock modes. The initial drawing
attempt exposed a missing renderer-construction prerequisite: ordinary quad RHW
comes from the actual constructor. The driver now uses actual construction,
buffer reset and destruction, rather than filling that state independently.

Actual culling and Stage traversal submit ordinary quads, while actual primary
update builds overlay/mesh draw lists. Buffered overlay quads flush after the
layer lock is released; generated strips submit directly while locked. Real row
callbacks publish all sixteen strips; actual mesh cleanup/update removes marked
rows and frees their buffers. Stage's six-word transition branch creates a real
fade, and actual draw/update dispatch exercises inset submission and auxiliary
self-deletion. Actual Stage acquisition/init/teardown remains next; native exact,
whole-product and original/reconstructed runtime closure remain open.


## Actual Stage drawing context keeps full frame/save differences separate

[Integrated drawing comparisons](STAGE_EXECUTION.md#cold-actual-provider-drawing-contexts)
retain complete primary PE/MAP/PDB owners: main 1105/1133 with eighty fields,
overlay 854/854 with all 69 fields replayed and 25 gate/register-save/restore byte
differences. Canonical overlay exact remains under its existing accepted recipe.
The additional context is nonexact; equal size or core-body agreement adds no
exact credit. Native main establishes an eight-byte-aligned frame while the
candidate uses a different frame/register arrangement.

Independent camera/runtime/timer calls produce the same cold results, so that
input-only refinement is not a fix for the remaining context/TU differences.
Actual loading/init/teardown is next. Preserve raw object-VM allocation, source
cache/relative fixups and initially disabled chains; later binding/enabling
callers are required before runnable-startup claims.


## Stage initialization is followed by a separate actual activation owner

[Stage controls](STAGE_CONTROL.md) close a concrete missing dependency: 4056E0
enables update/draw/overlay chains, binds primitive scripts into a flat raw-VM
sequence, writes back indices after binding and sets the script cursor without
resetting its clock. Native 4227C0 calls activation before retained/primary
countdowns. The parent session/gameplay orchestration remains an R08 owner.

Primary countdown is complete cold exact at 103 bytes and three fields. The
activation 251/254 and retained countdown 122/161 remain full contribution/field
frontiers; retained currently calls the actual factory where native inlines it.
Real-CRT examples through 74 actual providers pass callback activation, ANM
markers/indexing and retained/primary fade/timer cleanup in both lock modes.
Actual resource/ANM acquisition and Stage init/teardown remain next.


## Stage acquisition still needed shared unlock and actual trace bodies

[Shared resource prerequisites](STAGE_RESOURCE_SUPPORT.md) now include the actual
37-byte runtime unlock and two full one-byte trace entries. Both trace owners
are cold exact; their empty bodies are attested native RET behavior, not resource
or decoder replacements. Runtime unlock has one remaining commuted SIB byte in
its complete owner; its Win32 IAT field replays and nested actual lock/depth/
recursion examples pass. A pointer-order rewrite emitted identical code and was
reverted to the direct array expression. Resource/ANM acquisition and Stage
init/activation/teardown remain the next source integration gate.


## Native retained transition recovers exact through genuine inlining

[Retained control](STAGE_CONTROL.md#bounded-inlining-comparison) is now complete
cold exact at 161 bytes/all six fields. The /Ob1 context kept the natural factory
call and produced 122 bytes; a bounded /Ob2 context over actual direct providers
recovers the native allocation/construction/clear/initializer sequence. Independent
factory/timer inputs and an escaping owner address preserve the real interfaces.
No source-body, ABI or padding change was needed. This is an accepted per-unit
context, not proof of original production TU/profile or whole-product closure.

## Stage source execution now includes actual resource acquisition and teardown

[Stage resources](STAGE_RESOURCES.md) passes a 96-provider real-CRT graph in both
lock modes. Generated compressed STD and ANM archive inputs traverse actual Pbg
I/O, cipher/decompression, resource lookup, ANM acquisition/decode/slots and Stage
copy/cache/fixups/init/activation/update/billboard draw/deletion. Retention and
missing/invalid acquisition cleanup use actual lifetime and log owners.
The initial camera and runtime camera-two publication are the same cell; compare
later loads against their live full snapshot, not stale pre-draw matrix bytes.
Raw VM allocation/reset and disabled-to-enabled node ownership are retained.
No owned provider fixture or new exact credit is introduced. Complete selected
actual-provider native comparisons remain before C2's scoped dependency gate;
R04's program/reference/stack graph follows, with full frame/product/runtime
closure still assigned to later packages.

## Actual Stage resource contexts retain concrete private-ABI frontiers

[Complete resource comparisons](STAGE_RESOURCES.md#complete-native-comparison-contexts)
give initializer 619/630 (all 21 candidate fields) and destructor 603/603 (all
47 native fields replay, four register bytes differ). The initializer's eleven
missing bytes are three stack-priority pushes versus native EBX moves plus the
missing conditional EBX save/restore. Independent actual registration input
cold-rebuilds to the same result. A return-consuming warm diagnostic also stays
unchanged and receives no cold/exact credit. Further input-only variants are not
the next evidence to collect.

Loader is complete 297/297, with eleven candidate fields, but shifted field
positions fail the strict manifest before byte replay. Its actual acquisition
uses EAX index/stack filename versus native ECX/EBX and changes Stage's saved
receiver/scan/alignment arrangement. R04's actual ECL extension is a genuine
next consumer: its previous one-byte frontier records the same acquisition slot
register difference. Preserve historical exact recipes; equal size and supported
source behavior do not close these native owner frontiers.

## C2 dependency gate passes with an actual-provider exact creator

Creator's selected actual-resource context cold-replays all 159 bytes and seven
fields with zero differences. Its existing canonical exact recipe is preserved;
the exact-owner count does not increase. Complete selected resource/lifetime
comparisons and the passing 96-provider execution graph now close C2's bounded
dependency gate, alongside the earlier actual update/mesh/draw/transition graph.
R04's actual SCPT installation/ANIM/ECLI extension, reference/stack and call-frame
integration follows in dependency order. Native private-ABI/TU frontiers and
full frame/product/original-runtime closure remain open. Rebuild explicit units
after removing this batch's complete generated families; retain findings here.

## R04 actual SCPT resources feed installed-data reference and stack contracts

[SCPT resources](SCRIPT_RESOURCES.md) passes a 27-provider real-CRT graph in both
lock modes. Actual parent/child SCPT archive loading, ANIM acquisition/cache,
ECLI recursion, base installation and derived dispatch preserve shared filename
and input-blob lifetime. Publication reloads the master after the actual ANM I/O
input changes it. Missing ANM logs nonfatally and returns -1 from extension, but
Install ignores that result and LoadFile still succeeds with its installed file.

Child Alpha inserts before parent Alpha, but binary lookup in the four-entry
table selects the parent at its middle index. Duplicate insertion order is not
a newest-wins lookup policy. Actual lookup/context/reference/destination/typed
stack/frame owners consume pointers into installed blobs without substituting
program tables or acquisition providers. Five selected complete native contexts
remain before R04 A's gate. R04 B adds actual interpreter/call-frame/thread/
scheduler execution; concrete actor virtual/global services remain R04/R06.

## R04 resource context preserves three exact consumers and two frontiers

[Selected SCPT comparisons](SCRIPT_RESOURCES.md#selected-native-contexts) retain
full context initialization 28/28, selection 36/36 and file loading 95/95 exact
through actual providers; their historical canonical recipes stay unchanged.
Install remains 513/513 with fields 103/222/228 versus native 104/223/236, and
extension remains 238/238 with all five fields replayed and its +49 slot-register
difference. This is no new exact credit.

An independent real BeginLoad renderer input is required before its generic
receiver can be retained in the diagnostic graph. Actual source examples verify
publication into a second renderer without replacing the global table. This
input alone still leaves extension's one-byte frontier. The original acquisition
passes renderer/index to BeginLoad and reuses EAX/ECX across its RET-only trace;
both candidate/original still contain those trace calls. Primary BeginLoad/
Acquire comparisons now give complete 450/454 and 129/124 with twenty/nine
candidate fields. BeginLoad has its real stack receiver/index and RET8; its null
allocation branch, chunk-loop gate/alignment and returns still differ. Acquire
restores both pushes but retains its index/global-renderer register swap,
conditional Sleep save/load and duplicate flags field versus native eight.
The new context keeps the same fixed native resource-loader address with its
maintained source symbol, while the old cdecl-spelling frontier stays separate.

## R04 A lower dependency gate passes; syntax-only diagnostics stay negative

All eight selected cold program/acquisition contexts are classified. The actual
27-provider resource/recursive installation and installed-data reference/stack
examples pass in both lock modes, including independent renderer publication.
R04 A's bounded dependency gate passes; actual interpreter/call-frame/thread/
scheduler integration is next in R04 B. Actor-specific virtual/global services,
native exact/product/original-runtime closure remain separate.

Warm normal-clearing-constructor and POD value-initialization diagnostics retain
450/129. An equivalent explicit flags/busy-gated infinite loop retains the same
450/129 and twenty/nine fields. Signed installer allocation sizing retains 513
with the same three field offsets. These are negative diagnostics with no cold
credit; maintained production owners stay unchanged. Collect genuine consumer/
construction/TU evidence instead of repeating syntax or extra-input variants.

## Installed SCPT now reaches actual interpreter, frames and scheduling

[R04 B execution](SCRIPT_EXECUTION.md) passes 35 actual owned providers and real
CRT in both lock modes. A nine-entry sorted synthetic program is acquired and
installed through the actual archive/resource/program graph. All executed names,
instructions and call lookups stay in the retained installed blob. Parent/child
execution verifies saved top 44 versus post-reference snapshot 36, parameter
conversion, local arithmetic/math and three-word return restoration. Actual
trace formatting retains its real RET-only provider.

Actual thread instructions and scheduling defer newly published workers, inherit
owner/difficulty, maintain links, control IDs and reclaim termination/return.
FindSecondaryThread checks root/main before auxiliaries: reset main and an
anonymous worker both have ID -1, so lookup selects main in that setup. Targeted
termination uses distinct positive IDs; no unique-ID policy is invented.
Main failure preserves its published unexecuted worker, requiring release then
reset. Missing frame lookup retains written metadata and nulls caller instruction;
a distinct destination exposes manager.current remaining there on failure.

Four actual resource-to-scheduler native recipes preserve the original complete
owners, including interpreter table/map and all 198 native fields. The first
cold interpreter result remains 7202/7194 and decodes all 195 candidate fields;
strict complete-size rejection grants no credit. Remaining frame/thread/scheduler
contexts and R04 B's dependency gate are pending at this execution checkpoint.
Concrete actor overrides and product/original-runtime closure remain separate.

## Interpreter selector-map field audit corrects the native manifest

The full native operand audit identifies 198 fields, correcting the earlier
197-field claim. The omitted absolute memory displacement is native +82,
pointing at the 90-byte selector map at 00468D30. Both interpreter frontier
manifests now require that fixed local destination, in addition to +89 and the
62 table cells. All other existing fields agree with the independent decoded
code/table audit. No source, producer or exact acceptance changes; the current
complete 7202-byte candidate remains size-rejected. The stripped original has
no base-relocation directory, so its field audit cannot use candidate-PE
relocations as a substitute for actual decoded native operands.

## R04 B dependency gate passes with four classified complete frontiers

All four selected actual-resource contexts are cold-built, receipt-verified and
decoded over their complete primary PE/MAP/PDB contributions. Interpreter
7202/7194, frame 588/614, thread start 144/147 and scheduler 158/142 remain strict
size rejections with 195/5/3/3 candidate fields against 198/5/3/3 native fields.
Interpreter's full selector map agrees; shared store tails remove two destination
calls, while one typed-push call also disappears. Fixed native table/field
locations and callee bindings are still required. Frame receiver/skip and its
rotating mask differ; thread start follows that altered call boundary. Scheduler
has an aligned EBP frame/stack first-node flag rather than native register flag.
No extra helper entry paths or fake ABI declarations obtain exact credit.

The passing 35-provider installed-program examples and classified complete
comparisons close R04 B's bounded dependency gate. R04 C follows with actual
actor state/motion/position, construction/lifetime and incoming creator context.
Native 00412990 calls unsourced state update 00413840 before node publication;
that state dependency must precede production creation. Reuse existing owners
instead of rebuilding generic interpreter or using manual registration as an
actual factory. Concrete actor overrides, R09 native/TU convergence, whole-product
and original/reconstructed runtime closure remain open. Exact acceptance is
unchanged, and this batch's complete generated families are disposable after
retaining these findings.

## R04 C lower services preserve the existing VM during rebind

[Actor services](ACTOR_SERVICES.md) supplies complete source for 412780/25,
461E30/63, 461F40/36 and 454FA0/285. Independent raw CFG reaches all 10/16/10/65
instructions, with no external interior reference and unchanged native extents.
Status reads a full word at the existing distortion owner's +7C and tests bits
zero/five together. ID-pointer position/rebind wrappers preserve lookup misses
without clearing the caller's ID. Their first-list/second-list lookup is actual.

The lower rebind owner preserves the VM on a busy/missing script. Success undoes
X mirroring, resets the low flag word/color/main timer and only eight tween
durations, captures the selected body and executes the actual interpreter.
Positions, callbacks, IDs and tween8/9 survive; initialized timer scale survives.
The renderer is reloaded after execution before incrementing +A0. A passing
48-provider real-CRT graph verifies these protocols, including a real member
execution hook that changes the renderer input. No owned provider is replaced.

Initial cold status is complete exact25; position/rebind wrapper57/63 and30/36
lose their renderer fields through lookup specialization. Lower285/285 has four
fields but shifted positions/register saves. The retained follow-up supplies
actual lookup's independent renderer input without changing production bodies.
The cold follow-up accepts complete status25/all one field and position63/all
five fields with zero differences. Both enter the canonical exact ledger after
full boundary/origin review. Wrapper36/36 replays all three fields but retains
two ID register bytes at +1/+8; lower285/285 has fields70/238/267/272 versus
native71/237/266/271 and different script/body cache/EBP save scheduling. Both
remain complete frontiers. This lower dependency gate passes; the remaining six
unmapped state-update services follow in coherent packages. Complete actor,
production TU, product and original/reconstructed runtime remain open.

## Actor thresholds expose life/time priority and the caller's real script switch

[Threshold selection](ACTOR_THRESHOLDS.md) adds complete 0041A6F0 source. All
140 native instructions are reachable, complete returns/neighbors are reviewed
and no external interior entry exists. Only the first active life threshold is
examined; a separate first eligible timed slot publishes signed countdown cells
at host +6D38/+6D3C. Life and time triggers reset the actual frame timer and
respectively clear/set flag 800000h. Consumed null scripts do not roll back their
threshold mutation. Time expiry retains distortion bits/clock/selection and
master +18 update ordering, including bit 3's bypass of master clearing.

Real-CRT prepared-input examples pass priority, wrapping counter difference,
countdown clamp/negative remainder, unchanged +6D40, timer scale retention and
gate/master alternatives. Cold full primary ownership is 506 versus native 525,
with seven versus six fields. Candidate's cursor/index/division/branch scheduling
differs and duplicates the master load. Strict size rejection grants no exact
credit. The leaf dependency gate passes; complete actor execution remains open.
Actual state calls consume the returned name through auxiliary release/main
reset, actual lookup and scheduling, independently supporting the pointer type.

In the [actor state update's damage window](ACTOR_STATE_UPDATE.md#preserve-the-normal-coff-reference-accessor-call-boundary),
the earlier distortion-active bit is retained across the reference-status
call, but contact, selection and the later distortion frame are reread.
The actual normal-COFF accessors retain their two exact bodies while making
those live reads visible in the caller. The different late distortion-load
layout and the unaligned caller frame still prevent exact closure.

## Actor pair tween is a distinct physical copy of the existing ANM pair owner

Full target-to-target comparison of actor 0041C020/673 and animation 00458E40/673
finds no nonfield byte differences after accounting for the four decoded address
operands. Layout and operations can reuse the maintained natural pair source;
do not reverse engineer another tween algorithm or assume actor-only semantics.
The actor factor is 0041C3B0/39 instead of animation 00459360/39, and reaches the
same actual easing owner 00464F80. Keep those physical identities and fixed callee
bindings separate. This reuse finding confers no source mapping or exact credit
on either still-unmapped actor owner. Next review the 39-byte actor factor's
complete incoming/neighbor contract and supply both physical owners with the
existing pair/timer/easing implementation. Preserve historical ANM producers.

## Actor pair source preserves physical bindings and closes its factor exact

[Actor pair tween](ACTOR_PAIR_TWEEN.md) now has source under distinct actor step/
factor symbols, reusing the existing pair 3Ch projection and natural algorithm.
Complete independent CFG reaches all 221/16 instructions with six/one returns
and no external interior references. State update's four actual calls pass
records at state +324/+39C/+360/+3D8 and an eight-byte result area. No fake ABI
argument or copied native bytes supplies that aggregate return contract.

The real-CRT four-provider driver passes timer/easing, completion, accumulation,
accelerated accumulation, Hermite, factor-range and actual state pair-storage
examples. Cold factor 39/all one field replays exactly and enters the canonical
ledger after boundary/origin review. Full step 673/673 replays all four fields
but retains52 differing mode17/Hermite operand/store bytes. Natural-vector and
narrower native-order expression diagnostics both have complete 677-byte primary
owners/four fields and fail the full-size guard. Neither is adopted or credited;
recover genuine caller/TU evidence rather than repeating syntax variants.

This pair package's bounded dependency gate passes. Four direct state services
remain unmapped; inspect the ending service's 451/1798-byte lower owners next.
Native source/TU convergence, full actor/product execution and original/runtime
FP exception behavior remain open. Historical ANM producers are unchanged.

## Ending dependencies reveal drop distribution and reuse the retained item pool

[Drop review](ACTOR_DROPS.md) corrects the provisional 451-byte "counter handling"
label: 00412140 distributes numeric types 1..18 from the existing 58h actor area.
It visits eighteen count words but clears nineteen, retaining primary type and
dimensions. Counts/dimensions/position are reloaded around actual creation.
Its signed RNG conversion differs from the existing signed-unit wrapper's
earlier unsigned-to-float rounding; reuse actual text RNG generation with the
observed rounding boundaries. Position Z adds double positive zero.

All122/457 native instructions in 451/1798 are reachable, returns/neighbors and
incoming refs are reviewed without external interior entries. The 1798-byte
factory uses the existing 2664-record pool at 4B44F0: 600 ordinary, 16 special and
2048 ring records. Reuse existing global/lifetime/ANM providers. Full linear
groups return their end pointer; busy ring returns can still advance index/issue
cells. Preserve those policies instead of inventing null-failure cleanup.

Two actual math leaves now have source: ellipse 41C9D0/30 and velocity 427D00/30.
Their complete cold /GL /fp:fast primary owners are 26/32 bytes with zero decoded
address fields, separate FCOS/FSIN and an EAX receiver instead of native
FSINCOS/ECX spill. Strict size rejection grants no exact credit. Real-CRT data
cases pass geometry, negative magnitude and negative zero. An initial fast test
TU folded the -0 literal to FLDZ; precise test-input construction preserves its
sign bit while owned math remains fast. The unchanged sign assertion then passes.
Full distribution/factory/ending source and original-runtime FP behavior remain
open; these actual callers provide the next codegen context.

## Complete retained-pool item factory before drop distribution

[CreateSecondaryItem](ACTOR_DROPS.md) reconstructs the complete1798-byte owner
using a checked projection of existing retained-pool storage and actual owned
ANM/sound/timer/math providers. Both lock modes pass the48-provider real-CRT
graph over prepared inputs: ordinary/special paths, full linear end pointers,
busy-ring advancement, threshold variants, last-free selection and byte/timer
retention. Types16..18 publish a separate layer 23 ANM at null position; its ID
goes to+968 while embedded VM state survives except color. Types10..15 queue55
and increment the captured cursor even at capacity. Ordinary4..7 create the
actual script100/layer 23 VM and queue50 before binding both embedded VMs.

Cold complete primary1761/native1798 has exhaustive decoding and46 fields, all
uniquely bound to native destination multiplicities. Register/timer/bind setup
and nullable-position code remain different; no exact row is added. Actual
factory context still emits velocity32/native30 with separate FCOS/FSIN. Do not
force private registers or remove a native path to fix sizes. The bounded
factory source gate passes, but pool bootstrap/product/runtime equivalence and
distribution451/ending362 remain open. Continue with actual distribution next.

## The retained-item update owns three dispatch tables, not four

[The complete worker](SECONDARY_ITEM_UPDATE.md) walks all 2,664 records. Use an
ordered condition chain for movement states and retain the three narrower
tables for pickup type, value-effect type and ending bonus mode. State 5
rebinds and skips the live tick. State 6 uses separate motion and effect timers;
reference mode 2 bypasses pickup rectangles but still advances enabled VMs and
item time. Preserve distinct release and creation sites in the value-effect
paths: an early shared event-10 control folded two native creation sites,
while the selected worker retains all six. [Capturing the typed ID after the
embedded VM runs](SECONDARY_ITEM_UPDATE.md#capture-the-effect-id-after-both-embedded-vms)
restores the live renderer read and the exact 79-byte lookup in the actual
worker graph. [The actual timer and surface-capture caller](SECONDARY_ITEM_UPDATE.md#recover-the-live-item-cursor-and-separate-queue-rejection)
restore the EDI cursor and ordinary binder call boundary; capturing the
mismatched effect ID before release keeps its zero store separate from the
full-queue path. The three mismatch releases still share one site. Bounded
VC9/CRT examples exercise the worker, but its complete comparison is still
nonexact.

## Drop distribution closes its source gate and reveals the ending callback cycle

[DistributeSecondaryDrops](ACTOR_DROPS.md) now has complete source using the
actual factory, text RNG, ellipse and normalization. The49-provider real-CRT
graph passes both lock modes, all 18 types/19 cleared words, negative/last-count
ignore, empty/full capacity RNG consumption, deterministic geometry, signed-zero
Z and actual ANM/sound effects. The same native 12-byte ellipse/item temporary
is represented by common XY prefixes; separate source temporaries are not retained.

Cold complete primary 463/native 451 has26 decoded fields. Twenty-one resolve
through canonical symbols; three unsigned corrections use double 2^32 instead
of native float 2^32, and two pi values lack a public MAP identity. No exact credit
or weaker normalization follows. An independent RNG input restores three global
fields missing from the initial 431/23 specialized context. Stack alignment/private
argument/store allocation remain open; use the actual ending caller next.

Next32 returns the unrotated high/low intermediates and rotates only stored
state, unlike Next16. Correcting reference geometry values, without changing
the RNG/math implementation or weakening assertions, resolves the initial test
expectation failure. Seed 5678 gives result 5AF59892/state 624A on the first call.

The actual ending callback is concrete:44A92F stores44A890 at actor+103C. The
eight-byte wrapper calls 44AF00 and returns0; eight INT3 bytes separate it from
44A8A0. Controller44AF00 reloads4B4534/actor+34 and creates another actor through
412990. This creates an ending/callback/controller/creator/state cycle assigned
to the R04/R06 package. The callback was an untracked inventory gap at discovery.
A null callback or replacement test hook does not close this production path.

## Review the newly found actor-ending callback independently

The previously untracked 44A890..44A897 entry now has its own boundary and origin
ledger decisions. Three native instructions cover eight bytes: call 44AF00,
zero EAX, return. Previous owner 44A880 ends at 44A889 before six INT3 bytes; eight
more INT3 bytes separate the callback from 44A8A0. The only full-PE absolute
entry pointer is the immediate in 44A92F that stores actor+103C. Interior
absolute-pointer and canonical fixed-control scans find no external references.
Its actual indirect consumer is ending 414AF0. Reviewed origin stays indeterminate;
callback role is not original-authorship proof. Source/exact ledgers are unchanged,
and the real R04/R06 controller/creator/state/ending cycle remains open.

## Complete ending body retains the actual controller obligation

[EndSecondaryActor](ACTOR_DROPS.md) now supplies sound, indexed ANM, primary and
distributed drops, post-distribution primary clear and actual conditional callback
dispatch. Its native callback result is ignored before returning 1. All 90 native
instructions and the 20 address fields are reviewed. Retained cold primary 344
versus 362 has complete ownership/decoding and canonical field multiplicities;
register/save/temporary/private argument contracts remain different. No exact
credit follows. A348/all 20 ordinary-COFF boundary diagnostic restores factory/
binding entries but changes sound/publication ABIs; it is not adopted.

The 50-provider real-CRT direct-input graph passes both lock modes, indexed ANM
file selection, sound, primary/distributed ordinary/ring/special items, clearing
and RNG consumption. The real nonnull callback 44A890/controller 44AF00 cycle is
not executed or replaced, so the complete ending gate stays open. Actor/master/
pool/renderer bootstrap and original runtime/product are not established.

[Cross-system prerequisites](ACTOR_CROSS_SYSTEM.md) now define the next actual
provider order:304 with existing lower owners,561 transition before 244 contact,
then 29-byte timer predicate/35-byte translation and the real 116-byte dispatch
subowners before 1438 damage. Reuse existing 4B4514 reference storage and existing
session/settings declarations. These close with the concrete controller/state/
creator group; optional null callbacks cannot close production execution.

## Graze reconstruction isolates a real stack frontier

[RegisterSecondaryGraze](ACTOR_CROSS_SYSTEM.md) now supplies the full 304-byte
counter/ANM/sound owner. It reuses canonical settings 4B0C40 via a checkedB8h
projection without changing the old prefix or accepted sources. A real input
data alias supplies that complete storage in the 46-provider CRT test. Both lock
modes pass signed saturation/wrapping, unchanged settings bytes, actual ANM
publication/sound, repeated capped values and missing/busy script behavior.

The initial 303/all 22-field /GL context uses a different BindScript entry ABI.
A normal-COFF boundary for only actual script binding restores native thiscall
without changing the source or other direct callee protocols. Complete primary
304/all 22 fields replay, but ten bytes retain 0Ch versus 10h frame/displacement
allocation. No inert local, padding or normalization is added and no exact is
credited. Keep this precise frontier for actual state/contact callers; the TU
partition and original nominal types remain open. Next 561 transition before 244
contact, then the damage prerequisites and actual ending/controller cycle.

## Contact transition supplies the actual classifier prerequisite

[EnterSecondaryContactState](ACTOR_CROSS_SYSTEM.md) reconstructs the complete 561
owner through the canonical 4B4514 physical view and existing global declarations.
It captures translated position, creates/looks up one layer 0/script 79 and 32
script 80 VMs, resets two timers with different value protocols, conditionally
queues sound 2, binds the embedded VM and applies distortion/session flags.
The 47-provider real-CRT graph passes both lock modes, all 33 publications/34
executions, actual duplicate-ID first-match semantics, retained scale/owner data,
embedded offsets and dialogue/distortion branches. Prepared inputs do not claim
player/reference/resource bootstrap or original-game equivalence.

Cold complete primary 508/native 561 has 18 fields versus 17 native, all candidate
destinations uniquely identified. The extra actual Find call replaces native
inlined hot-loop lookup; register/argument/result/restore choices remain open.
No exact credit or fake parameter/padding/copy follows. The bounded transition
source gate passes, making actual 244 contact classification the next package.
Damage prerequisites and the concrete ending/controller/state/creator cycle
remain required before full actor execution.

## Contact classification preserves FP boundaries and uses the real transition

[ClassifySecondaryContact](ACTOR_CROSS_SYSTEM.md) now supplies the full 244-byte
protocol. Its ordered outside comparisons preserve unordered contact/near
behavior, the squared distance and margin round to float, and the inner radius
threshold is a sum of squares. The 6D30 host word is the already reviewed
animations pointer. Session/state/flag gates apply only to the inner path;
positive grace still reports 1, while nonpositive grace calls actual transition.

The 48-provider real-CRT graph passes both lock modes, finite/equality/signed and
NaN/infinity cases, float rounding at nextafter-one, read-only gates and actual
33-VM/34-script transition effects. Prepared inputs do not close bootstrap or
original-game/runtime/FP exceptions. Cold full 238/native 244 has five exhaustive
canonical bindings; config pointer ECX caching avoids native EAX/reload, and the
zero-return block moves. No fake volatile/ABI/local or exact credit follows.
The supported transition remains 508; no historical cache cohort is rebuilt.
Next actual 29-byte timer/35-byte position leaves and the real 116-byte dispatch
subowners before 1438 damage and the concrete controller/state/creator group.

## Damage timer closes exact while translation retains its register frontier

[SecondaryDamageTimerView::IsNewMultiple](ACTOR_CROSS_SYSTEM.md) has complete
29-byte normal-COFF exact codegen, zero relocations and a current cold producer
receipt. It matches every byte after full 11-instruction boundary/caller review.
The actual 439ED0 and 4411D0 callers consume its integer result. It enters the
canonical ledger; original nominal types/authorship remain indeterminate.

Translation 422C10 has complete 35-byte primary PE/MAP/PDB ownership and three
exhaustive constant fields at native offsets. Six ModRM operand bytes exchange
EAX/ECX input/output roles; no fake receiver or exact credit closes them. The
actual damage caller uses the written buffer, so source declares no invented
pointer result. Real-CRT helper examples pass signed period/new-frame cases,
unchanged timer data, nonuniform/in-place translation and signed-zero Z.

The next 116-byte dispatch must call actual 4073B0/464,4079D0/94 and 408C10/20 bodies.
Its six raw entries select zero for 0/1/5 and the three owners for 2/3/4 respectively;
retain the session+3C gate and existing canonical setting words. It is not a
constant-return placeholder. Damage record callbacks and the actual controller/
state/creator execution group remain open beyond these lower leaves.

## Special damage uses accumulated boxes and distinct timer fields

[The actual three dispatch subowners](ACTOR_CROSS_SYSTEM.md) now have checked
source over the existing 43C4 session, without duplicate storage or a nominal
allocation claim. Rectangle damage accumulates 30+20+20, tests only new multiples
of four, rounds every bound to float and excludes only ordered separation.
The last bottom bound is Y-32: native retains the 32 constant across the x87
comparisons. Negative extents are not normalized and NaN axis tests survive.
Sweep uses integer frames for30/90 gates and independent fraction for its
float-rounded448-(fraction-30)*448/60 threshold. Ordered Y>=0 supplies the third
actual 14-damage path, including negative zero.

Cold complete20/native 20 nonnegative-Y code is exact, with zero fields and a
current receipt after boundary/origin review. Rectangle 476/native 464 and
sweep 86/native 94 completely own/decode all 8/3 constant fields with canonical
native destinations, but retain stack/prologue/x87 frontiers and no exact
credit. Real-CRT prepared-input read-only/rounding/unordered examples pass.
Actual116 dispatch is next; real 1438 record callbacks and the controller/state/
creator cycle remain open. No original-game runtime or product closure follows.

## Special-damage dispatch reuses canonical settings and all three real bodies

[ComputeSecondarySpecialDamage](ACTOR_CROSS_SYSTEM.md) now reconstructs the 116-byte
six-way switch using the existing43C4 session and settings root 4B0C40. Its 58h
read projection is inside the original 88h prefix; selectors are+50/+54 rather
than the unrelated+90/+94 fields. Wrapping secondary+2*primary, unsigned range
guard and entries 0/1/5 zero, 2/3/4 rectangle/sweep/nonnegative-Y are preserved.

The complete cold 112/native 116 primary owns/decodes all 13 fields, including the
six-entry raw table. All three globals and three real callees resolve uniquely;
seven native local destinations stay fixed rather than masking changed offsets.
EAX/EDI input, frame/save layout, early return and sweep tail-JMP remain codegen
frontiers; no exact row is added. All actual supported owners remain 476/86/20.
Real-CRT six-way/gate/wrapping/read-only examples pass without replacement
owned providers. The bounded dispatch gate passes; concrete shot callbacks,
1438 damage and the controller/state/creator cycle remain open.

## Damage's actual hit callback creates a retained-shot dependency group

[Concrete callback review](ACTOR_CROSS_SYSTEM.md) traces 437680's descriptor+30
index resolution through 4AEE10 to actual 43A950/243. The 1438 damage call supplies
real ECX owner/EDX shot/stack target-position inputs and tests the callback result.
43A950 generates six radius 12 shots through 439630/928 and a mutable descriptor
at 4B3358; actual RNG/rounding/normalization and all six iterations remain required
even at capacity. A null callback in a prepared test cannot close this path.

The descriptor's update callback 43AA50/100 eventually signals event 2 and creates
actual 4390F0/194 circular damage, the same 128-area table consumed by 1438. Recover
this producer and 43ACC0 geometry, then the retained-shot factory, real hit burst
and update contract before joining damage. Reached create callback 43A470/11 is
an inventory gap: it clears shot+54/+64 before returning 0, rather than doing
nothing. Its complete four-instruction/eleven-byte boundary, table pointer,
adjacent INT3 and absence of fixed external interior references now have separate
reviewed/indeterminate ledger records; source/exact remain open. Full table length,
other configuration callbacks and original runtime remain open. This focused
review adds knowledge and ordering only, without source/exact acceptance.

## The circular-area producer is complete native exact

[CreateSecondaryCircularDamage](ACTOR_CROSS_SYSTEM.md) now reconstructs 4390F0/194
with the actual 128-area table, shared 34h motion and real timer implementation.
Its complete cold primary PE/MAP/PDB owner replays all three linked fields and
every byte with zero differences after boundary/origin review. The native
in-place motion reset is essential: a value-initialized temporary generates a
different complete 217-byte owner. No extra local or padding forces the result.

Full capacity returns one-past without dereferencing input. Selection tests only
active bit0, clears the chosen 74h record and motion before reading XYZ, sets
flags 3, initializes the timer and writes damage/limit999999/period4. Real-CRT
examples pass capacity, bit/slot order, unchanged memory, signed integer frame
endpoints, stored-float rounding, negative/unordered inputs and alias sequencing.
Prepared data remain explicit; this exact owner does not close 1438 damage,
shot callbacks or original runtime. Geometry 43ACC0 and real tracking initializer
43A470 precede the required 439630 factory and 43A950 hit burst.

## The tracking create callback is exact and shot storage views agree

[InitializeSecondaryShotTracking](ACTOR_CROSS_SYSTEM.md) now supplies the reached
43A470 callback: actual tracked actor/serial clears and zero result, with the
native three-input callback contract. Its complete cold 11-byte normal-COFF
COMDAT, zero relocations and current receipt replay every byte exactly after
individual boundary/origin review. Real-CRT indirect callback tests retain all
other shot bytes; no default no-op or fake ABI supplies this owner.

The checked 78h shot view places motion 14, actor 54 and descriptor 74; owner+A58+
actor 54 agrees with the existing AAC reference view. The observed 8258 prefix
does not claim complete storage. Actual burst geometry 43ACC0 remains 32/native 30,
with complete primary ownership/decoding and zero fields: separate FCOS/FSIN
and private EAX versus native FSINCOS/ECX spill. Finite/signed-radius/signed-zero/
neighbor-memory examples pass with real CRT, without exact or original-runtime
credit. The next actual 928 factory must preserve configured callbacks and use
the existing ANM/motion/angle/RNG/timer/sound providers before hit burst/damage.

## The retained-shot factory preserves reuse and real callback ordering

[CreateSecondaryShot](ACTOR_CROSS_SYSTEM.md) now supplies full 439630/928 source
with the existing reference root, 256 retained 78h records and checked 34h descriptor.
Beam gate precedes capacity search; full capacity has no creation effects.
The selected record is reused, preserving motion/hit/timer-scale/tracking words
outside observed writes. Indexed emitter geometry and 995/1000 angle modes retain
actual RNG rounding/consumption, double normalization and radial behavior.
Actual ANM/lookup/auxiliary VM, configured create callback, signed sound and
captured primary-VM offset updates follow native order. Duplicate lookup IDs
therefore affect the old matching VM, not necessarily the newly allocated one.

Both-lock real-CRT cases pass with real owned providers and the actual tracking
callback, including uint high-bit conversion, last slot/full capacity, retained
memory, beam, radial/sentinel, rotation opcode, duplicate-ID and rejected binding
paths. The bounded dependency gate covers prepared data and the known burst's
null-create path; other configured callbacks and bootstrap stay product work.

Cold complete primary 877/native 928 owns/decodes all 31 fields: 28 unique canonical
symbol bindings, two double 2^32 corrections and one unnamed pi binding stay open.
Independent true lower-call inputs remove accidental fixed-global/argument
specializations; ordinary binding/polar support preserves thiscall entries.
Extra lookup call, stack/register/scheduling and ANM private-ABI frontiers remain
nonexact, without masked credit. Next actual 43AA50 update and 43A950 hit burst
using exact 194 area producer and real 928 factory before 1438 damage.

## Burst-shot update is complete native exact

[UpdateSecondaryBurstShot](ACTOR_CROSS_SYSTEM.md) now reconstructs 43AA50/100.
Its complete cold primary PE/MAP/PDB contribution replays all six linked fields
and every byte with zero differences after boundary/origin review. The real
fastcall callback inputs and canonical owner reload after animation event 2 are
preserved, using actual event/lookup/circular-area/timer providers.

State 2 suppresses further effects. Positive speed loses double(float 0.1), even
when that crosses zero; activation is on the next callback. Nonpositive or NaN
speed changes state, signals event 2 and creates radius 12/frame 15/damage 4 circular
damage. Full area capacity still receives the state/event effects. Real-CRT
cases pass float/state boundaries, propagation/duplicate/missing-ID behavior,
capacity, actual area/timer values and unchanged memory. The real interpreter
graph satisfies the shared event TU's link dependency; no execution/boot/runtime
claim follows for this nonexecuting event path. Next actual 43A950 hit burst with
its writable descriptor and real 928 factory, then 1438 damage.

## The real six-shot hit callback closes its bounded dependency gate

[EmitSecondaryShotHitBurst](ACTOR_CROSS_SYSTEM.md) now supplies 43A950/243 with the
real 928 retained factory, geometry, exact 100 update and exact 194 area producer.
A typed writable 4B3358 descriptor owns the reviewed fields and actual update
pointer. Six calls publish angles and share that descriptor; capacity exhaustion
still runs all six iterations and the last normalization. Original XYZ is read
each pass; Z adds initialized positive zero rather than copying the input sign.

Both-lock real-CRT examples pass six/partial/full capacity, uint high-bit RNG,
shared angle/descriptor identity, unchanged original/target/unrelated memory,
real ANM/script13/offset/sound and the configured nonnull update through actual
event and area creation. The prepared speed 3 direct callback example decays 31
times, activates on 32 and suppresses repeat effects. Actual frame scheduling,
original runtime and other configured callback domains remain product work.

Complete cold primary 241/native 243 owns/decodes all 15 fields; 13 bind uniquely,
while double 2^32 correction and unnamed float-pi remain open. All fifteen native
external fields are accounted for. Stack/prologue/loop layout and Z-add operand
order differ; strict size rejection grants no exact credit. Final ordinary
geometry support and CRT checks use precise math, with only that test helper
rebuilt for the final graph. Actual known hit-callback behavior is now supplied
for 1438 damage, followed by state/creator/controller closure.

## Damage integration preserves three different FP and timer protocols

[The complete 1438-byte integration contract](SECONDARY_DAMAGE.md) now retains
fresh target-attested span/neighbor/interior review and canonical control-flow
inspection before source. The existing 467 reachable instructions plus 3 alignment
bytes agree with 468 linear instructions; all 54 local edges and both RET8 exits
are accounted for. No source/exact acceptance is added by this review.

Shot boxes round to float, and beam top/bottom round again after a half-height
shift. Ordered separation/negative target-bottom excludes shots; unordered
bounds survive. Area axis bounds retain extended precision, circles round only
squared distance, and rotated paths round deltas/trig/results at distinct stores.
Area modulo eligibility is the opposite of the shot new-multiple predicate.
Ordinary hit conversion writes position.Z=float 0.1 and **speed** times 0.125,
not velocity: EDI is shot+18, so EDI+14 resolves record+2C. Preserve callback/
event/reload ordering, same-pass new-shot scanning, capped result and wrapping
score arithmetic. All required lower sources are now available; next reconstruct
this actual owner with those interfaces before actor state/creator/controller.


## Complete damage owner joins the actual mutable shot graph

[Damage source and reproducible checks](SECONDARY_DAMAGE.md) now supply the
full 1438-byte native owner. The real six-shot callback's newly created slots
are processed in the same damage scan; callback/event descriptor reloads, VM
replacement, different shot/area rounding and opposite modulo gates are retained.
Both-lock real-CRT examples pass with actual providers, including canonical
settings/score alias identity, area accumulation and score signed wrapping.

Cold VC9 complete primary ownership is 1279/native1438; all 21 decoded fields
bind uniquely to supported canonical roots/constants/callees. Native aligned
frame/cursors/FP scheduling, three versus one ANM creation calls and provider
private register contracts remain nonexact. Strict full-owner size rejection is
retained; this adds source coverage only, not exact or original-runtime credit.
The remaining upper dependency is the concrete controller/lower creator before
state/creator/ending closure. Completed families/raw review are removed.


## Ending's ten effects expose a concrete descriptor callback graph

[The retained-effect dependency review](SECONDARY_EFFECTS.md) distinguishes the
324-byte creator from actor creation: actual RET12 inputs include callback data,
then a 24-byte descriptor selects ANM initialization and installs four VM hooks.
The controller's ten type 1 calls require the real 310-byte initializer and its
update/draw/release owners, several in inventory gaps. Null hooks cannot close
this graph. Native controller ownership includes the five-entry switch table and
two alignment bytes beyond the analyzer's shorter body.

The real 50-byte mesh-node tail append now has complete source and passing
real-CRT traversal/retention/self-insertion checks. Cold primary ownership is
38 bytes with exhaustive zero linked fields; native address cursor/alignment and
node EDX versus candidate ECX remain nonexact. Keep that frontier separate from
creator/controller source and execution closure. The existing mesh constructor
is the real -1-script provider; its list head is owner+18, not a second global.


## Type 1 trail initialization retains the complete color and timer protocol

[The actual310-byte initializer](SECONDARY_EFFECTS.md) now allocates/publishes/
clears216 bytes, records initial XY, samples real uint RNG32, stores the signed
unit float before float-pi multiplication, initializes the real timer to1 and
builds the native red/alpha ramp before publishing full XYZ/layer13. The existing
ARGB view is reused. Both-lock actual-CRT full-record/VM-retention/high-bit RNG/
alias/NaN/negative-zero checks pass with actual timer/easing and no owned stubs.

Cold primary310/native310 and all9 canonical field bindings are complete. Full
replay retains22 color-loop cursor/branch/store differences; all other bytes
replay, but no exact credit follows. Native red-address cursor versus candidate
alpha-address cursor is a concrete later TU/compiler frontier. Continue through
the actual installed update/draw/release/event owners, not a null callback path.
Completed comparison/test families are removed.


## Actual trail updates generate on new integer frames, then always advance time

[The complete installed callback review](SECONDARY_EFFECTS.md) adds the four
known descriptor type1/5 gaps with full recursive extents and no external
interior references. Update407 now has actual source: fade old alpha, store an
8..16 radius from one uint sample, create/add a point, store float-pi then /10
from a second sample and call actual angle addition. Equal frames still advance
the timer. Zero scale generates once, then freezes; signed current>=16 completes
without touching scale or data. This preserves the actual two-stage FP stores.

Actual init/update lifetimes pass both lock modes at unit/half speed through15
points and62 RNG16 steps, including retained bytes/colors, alpha saturation,
frozen/equal frames and inert completion. Cold complete update401/native407 owns/
decodes18 fields,17 unique canonical bindings with unnamed pi open. The real
polar leaf32/native30 has zero fields; native FSINCOS/ECX spill remains open.
Affected initializer cold replay retains310/all9 fields and22 differences. No
exact acceptance or original-runtime claim is added; completed families are
removed. Actual drawing and the two actual3-byte callback owners are next.


## Trail drawing captures old data before world state, then reloads count/colors

[The actual42-byte draw owner](SECONDARY_EFFECTS.md) now joins real world-state,
polyline and flush. Its real-CRT SDK-mutation example retains the captured old
record while observing its changed count/colors and the new global renderer in
polyline. Pending quad flush, caches, strict capacity, native zero-count underflow
and retained VM/data checks pass without owned provider replacements.

Cold complete42-byte primary/all3 fields retains8 argument-setup differences:
native pointsECX/colorsEDX/stack count versus candidate pointsEDX/stack colors/
countEAX. It remains nonexact. The separately reviewed actual3-byte release and
event entries now each pass cold normal-COFF full COMDAT, zero relocations and
zero differences and enter the exact ledger. They are real descriptor callbacks;
actual VM removal owns allocation release. No larger callback/creator/runtime
closure follows. The concrete type1 body graph is sourced; general creator,
canonical descriptor provider and remaining callback domains are next.


## General effect creation naturally retains a hidden by-value ID return

[The complete324-byte creator](SECONDARY_EFFECTS.md) now supplies both ANM and
mesh branches with actual providers. Returning the existing ID wrapper naturally
emits the observed hidden-result/type/input stack, EAX output address and RET12.
The generic input is void data: actual type0 copies52 bytes, while trail callbacks
interpret XYZ. The descriptor script is captured before ID clear; actual hook
fields reload after initialization. Missing lookup still reaches native callback/
hook access. The-1 branch zeroes/appends a32-byte node and invokes real16x16 mesh
construction. No allocation or error policy is invented.

Final cold complete primary320/native324 uniquely binds all12 fields, including
its own CIL EH static. ANM private result/registers and append node register remain
nonexact; strict size rejection adds no exact credit. Both-lock60-TU actual-CRT
trail lifecycle/removal, absent initializer/other negative, disabled/tail and full
15-row mesh examples pass. The prepared writable descriptor inputs are not the
original initial table; actual other families and bootstrap remain open. Next
supply type5's alternate trail then type0/type2 and larger3/4 callback families.
Completed creator comparison/test/raw families are removed.


## The descriptor type 5 green trail initializer is cold complete exact

[The actual308-byte owner](SECONDARY_EFFECTS.md) reuses the216-byte trail layout
and real RNG/timer/shared-update graph, with baseARGB0xFF40FF00, first8 blue fade
and last8 alpha fade. Cold complete primary PE/MAP/PDB ownership, all9 linked
fields, current receipt and every target byte replay with zero differences after
focused boundary/origin review. This unit enters the exact ledger; the similar
type1 owner retains its22-byte frontier.

Both-lock real-CRT full-record/VM/angle/color/alias/NaN/negative-zero checks and
actual15-point/62-step lifetimes at unit/half speed pass for both trail variants.
The original descriptor data supplier and other callback domains remain separate
work. Completed green-trail and fixture families are removed. Next type0/type2,
then the larger3/4 families and original table before controller integration.


## Type 0 publishes the52-byte motion allocation before reading its input

[The complete129-byte initializer](SECONDARY_EFFECTS.md) now supplies actual
rows0/6's40FD40 entry with a reviewed gap boundary/origin. It publishes the new
operator-new allocation before copying XYZ aggregates, six scalar floats and
flags, then copies position into VM offset without changing layer or releasing
old data. Actual generated-slot aliasing observes the new pointer, which a copied-
temporary-first implementation would lose. Full-record/VM/old-data/NaN/signed-zero
and both alias forms pass real-CRT checks.

Cold primary129/native129 binds the sole new field, but full replay retains14
instruction scheduling differences at+56..+69. This is source coverage only.
Neighbor copy/update/private-register clone gaps remain separate. Completed
families are removed. Next type2's full initializer/update/draw/callback set;
its new-frame update creates type1 twice, then advances its actual timer.


## Type 2 pulse initialization is exact; its clock does not gate radius/alpha

[The full187-byte initializer](SECONDARY_EFFECTS.md) now has cold complete primary
PE/MAP/PDB ownership, current receipt, all7 canonical fields and zero differences
after boundary/origin review. Its44-byte record stores translated XYZ, timer0,
radius128 and the actual center/edge colors before VM offset/layer13. Actual-CRT
full-data/VM/translation/unordered/old-data/alias examples pass with real timer.

Four known type2 callback gaps now have full reviewed87/72/3/3 extents. The update
creates type1 twice only on new integer frames, but radius-=1.5 and edge-alpha+3
run on every nonterminal callback, including frozen/equal frames; terminal signed
current>=50 is inert. Draw reloads global renderer after world state and submits
actual circle15 with32 segments. Those bodies are still source prerequisites;
initializer exact does not close the descriptor, scheduling or product. Completed
initializer families are removed; next supply/test the concrete callback set.


## Type 2 pulse timing is per callback; drawing is complete exact

[The complete callback package](SECONDARY_EFFECTS.md) now calls the real creator
twice/type1 on new integer frames, but shrinks radius and wraps alpha on every
nonterminal call. Actual64-TU both-lock creation/removal tests pass unit/half/
double/frozen clocks, exact child/file/RNG/position state, negative radius,
alpha wrap, skipped-frame behavior and inert completion with null scale. Final
current source objects are used. Cold update86/native87 binds all4 fields but
retains duplicate-current-load and hidden-result register frontiers; no exact.

The actual72-byte draw is cold complete linked-PE exact with all4 fields. Real
world-state/circle/flush packet tests pass full34 vertices/32 segments, colors,
queued quads, signed radius and SDK mutation/capture/reload ordering, without
owned stubs. Actual release/event3-byte owners also pass cold full normal-COFF
zero-relocation zero-difference checks and enter the exact ledger. These close
type2 body prerequisites, not the lower-provider frontiers or original runtime.
Completed families are removed. Next original descriptor3/4 and full data supplier
before controller/state integration; no historical cohort replay is needed.


## Type 4 emitter initialization is exact, but its update creates real type 3

[The independent170-byte initializer](SECONDARY_EFFECTS.md) now has cold complete
primary PE/MAP/PDB ownership, all5 fields and zero differences after boundary/
origin review. The48-byte record stores raw XYZ, timer0, offsets0/0 and speeds
+18/-18; VM offset copies before mask2 clear while layer is retained. Actual-CRT
full-record/VM/old-data/raw-NaN/signed-zero and both input-alias cases pass.

Fresh target-attested calls and raw bytes order the next work: type3 requires
its own101/101 angle leaves and30-byte XY helper before full ribbon update;
existing angle/motion/area/atan2 providers are available. Both101-byte bodies are
identical to separately owned exact465280, but require their own source/binding
contexts. Type4 update emits type3 twice every4 new frames with sound28, then
advances its clock. Its second bounce test reads offset1 again after updating
offset0; preserve that observed behavior and reloads across real calls.

The data supplier/controller gate follows those actual3/4 families. Current170-
byte exact and hypothesis review do not close them or original runtime. Completed
initializer/fixture families are removed; pending ribbon/emitter review is private.


## Ribbon angle and XY prerequisite closure

[The three real leaf owners](SECONDARY_EFFECTS.md) now pass independent cold
complete primary PE/MAP/PDB comparisons:42E770/101 and46A520/101 each bind all3
constants;46A4A0/30 has no linked fields. All replay with zero differences after
fresh target-attested boundary review. Origins remain indeterminate. The angles
retain once-only correction and exact float-pi subtraction trees. The XY source
uses the native paired x87 primitive, as already established for independent
generated-animation owners; ordinary sin/cos was rejected at34 bytes with two
CRT calls and ESI destination. No padding, bytes or fake ABI hides that failure.
Final actual-CRT endpoints/adjacent floats, one-turn, signed-zero, NaN/infinity,
negative-radius, multiplication precision and pair-canary checks pass.

The next actual owner is469750/1511 initialization, before469D40/1236 update and
46A300/368 emission. Its24 vertices have28-byte stride and occupy2A0h; history
has12 XYZ points. Read-only constants confirm464 startY,128 phase numerator,
20 area radius and-3 scalar. Original table/bootstrap/product/runtime stay open.
Completed selected comparison/test families are removed; source/recipes remain.


## Complete ribbon initialization and retained codegen frontier

[The1511-byte native initializer](SECONDARY_EFFECTS.md) now has complete source:
1048-byte storage,24 raw-XYZ vertices,12 history points, double normalization,
actual guarded circular-area creation and timer initialization. The VM data
pointer is published before snapshotting head X; reference input follows clearing,
and the angle is reread after VM offset is written. Offset alias therefore yields
angle0. Aggregate copies preserve raw signaling NaNs; scalar FP copies did not.
The actual-CRT full data/VM/canary/128-area image, occupied slot, startup guard,
old-data, aliases, raw nonfinite/signed-zero and300-radian final BFCBE378 cases
pass. No owned providers are stubbed and no game-runtime claim follows.

Cold retained primary1562/native1511 owns/decodes all14 fields with unique
canonical assignments and constant-byte checks. Strict size rejection remains;
the late scale field at+1516 is part of the complete candidate, not a reason to
compare a prefix. Native field manifest stays unchanged. Dynamic diagnostic area
inputs prevent LTCG specializing away real frame/damage/owner parameters. The
sequential cursor experiment1581/1Ch frame was rejected; retained indexed source
has the native14h frame. UV/instruction scheduling, history addressing and vertex
cursor displacement choices remain open. Full437-instruction/native1511 review
finds only descriptor4AF1AC, no external interior controls/pointers and9 trailing
INT3 bytes. Existing conservative origins stay intact. Next actual469D40/1236
update, real3/4 hooks and46A300/368 emission precede descriptor/controller closure.
Completed selected comparison/test/review families are removed after checkpoint.


## Complete ribbon update and separate termination protocols

[The actual1236-byte update](SECONDARY_EFFECTS.md) now uses real motion, ribbon
angle/XY and CRT atan2 providers. It retains raw history shift, float fabs/40
reflection, strict area Y<-64 retirement, float angle differences and ordered
<=0 interior flipping (equality matters). Time>=30000 clears an outstanding area;
tail Y<=0 exits before touching area/vertices/timer. Phase wraps by repeated+1,
not fmod, and movement is independent of global time scale. The actual-CRT14-TU
fixture passes all straight vertices/history/attributes/VM retention, zero-turn,
reflection signs/unordered reference, threshold/short-circuit, polar/negative-
frame and real initializer/update lifetimes. At unit/half/double/frozen scales,
area retires on call19 and tail terminates on call26 with25 timer advances.

Cold complete primary1236/native1236 owns/decodes37 fields:36 unique canonical
assignments, unnamed double(float pi)+839 open despite equal constant bytes.
Strict field rejection remains; a partial-binding full diagnostic still differs
at856 byte positions and earns no exact credit. Actual callback address exposure,
active branch and float fabs recover ECX/alignment/native40; independent pair
cursors recover18h locals and EBP preservation. Register allocation, motion pair
ESI/native ECX, scheduling and local branches remain open. Final retained source
is executed after that cursor change. Header-affected init stays1562/native1511,
all14 fields assigned. Complete357-instruction review finds only4AF1B0 and no
exterior interior references. Next actual3/4 hooks and368-byte emission before
descriptor/controller closure. Completed selected families/receipts are removed.


## Exact real ribbon and emitter callback entries

[The six actual3/4 hooks](SECONDARY_EFFECTS.md) now have separate complete source
owners at46A220/230/240 and46A470/480/490: draw/release/event each XOR EAX,EAX;
RET, followed by13 INT3 bytes. Exhaustive raw pointer and whole-text fixed-control
scans find only each real descriptor entry, no exterior interior references.
The new gap candidates have reviewed boundaries and indeterminate provenance.
Each cold complete normal-COFF3-byte COMDAT has current source/tool/header receipt,
zero relocations and zero differences, so each is accepted exact. No original
class/signature/authorship is inferred from unused inputs. Actual VM removal
still owns generated storage; empty draw hooks are separate from main geometry.

Next actual368-byte emitter update and real creator/type3/4 hook/removal
integration, then original seven-row descriptor supplier/controller. Preserve
signed new-frame modulo4, sound28, both real creations and repeated offset1
bounce test. Prior ribbon lifetime tests do not claim these hooks were integrated;
that belongs to the upcoming graph. Completed COFF family/receipt are removed.


## Complete emitter and actual creator/ribbon/removal graph

[The368-byte native update](SECONDARY_EFFECTS.md) now queues actual sound28,
prepares two six-float type3 inputs, preserves updated-offset1 bounce testing
for both speeds and calls actual timer advance. Cold complete primary365/native368
has current receipt and all10 decoded fields uniquely assigned, including
constant bytes. Strict size rejection remains: cached current omits native's
post-copy three-byte reload, and payload/FP/hidden-result scheduling differs.
Full113-instruction review finds only descriptor4AF1C8 and no exterior interior
controls/pointers. No decompiler64-bit return, volatile, padding or fake ABI is
adopted. Both-lock78-TU actual-CRT ANM/factory/ribbon/hook/area/VM removal cases
pass at unit/half/double/triple/frozen time, plus guarded startup. They verify
all child initial states/hooks, actual retirement/freeing, no RNG use, file/ID/
sound/pan counts, offset cycles, asymmetric bounce witnesses, signed/equal frames
and inert null-scale termination. Skipped frames are not backfilled. The fixture
advances each child once after each emitter call; original scheduling/runtime
is not claimed. Completed comparison/review families/receipts are removed; the
complete active fixture family is retained for immediate descriptor integration.

The real7-row descriptor data is now fully specified:77/0/0/210/0/0/-1 scripts,
zero unknown002,27 nonnull fields. Types0/6 only initialize motion; their other
slots are null. Neighbor motion copy/update/clone gaps are separate from table
closure. Retain original168-byte writable initial supplier next, then actual
controller/state/creator/ending. Prepared fixture rows did not close that supplier.


## Original effect descriptor data supplier and canonical consumers

[The original writable array](SECONDARY_EFFECTS.md) now has source in
SecondaryEffectDescriptors.cpp/.hpp: complete168 bytes, seven24-byte rows,
scripts77/0/0/210/0/0/-1, zero unknown words and27 real callback bindings.
Types0/6 have only the shared motion initializer; type5 shares type1's hooks.
Cold normal-COFF inspection finds one full `.data` contribution, all27 DIR32
zero-addend fields and no `.text`/`.CRT` initializer. Complete relocation replay
against canonical source-owner addresses gives zero data differences. Distinct
MOVSX byte-table uses at40D845/43CE93/447B64/447BA0 support the next-data boundary
at4AF208. This adds no function exact credit or final linked-address proof.

The actual-CRT fixture now links81 TUs and the real supplier, saving its entry
image before explicit test mutation. Original-default emitter/type3 lifetimes
and signed/asymmetric/equal/frozen cases pass both locks, alongside actual type0
script77/full motion/null hooks, type5 green ramp/shared update/62 RNG16 steps,
and type6 disabled mesh with nonnull initializer deliberately unused. Canonical
rows remain unchanged across actual consumers. Original ANM resources/game
scheduler/runtime remain open. Completed data and full fixture families are
removed after checkpointing; next actual1700-byte controller/state/creator cycle.

Review method follow-up: linear text decoding stops at40F653 at inline data.
A full raw fixed-branch encoding scan over every617173 text bytes independently
confirms no exterior interior entries for all supplied ribbon leaves/init/update/
emitter and six hooks; recursive CFG and exhaustive raw pointer checks remain.
Do not use a linear iterator's early stop as whole-text reference coverage.


## Complete ending controller source and exact callback boundary

[The full1700-byte controller](SECONDARY_EFFECTS.md) now has natural source,
checked owner/item/settings projections and the real80-byte actor-creation block
contract. It retains script208 publication, ten actual type1 effects, all item/
notification modes and field reloads across calls. The actual8-byte callback is
cold normal-COFF exact with its sole real REL32 binding to44AF00, complete receipt
and zero differences. Provenance/nominal classes remain indeterminate.

Fresh x87 review corrects earlier arithmetic hypotheses: factor plateau6/3 is
for0.5<=input<1, with linear formulas below0.5 or unordered;>=1 selects8/4.
Every mode-dependent drop uses angle-negative-half-pi and speed2.2. FLD2.2 plus
two FSTP consumes speed then the retained lower angle; both native CRT conversion
paths preserve that lower angle. The earlier both-arguments2.2 reading is rejected.
Actual production inline math passes VC9 real-CRT threshold/adjacent/NaN/infinity,
signed division, truncation, product/addition wrap and full notification-image
checks. These never execute the controller entry or replace creator/state bodies.

Retained cold complete primary1752/native1700 has current receipt and all85
fields:79 unique canonical externals (matching native multiplicities) plus6
owned dispatch/table fields. Normal item support preserves stack4/RET16 but
requires stack sound, while native controller uses private EAX sound. An earlier
LTCG1700 context had EAX item position and60h frame; retained source restores70h
zero-vector aggregate and native case order. No exact credit follows either.
Four native notification copies are explicitly inlined; an outlined1080-byte
caller/helper context does not establish matching owner coverage. Complete474-
instruction/1678-code-byte CFG plus2 alignment/20 table bytes and full raw control/
pointer scanning find no exterior interior entry. Only44A935 stores the callback.

Next actual4773-byte state updater (34 direct game callees now sourced), then
582-byte creator with state-before-publication and owned table/map. Existing
SecondaryActorStateView API and actual actor virtual/global services must remain
in that graph; no stub, manual registration or null callback closes recursion.
Controller runtime/product/original runtime remain open. Completed selected
comparison/math/controller review families are removed; fresh pending state/
creator hypotheses remain private for the next package.

## Complete actor state update and concrete virtual dependencies

[The 4,773-byte updater](ACTOR_STATE_UPDATE.md) now has complete source using
the existing scheduler interface, genuine direct providers and checked physical
projections. Hooks receive state ECX. Fresh instructions establish the additional
signed damage division by 30 when distortion status is nonzero, distinct +78
distortion-frame access, swapped primary-VM size roles, fourteen-animation
placement, larger-horizontal-distance tracking, and old-radius/new-progress
mesh behavior. No actor virtual implementation or whole-state runtime is supplied.

The cold primary PE/MAP/PDB contribution is 4,755 bytes, all decoded with current
receipt. All 133 fields resolve through canonical source symbols/addends; native
has 141. Two timer calls expand with a TimeScale address and seven global loads
are cached. Complete replay includes 18 absent native bytes; strict acceptance
rejects the size. Codegen and complete source remain separate. Native absolute
fields must include virtual-data/BSS addresses, not only file-backed bytes.
Selected comparison families are removed after the local checkpoint.

Next actual creator 412990/582 must run state before publishing its node and own
the full table/map. Actor vtable 49FC50 requires real 4154C0/11, 419A20/1232,
419EF0/270, 41A000/1364 and 41A560/278 overrides before recursive controller
runtime. Existing base defaults, aborting test overrides and manual registration
do not satisfy those dependencies. Native product and original runtime stay open.

## Actual actor creator and remaining instruction owner

[The full 582-byte creator](ACTOR_CONSTRUCTION.md) now has source: real allocation/
construction, raw creation values, bit assignments and timer setup precede the
actual state update, which runs before node publication and whose result is
ignored. Identity and default ending settings are assigned afterwards using the
captured master. Child creation can therefore precede the parent's registration.
The real append retains an existing successor, and unsigned ID zero wraps to one.

Cold complete primary ownership is 610 bytes, all decoded with current receipt,
seven canonical external and seven owned dispatch/table fields. The complete
58-byte map agrees; changed local targets and extra code remain strict rejection.
Genuine constructor context removes normal-COFF EH overhead without changing
exception flags. The diagnostic still promotes parameters to EBX/RET4 and caches
the state subobject, whereas native has two stack inputs/RET8. Revisit with actual
instruction/controller callers; do not force registers or accept equal data as
exact code. Completed selected comparison families are removed.

The actual 11-byte slot-zero adapter tail-jumps to **4154D0/17,740**, an additional
state instruction owner required by the recursive gate. First supply the three
missing accessor leaves 41C4C0/52, 41C530/32 and 4377A0/106, then the four real
global accessors and the large dispatcher/adapter. Existing random/VM/generic
interpreter sources are reuse inputs. Whole recursive runtime and product remain
open; this checkpoint supplies no fixture stubs or virtual substitutes.

## Exact actor pointer-global virtual owners

[The actual integer/float pointer methods](ACTOR_GLOBALS.md), 419EF0/270 and
41A560/278, now have complete natural member source and cold normal-COFF zero
differences. All 21/19 DIR32 fields, code, alignment, tables and maps are covered
by current receipts. Scoped local fields use actual COFF symbol indexes, owner
sections and fixed offsets; repeated `$LN` spellings must not be resolved through
a name-only dictionary. Seven/four external fields bind the canonical master.
No comparator changes or local-offset waivers were needed.

Creation's existing 48-byte values project to four integers and eight floats.
Pointer references expose own cells, selected-actor cells and three integer
master words, returning null for unsupported references and retaining unchecked
selected-pointer arithmetic. Source order groups all eight own float cells before
the four selected cells, reproducing native physical blocks without padding.
The 270-byte owner includes three alignment bytes, 48 table bytes and 46 map
bytes; the 278-byte owner includes 52 table and 50 map bytes.

Full raw text scanning identifies one false opcode start at 423D1B inside the
verified FSUBP at 423D1A. No decoded exterior interior branch or raw pointer is
present; existing boundary confidence and indeterminate authorship remain.
Next three actual geometry leaves and both complete value readers, whose native
RNG/clock/conversion/fallback differences preclude a shared cast-based reader,
then the actual adapter/large instruction dispatcher. Whole recursive runtime
and native product remain open. Completed selected object families are removed.

## Actor geometry, value globals and x87 return boundaries

[Three geometry leaves and both value readers](ACTOR_GLOBALS.md) now have full
source through real member methods and existing RNG/VM/CRT providers. XY distance
41C4C0/52 and velocity angle 41C530/32 are cold complete primary PE/MAP/PDB exact,
with current receipts, sole actual CRT fields and zero differences. Distance
requires unrounded deltas followed by float-rounded squared sum/result; early
float deltas were a genuine 66-byte/precision mismatch. Coincident reference
angle returns +pi/2 after float delta rounding; NaN takes atan2. Its 101/native106
private-input/alignment frontier remains, with all three fields assigned.

The real value readers deliberately differ in RNG side effects, frame current/
fraction, angle references, selected-actor null fallback and script-ID lookup.
Unsigned RNG float conversion retains the exact integer in x87 ST0 until float
storage: seed 8000h produces 2967334899 before storing 2967334912. Actual real-CRT
checks separately validate both observations, both RNG lock modes and exact call/
seed preservation. Raw variable/pointer/readback, signed-zero, overflow, NaN,
2^24 delta rounding, CRT truncation, settings wrap, signed previous ID, difficulty,
flags and the actual negative VM script ID pass without virtual substitutions.

Retained cold integer reader is 1216/native1232 with all 138 fields versus 139;
own and selected world-X conversion share a candidate tail. Float reader is
1564/native1364 with all 122 fields and matching native external multiplicities,
but a different aligned frame/return layout. Both full tables and all fixed local
offsets remain strict acceptance obligations. The existing actual ANM consumer
preserves the shared RNG helper's two possible state inputs; omitting it lets
LTCG remove two/three native actor state loads through specialization.

Native boundary/origin classifications stay separate. A raw opcode candidate
into distance at 41C552 is inside CMP's displacement, not a control instruction.
The next actual owner is the 4154C0 adapter plus 4154D0/17740 instruction dispatcher.
Reference-angle alignment/private ABI also needs its other incoming R06 owners
(three of fifteen native calls are now supplied; 40B5E0/136 calls factory40A250).
No constructor-to-script or recursive controller runtime gate is claimed.
Completed comparison/test/review families are removed; the pending private
instruction hypothesis is retained for the next package.

## Exact actor-to-state instruction adapter

[The actual virtual adapter](ACTOR_GLOBALS.md), 4154C0/11, is now natural member
forwarding source and cold full normal-COFF exact with its sole actual REL32 at
+7/current receipt/zero differences. It adjusts ECX by the checked 1040h state
offset and tail-jumps to 4154D0. Full raw text and pointer scans find no exterior
interior entry, and only actual vtable49FC50 references its entry. Origin remains
indeterminate. At that checkpoint State::ExecuteInstruction was declaration-
only. The complete17,740-byte native owner now has source and a full nonexact
comparison; see [the dispatcher topic](ACTOR_DISPATCHER.md).

The subsequent work inverted the bounded maps into opcodes and supplied the
argument bridges and direct services. The discarded private hypothesis used
compact case IDs and had unnormalized-switch/ABI warnings; native instructions
and map bounds remain authoritative. Its useful contracts are maintained here
and in the dispatcher topic; adapter outputs and private hypotheses are removed.

## Actual actor argument bridges and bounded dispatcher map

[Six state argument bridges](ACTOR_INSTRUCTIONS.md) now have complete source over
the real current VM and existing generic value services. Supplied integer and
float resolvers 41A970/49 and 41A9B0/57 are cold complete primary exact with their
sole actual reference-service fields/current receipts/zero differences. The other
16/61/14/14-byte owners retain full 3/2/2/2-byte register or ADD-order mismatches;
matching extent alone earns no exact credit. Float resolution needs its common
float store after both branches, naturally reproduced by a conditional result.

Actual real-CRT bridge/value sources pass prepared immediate/relative/destination,
typed-pop, signed-zero, index-32 shift and current-VM replacement checks. Empty
indexed reads preserve index seeds (float raw bits 00000003h for index three),
while supplied -1/-1.0 references preserve those literal seeds. No concrete actor
virtual substitute or instruction stub is supplied; global/cycle execution awaits
the genuine dispatcher. Two raw opcode candidates are inside actual threshold
CMP/MOV operands, with no decoded exterior interior entry or raw pointer.

Independent complete CFG/map review of4154D0 confirms4263 instructions/16758 code
bytes,14 alignment bytes and968 table/map bytes. Actual code prefix through RET
is16769 bytes: using code-byte count as prefix length misses the cookie check/
epilogue. The bounded main map covers opcodes256..611 via143 compact destinations;
two additional tables each select five difficulty arms. The full register has74
direct targets at486 sites. Next actual record/setup helpers, then master/selected
and projection/animation services followed by drop/session/projectile dependencies
before complete dispatcher source. 412100/52 calls item/drop services and is not
counter reset4120A0. Completed bridge comparison/test families are removed;
pending dispatcher hypotheses remain private.


## Dispatcher record-area owners and master actor circle dependency

[Actual record-area contracts](SESSION_ACTOR_RECORD_AREA.md) now supply complete
40CAA0/312 and40CF60/717 source plus their lower414F40/369 actor-circle owner.
The shared distortion gate divides circle radius by3 but makes rectangle return
immediately. Circle records accept unordered distance, actor damage rejects it;
record cleanup's return does not gate item emission, and live position is read
after the actual callback. Both services exclude the2001st allocated record.
Rectangle marks flags8 without changing state, emits unclipped items and publishes
script96/layer23 effects before live sprite/color selection. Width NaN selects
the large unsized color table. Native table capacities/data are still open.

Cold full primary results are317/native312,676/native717 and369/native369;
all11/28/11 fields are uniquely bound, with299/670/25 differing positions. Equal
actor size does not grant exact credit: frame/saves/empty-list cleanup differ.
Ob2 retains native counter inlining; normal-COFF actual item source retains its
four-stack-argument ABI. The actual GetOffset caller prevents lookup from being
specialized to a global renderer: same-context complete lookup79/GetOffset27,
predicate93 and counter61 independently replay every byte/field. No exact ledger
entry is added for the three new owners. Actual-provider real-CRT branch/order/
NaN/color/item examples pass both locks; synthetic data does not close original
runtime or native construction. Completed generated families are disposable.
Next actual drop wrapper412100/52, then remaining direct dispatcher dependencies.


## Dispatcher drop emission and script-base cleanup

[Actual dispatcher consumers](ACTOR_INSTRUCTION_DROPS.md) now supply412100/52
and414DC0/369. Opcode409 always runs the distributor after optional primary
emission, then clears the primary type; allocation failure and empty counts do
not bypass that clear or initial distributor RNG. The wrapper is cold complete
primary PE/MAP/PDB exact: all four fields/every byte, native ESI descriptor/EAX
position, real item four-stack-input and distributor EDI-position/RET4 contracts.
Boundary/origin/sole actual caller/raw-interior review and real-CRT drop examples
pass. Its464/native451 distributor remains independently nonexact.

Opcode451 filters the established deferred cleanup eligibility by script base.
It publishes layer4 ending effects before marking1000000h, including negative-
script marking, and always advances/returns the entry master's timer. Files use
the live global master. Source does not call EndSecondaryActor, emit drops or
unlink. Cold full137/native369 has all four candidate fields bound versus17
native,357 differing/missing positions including232 missing bytes. Directed Ob2
inlines the timer while retaining factory215/native369 (352 differences); retain
Ob1 until the actual dispatcher/TU supplies the native factory partition. Two
raw interior pointer candidates are ASCII ENA language tags, not code entries.
Next actual session/distortion score/end/start chain before the reference-angle
consumer/factory and whole dispatcher. No product/runtime closure is claimed.


## Actual score caller context and distortion end ordering

[Session/distortion contracts](SESSION_DISTORTION.md) now supply score40E730/41
and End40E5E0/321. Normal-COFF score43 loads a register before IMUL; natural
assignment forms stay43 and Os switches division algorithms. The actual End
caller recovers folded stack IMUL under GL: cold complete primary41-byte
PE/MAP/PDB owner, zero fields/every byte exact, native ECX/stack/RET4. Only that
producer enters the exact ledger. Signed division truncates toward zero; i386
wrapping precedes the signed upper-only cap. Actual-CRT extremes pass.

End captures the gate, sets Stage scriptFlags1 and notifies all three ANM IDs
before clearing active, releasing/zeroing primary and position IDs and clearing
mask20h. Only then read live success mask2. Success adds rawScore/10, calls real
host event(0,rawScore), conditionally increments two90h-stride recording clears
when replay mode!=1 and queues sound30h. Failure calls host event(1,0) without
record access. Native callbacks can replace the singleton and clear success;
actual-provider real-CRT examples prove captured gate/live flags, pre-event-write
callback order, score/host/digit/record/audio effects and both lock branches.

Cold complete End271/native321 binds all18 fields versus19 native, full272
differing/missing positions including50 absent bytes. Score inlining, save/field/
counter scheduling and sound ECX versus native EDX remain frontiers. Same-context
lookup79/GetOffset27/release66/event102 independently replay every byte/field.
A sole constant-sound caller removes its sound input; restore a dynamic actual
service input and keep the remaining register frontier explicit. No End exact
or native gate/product/runtime closure follows.

Start40E060/1400 needs right-aligned text460800/225 ->sprite adapter4606B0/172
->outlined/solid GDI upload44E660/631 and44E8E0/392 ->pixel helpers44DC20/165
and44D8B0/872. Reconstruct those six in producer order using existing TextSurface
and actual Win32/D3DX/COM, then complete start, reference-angle consumer/factory
and the full dispatcher. Pending private text hypotheses support that next batch.


## Text pixel producers before right-aligned start text

[Both actual pixel helpers](TEXT_SURFACE_PIXELS.md) now have complete source.
Alpha44DC20/165 inverts32-bit alpha bytes, toggles16-bit alpha nibbles, or toggles
A1 alpha then clears the whole transparent word. Two A1 inversions lose RGB.
Unsupported formats return false; recognized empty work returns true. Fill
44D8B0/872 always returns true and processes only A8/A4. Cardinal neighbors
contribute if any alpha is nonzero; transparent targets preserve zero alpha.
32-bit writes unsigned integer means;16-bit additionally halves them. Updated
transparent RGB never propagates as opaque input. Destination pointer progression
is contiguous width, while vertical neighbors use pitch; bottom checks the full
surface height, so one requested row still reads its next unprocessed row.

Cold complete normal-COFF149/native165 and863/native872 bind every3/12 actual
relocation to canonical TextSurface versus3/11 native fields; full147/830
differing/missing positions include16/9 missing bytes. Neither is exact. Native
A1 expanded RMW, loop/save and field reload/caching remain codegen questions for
the actual GDI caller context, not permission for inert padding. Guarded real-CRT
pixel/format/neighbor/row examples pass with no owned substitutions. Boundaries,
GDI references, origin and raw exterior-interior candidates were reviewed.
Next outlined/solid GDI-to-texture44E660/631 and44E8E0/392 using these leaves and
existing TextSurface/Win32/D3DX/COM, then4606B0/172 ->460800/225 ->40E060/1400.
Completed pixel outputs are disposable; pending consumer hypotheses remain.


## Actual GDI outlined/solid upload owners before the sprite text adapter

[Both real GDI owners](TEXT_SURFACE_RENDERING.md),44E660/631 and44E8E0/392,
now consume actual surface/pixel/Win32/D3DX/COM providers. Font0/1/2/default
selects large Gothic/large Mincho/small Gothic/small Mincho; minimum height17 is
independent. Formatter argument3 is font choice, not Y. Outlined text draws four
shadow positions then foreground, or ceil(byteLength/2) raw two-byte chunks with
spacing*2. Solid prefill remains16-bit packed RGB nibbles regardless of surface
format. Both restore the font before/after alpha-invert plus transparent fill,
then upload source RECT width2*destinationWidth+22 capped1024 and height2*h+2
through real surface level0, D3DX filter4/null palettes/key0, and release surface.
Do not manufacture a surface fallback from the reused native height slot.

Cold complete primary637/native631 and403/native392 uniquely bind all24/18
fields versus25/19 native. Full611/388 differing positions include6/11 extra
bytes; neither is exact. Outlined text/x remain stack/RET32 versus ECX/EDX/RET24;
solid retains EAX font/RET24 but frame/output-slot/global scheduling differ.
An ordered font-test refinement improves some control bytes but does not imply
exactness or improve every full difference count. Actual4606B0 callers are the
next context. Raw interior pointer candidates cross MOV/CALL at44DE05/07 and
CRT AND/CALL at4940F0/F7; no actual interior entry is established.

Seven actual-source real-CRT paths pass real Win32 fonts/DCs, Wine D3D9 device/
COM texture/surface and D3DX9_40 under Xvfb. Device and all uploads return S_OK
with format26; destination-only texture changes, empty/nonempty/pair text,
font/metadata restoration, minimum height, width cap and teardown are checked.
The SDK wrapper observes then calls the real DLL; no owned provider is replaced.
Synthetic Arial/Times/format rows are not canonical data or original glyph/runtime
proof. Completed output families/XDG caches are disposable; pending adapter/
formatter/start hypotheses remain. Next4606B0 ->460800 ->40E060, then the actual
reference-angle consumer/factory and whole instruction dispatcher.


## Sprite text height gates, rectangle conversion and alignment correction

[Actual adapter4606B0/172](SPRITE_TEXT.md) now has source through real GDI/
pixel providers. Nonpositive height defaults17; positive1..8 return before input
access, while9 proceeds to lower min17 clamping. Four float edges truncate to
LONG through actual __ftol2_sse, and any nonzero solid chooses real solid GDI.
Cold full primary170/native172 binds all six fields and retains152 differing/
missing positions including two missing bytes. Aligned frame/private inputs/
outlined callee ABI remain explicit; same-context full GDI support frontiers do
not improve. No exact credit follows. Expanded actual-CRT/GDI/D3D examples pass
height gates, default/negative/9, positive and negative fractional rectangles,
negative solid and all ten real upload paths. Boundaries/origin/three native
sites/raw interior review pass; construction/original runtime remain open.

The old centered label for460800 was wrong. Native460800 uses unsigned half
advance then int(width-halfAdvance), the right-aligned service; adjacent4608F0
uses int(width)/2 minus quarter advance. Next reconstruct the complete225-byte
460800 variadic owner with unsigned font byte/default17, actual sprite texture,
post-format live fields and final flags1, then40E060. Source buffer capacity is
not proved by Ghidra's132-byte stack hypothesis. Keep its full original frame/
cookie/epilogue and all fields in comparison, without padding or fake ABI.


## Complete right-aligned VM formatter and actual variadic/GDI integration

[460800/225](SPRITE_TEXT.md) is now a real SceneAnimationVmView member. Natural
GL code retains ESI receiver and the8Ch buffer/security-cookie frame with a128-
byte source buffer; that frame does not prove original source capacity. Capture
unsigned size/default17 before vsprintf; read sprite/flags2 afterward. Unsigned
half advance precedes direct width subtraction/truncation, then actual sprite
texture/adapter/GDI and finally flags1. Do not replace the supplied format with
a literal wrapper or skip the final flag for height1..8.

Cold full primary227/native225 binds all6 fields,112 differing/extra positions
including two extra bytes; nonexact. A natural default17/positive-byte form
reduces the earlier167 differences without changing extent. Private adapter
argument/register scheduling remains. Complete same-context adapter170/172,
outlined637/631 and solid403/392 retain152/611/329 differences with all6/24/18
fields; none is exact. Boundaries/origin/two actual incoming sites/raw interior
scans pass. Header member declaration does not justify unrelated cohort replay.

Seven real-CRT/GDI/D3D formatter examples match complete scratch and texture
outputs from independent literal-x adapter calls, proving right alignment,
mixed string/integer/double varargs, empty/solid/skip and post-upload flags1.
Valid %n updates size to4 during real vsprintf while captured17 still draws;
the process-local CRT setting is restored. Actual VM constructor and all owned
providers execute, with real successful D3DX upload HRESULTs. Canonical resource
and original-game runtime remain separate. Completed artifacts are disposable.
Next the full1400-byte40E060 start owner, then reference-angle factory40A250/
consumer40B5E0 and the whole17740-byte dispatcher.


## Complete distortion start through actual text and related ANM providers

[Start40E060/1400](SESSION_DISTORTION.md) now has complete source. Private ECX is
numeric index, EAX name and one stack duration, RET4; the false thiscall receiver
must not become a fabricated object. All factories use layer23. Capture the gate,
reset its actual timer, copy names/increment attempts outside replay mode1, set
flags/state, publish1/74/2, format the supplied name, queue34, then create127,
copy live actor world position and write duration to real125/126 draw-chain VMs.
The draw-node search includes root+10. Keep the renderer captured for those
lookups. Score wraps32 before an upper-only clamp; stage137 precedes the live
seven-way stage switch. Outside1..7 retain the old primary ID.

The full extent includes1370 bytes through RET4, two alignment bytes and seven
owned DWORD entries. Cold complete primary1264/1400, all60 fields versus68,
full1340 differing/missing positions including136 missing bytes: no exact credit.
Frame/private-register/RET and stage/counter scheduling frontiers remain.
Discarded constant position/flags probes specialize the general factory/sound;
independent actual inputs restore their contracts. Full same-context factory365/
369 (18 fields,289 differences), formatter227/225 (six,117), adapter170/172
(six,152), GDI637/631 and403/392 (24/18,611/388), sound134/135 (nine,114) stay
nonexact; lookup79 replays every byte/zero fields exactly. No ledger exact is
added from source existence or support-only evidence.

All22 bounded actual-interpreter/CRT/GDI/D3D cases pass: every stage pair, both
5/7 thresholds, negative selection, outside stages, replay0/1/2, whole recording
preservation, counters/timers/signed score wrap/cap, real125/126 child creation,
negative/zero/positive duration, and actual successful uploads. Raw A%%B record
names draw A%B, with complete pixels matching an independent literal-x adapter.
One SDK callback replaces the global gate and changes actor/stage: the entry
gate stays captured and later inputs are live. Owned providers are never replaced;
SDK wrappers forward to actual D3DX9_40. Passive storage/synthetic data do not
close native construction or original-game equivalence. Next the reference-angle
factory40A250/consumer40B5E0 before the full dispatcher. Completed artifacts and
raw hypotheses are disposable; source/recipes/findings remain in Git.


## Actual emission cycle and exact prerequisites after distortion start

[Reference-angle emission](SESSION_ACTOR_EMISSION.md) is a recursive record
package: consumer40B5E0 computes the reference angle and calls factory40A250,
which runs updater40AA60; an updater control constructs another request and
recurses through consumer/factory. Do not supply only an outer factory with a
missing/replacement updater. Preserve full2064/2932/136-byte owners and table
tails, actual preserving binder/ANM/pool providers and native return distinctions.

Three prerequisites now replay cold complete normal-COFF exactly: request ctor
409400/33 with sole real memset REL32, record selector40D430/59 with both shared
descriptor DIR32+4, and paired polar40D640/30 with zero relocations. Request clear
extent is214h and only+208 defaults-1; the220h updater frame is not its size.
Selector uses signed record9F4/9F6 through VM+4B0 and five actual installations;
line450/452 offsets do not apply. Ghidra had only a label for40D430, so independent
read-only59-byte/16-instruction review, raw interior scans and all five pointer
assignments precede its new candidate/boundary/indeterminate-origin rows. No
inventory refresh or analyzer database mutation is needed.

The D0h descriptor rows are shared with existing laser services. Factory reads
C4/C8/CC as metadata; the physical17 raw triples do not prove17 logical variants.
Canonical row counts/data ownership remain open. Actual-CRT poisoned placement
constructor/guards, selector mappings/identity/extremes/full input preservation,
and independent polar/signed-zero/control-word examples pass. Native pool,
recursive execution and original-game runtime remain open. Next finish physical
request/record/control review and reconstruct the complete recursive package;
then the full4154D0 dispatcher and genuine-caller ABI frontiers.


## Complete record emission cycle through actual providers

[40A250/40AA60/40B5E0](SESSION_ACTOR_EMISSION.md) now share maintained complete
source, including all owned table/byte-map extents. Request214h fields,18 24h
commands, existing9F8h record/timer partitions and D0h descriptor metadata have
explicit physical projections. No second owner/allocation or canonical data is
invented. Preserve integer concurrent/display-flag tests (negative-zero bits are
nonzero), ordered angle/speed sentinel/NaN behavior, signed duration, actual
SetStageTimer versus SetFrame and low-word event wrap.

Factory rejects full pool with1 and spacing with-1 after partial position writes;
consumer continues on-1 and captures its entry pool/reference angle while later
counts/sound stay live. Actual recursion increments the parent cursor before
copy/call and afterward, with one further tail increment after requested cleanup.
Its final outer factory cursor can overwrite nested publication. Range span is
captured before PRNG, low endpoint read afterward; keeping those field references
reduces complete2096/2064 and1816 differences to2060/2064 and1720, still nonexact.

Cold complete primary factory2060/2064 has59 fields,55 symbol-bound; four private
pi/two-pi address fields have no MAP/PDB data ownership and are left unchanged
in every-byte diagnostics. Updater3320/2932 has all74 fields and3094 differences;
consumer132/136 has all4 and72. Frame/GS/stack-versus-ECX/private argument and
switch differences remain. Strict full-size rejection and unresolved fields
prevent exact credit; no ledger exact is added. Actual VM315/binder185/vector
reset52/SetTimer59/Random153 support extents replay independently with every
field/byte exact, and the refined request constructor remains cold33-byte normal
exact. AddAngles' separate normal exact survives; its GL private-data fields do
not receive anonymous literal acceptance.

Factory/control/recursive actual-CRT/ANM source groups pass both locks, including
all patterns, wrap/reject/full, real selector binding/queue/timers, NaNs/negative-
zero integer cases, event wrap, actual child emission and final cursor/sound.
Linking the whole host lifetime TU exposed unprovided registration/acquisition
callbacks, so the bounded driver keeps pool/resource/reference storage as inputs
and substitutes no owned body. Native host construction, canonical data and
original runtime remain open. Completed raw reviews/caches are disposable.
Next the full4154D0 dispatcher, then genuine-caller/private ABI and product/
runtime closure; source presence is not exactness.

## Separate pair/vector defaults in the actor dispatcher

4154D0 loads vector defaults at4CE8D0..D8 and pair defaults at4CE8DC..E0.
Isolated41C300/41C320 recipes had reused the vector symbol for the pair address.
Use the distinct `g_ActorInstructionExternalPair` declaration before joining
these contexts. Both19-byte reset owners cold-replay exactly with their two
unchanged canonical DIR32 destinations; accepted-unit totals do not change.
The source driver checks independently seeded pair7/8 and vector1/2/3.
Canonical storage definitions and startup initialization remain product work.

## First complete4154D0 instruction source and callback continuation

`SecondaryActorInstructions.cpp` supplies the complete natural state dispatcher:
all163 handled opcodes plus default, using actual argument services and owned
creation/ANM/session/emission/laser providers. Native419/420 return-1 on their
wait gates; normal arms return0. 318/319 actually fall through into the polar
setup arm and re-read arguments. The raw native opcode map, not decompiler
compact indices or its void hypothesis, determines these contracts.

Cold50-provider VC9/GL primary PE/MAP/PDB is14,120/native17,740. Complete bounded
code/data review covers13,301 throughRET,3 alignment bytes,115 destination
DWORDs and356 map bytes; all3,461 instructions are reachable. Native owns143
main targets and two five-entry difficulty tables. Candidate stack/RET4 and4B8h
frame differ from ECX/RET and308h. The complete836-field native recipe and602
candidate fields are retained:597 bind uniquely; five private pi/two-pi fields
remain raw, without value-based canonicalization. Whole maximum-extent replay
has16,953 differing/missing positions including3,620 missing bytes. Strict size
rejection is expected; no exact ledger row follows. The generic decoder's256-
index limit also remains explicit; the bounded read-only356-map review does not
change acceptance infrastructure. Natural `delete mesh` removes an extra free
wrapper call and binds the actual scalar deleting destructor402F20 in a fresh
cold replay, while retaining the same complete frontier.

The full callback gate remains open. Nonzero table entries are update1..6 at
41AA70/41B5F0/41B740/41BB40/41BD20/41BF50, damage1 at41ABA0 and contact1 at41B4D0.
All index0 entries are null; direct opcode534 adds no null guard. Contact41B4D0
was a database code label outside the inventory. Its sole raw entry pointer is
4AF124; independent80-instruction/280-byte CFG/RET, CC neighbors and mapped/raw
interior review admitted an indeterminate-origin candidate. Its complete source
was supplied later; it remains nonexact. The denominator stays provisional.

The next prerequisites at that checkpoint were4014F0/207 (actual320 ASCII
slots of138h at+97C, count+18F7C), then
4015C0/80 (real CRT variadic formatting/queue) and437A80/637 (rotated contact),
then the eight actual callbacks. Those bodies are now supplied, with Track193
exact and the other seven nonexact. Their lower damage/graze/ANM/emission/line
providers already have source. Keep native family construction, callback data
ownership and actual dispatcher execution distinct from the existing passing
ANM/emission fixture; that fixture never executes the new dispatcher. Full
contracts and commands are in [the dispatcher topic](ACTOR_DISPATCHER.md).

## Exact ASCII queue and formatter prerequisites for41B5F0

The actual queue4014F0/207 and formatter4015C0/80 now have natural Ascii owner
members and complete cold PE/MAP/PDB zero-difference replay. Queue has no linked
fields; formatter has all four real cookie/CRT_vsprintf/queue/check fields.
The actual independent formatter/queue caller context naturally recovers ECX/
EAX/EBX queue inputs and ESI/EBX/stack-varargs formatter inputs. First normal
217/99 and explicit-loop207/25 drafts remain discarded; natural strcpy emits
the native single advancing source-pointer loop. No register annotation,
padding, ABI invention or target-byte copy was needed.

Ascii+97C holds320 records of138h bytes, count+18F7C. Queue increments count
before the unchecked byte copy, copies raw position/current options afterwards,
and preserves record+118. Formatter runs real vsprintf before queue capacity
and option reads. Actual real-CRT examples pass signed-zero/NaN positions,
Shift-JIS/whitespace, mixed/empty varargs,255-byte/final-slot boundaries, full
queue rejection and count/option side effects. The `%n` examples explicitly
enable VC9 count output; its default-disabled invalid-parameter failure was
identified and corrected in the test setup, not credited as gameplay behavior.

Both reviewed extents/indeterminate origins remain. Raw exterior interior
control scans are empty; apparent pointer windows4A9795..4A9855 are inside
24-byte numerical triples, not code pointers. Callback41B5F0 codegen and full
Ascii scene/runtime integration remain open. The subsequent437A80 prerequisite
and all eight state callbacks now have source; their current frontiers are in
[callback contracts](ACTOR_INSTRUCTION_HOOKS.md). See [ASCII contracts](ASCII_TEXT_QUEUE.md).

## Complete rotated contact dependency437A80

The637-byte rotated classifier uses actual reference extents9E4/9E8, not the
circle's config radius. Rotate float XY differences by negative angle, float-
round sine/cosine, use16-times extents for near margins and unscaled extents
for inner contact. Only ordered strict rejection returns0/2, preserving edge
and unordered paths. Host+6D30, states2/4/3, flags2 and positive signed grace
block only inner contact. It returns1 only when invoking the real transition;
the circle's positive-grace return1 rule must not be copied here.

Initial normal609/637 and double-intrinsic linked604/637 (all7 fields,569 full
differences) are discarded. Native repeated float result stores are explained
by the pinned math header's natural float overload/helper return boundaries.
Using those overloads plus a negative-angle local gives retained cold623/637,
all seven uniquely bound fields and491 full differing/missing positions,
including14 missing bytes. EAX position/RET12 is recovered;14h versus native34h
locals and spill/branch layout remain open for actual41B4D0 caller/type context.
No forced register, volatile spill, padding or target edit grants exact credit.

The existing actual-provider contact driver now also passes rectangle/rotation/
edge/negative-width/extent/NaN cases, inner-only gates, positive/zero/negative
signed grace and actual transition/ANM/sound effects in both lock modes. It
links the real CRT math and all owned transition providers; no fixture callback
or virtual service closes the actual hook. Fresh whole-text/file raw interior
scans are empty; boundaries/origin remain reviewed/indeterminate. The subsequent
eight state callbacks now have source, with Track193 exact and the remaining
codegen/data/runtime gates still open. See [rotated contact](ROTATED_CONTACT.md).

## Complete actor instruction callback source and thin state members

The initial eight-body checkpoint supplied maintained first source, divided
into query/score, contact/damage and laser dependencies. The later tracking
refinement below supersedes its nonexact Track result. The native receiver is
the state in ECX; all return an integer with RET. The updater consumes update/
damage results and ignores contact's zero. Four-byte member-function pointers
express the actual interface naturally. Pinned VC9 normal COFF verifies state/
actor sizes and44-byte table data at relative0/28/36, with real member relocations.
This is a reconstruction model, not original nominal-type or data-ownership proof.
The affected state constructor126 remains cold exact; the updater's genuine
callback context is4727/native4773, all132 candidate fields bound versus141
native, full4469 differences. No historical header cohort was replayed.

At the initial eight-body checkpoint, Pull291/291 and ring348/348 were nonexact:
full264/127 differences and exhaustive field layout rejected both. Contact271/280, score289/325, split977/1018,
create525/476, scatter498/550 and track371/193 also retained complete PDB-owner
frontiers. The later tracking/lookup section below supersedes the ring/contact/
track results. The scatter's anonymous folded pi field stays raw, not masked; all
other candidate fields bind uniquely. No exact addition follows from these
source mappings. Native boundary/raw scans retain indeterminate origins and
reject apparent interior pointer windows that splice instructions/data words.

Pull uses the actual Vec2 SDK export, an ordered128 radius and strength/4800;
it changes only velocityXY/angle. Track stops at the first active/state1/value50C
match, writes VM+58/flags8 and returns signed frame>=20 only when absent. Score
uses the actual raw-score/formatter/queue providers, parent counter wrap15,
projected XY, font5/scales2/options and a global Ascii reload before restoration.
Actual-CRT/Wine-SDK leaf examples pass these paths, including NaNs, zero vector,
sentinel/final record, raw Z and full capacity. Synthetic score values are input
fixtures, not the canonical table owner.

Ring retains31 actual damage calls, normalized angular steps, wrapped accumulation,
two compression thresholds and cap80. Contact retains independent circle and
rotated-near graze checks, including negative signed multiples of3; two grazes
per call are possible. Split and scatter emit through the actual recursive
record consumer, invoke real virtual Transition, then reload the global owner
and follow its live cursor. Create-lines retains publication before Slot04 and
serial reload after the virtual call. No saved-next substitute, invented null
check, zero-step clamp, fixture vtable or base default closes the family gate.

The polar helper writes only XY while these native callback frames also read/
advance a third stack component without an established initializer. No zero Z
is manufactured. Original vector/local lifetime and observable third-component
semantics remain open, as do canonical score/table/descriptor data and concrete
laser overrides. Combined actual ring/contact/graze examples now pass both
lock modes:31 samples with negative/positive damage, two compression thresholds/
cap80, signed frame multiples, double script144 graze and actual33-child inner
transition. Retain independent lookup inputs and native search control flow,
then concrete line-family closure before full actor-cycle execution. Full contracts,
recipes and comparison limits are in [the callback topic](ACTOR_INSTRUCTION_HOOKS.md).

The actual table/callback dispatcher context still owns14120/native17740,
including all115 DWORD destinations and356 map bytes. All602 candidate fields
are decoded;597 bind uniquely, five pi fields remain raw, and full16964
differing/missing positions include3620 missing bytes. Earlier16953 was the
pre-table context. This selected cold replay adds no exact/runtime credit.


## Exact actor record tracking after restoring the real lookup contract

41BF50 now has complete cold193-byte primary PE/MAP/PDB zero-difference replay
with all four native fields. The source handles a found record inside the loop
and returns immediately, preserving the native first-match search instead of
the discarded five-record-unrolled/post-break371-byte candidate. An independent
real renderer/ID lookup in the probes prevents LTCG from specializing that input
to the sole callback global. Production signatures remain unchanged; no fake
ABI, no-inline stand-in, padding or flag sweep is used.

Both callback contexts independently retain the actual complete79-byte lookup
with zero fields/every byte exact and native EDX renderer/stack-ID/RET4. Track's
reviewed boundary/origin/raw scans and actual table entry remain; repeated
actual-CRT/SDK first-match/absent/NaN/frame/sentinel/VM-field examples pass.
Track alone enters the exact ledger. Query291/291 and score289/325 remain their
previous complete frontiers. Ring362/348/all12 fields/full294 differences and
contact278/280/all11/full267 supersede the earlier renderer-specialized contexts;
those equally sized or shorter candidates had never earned exact credit.
Source/runtime checks, canonical data, other callbacks and whole actor-cycle
closure remain separate. Continue their vector/local and genuine caller
contracts, then concrete laser family construction. See
[callback contracts](ACTOR_INSTRUCTION_HOOKS.md).


## Contact experiment discarded for handoff

The final uncommitted contact-local experiment changed origin references and
captured the angle immediately before rotated classification. Full286/native280,
all11 fields and268 differing/extra positions still rejected it. Its aligned
ESP/14h locals differed from native10h locals without an explicit ESP-alignment
prologue. It was not runtime-replayed
or accepted. Transfer cleanup restored the validated278/280 source and retained
only [the failed finding](ACTOR_INSTRUCTION_HOOKS.md), removing raw reports and
private scripts. Stack/TU context remains a hypothesis; do not repeat the same
local-only change or infer exactness from the six-byte extent difference.


## Exact acquisition through meaningful renderer ownership

Recovering AcquireAnimationDocument as a nonvirtual RenderBatchView member
restores the actual native renderer/slot protocol. The receiver reads its own
slots and is forwarded to the real BeginLoad provider; global callers use an
inline delegation. No data layout changes, unused self formal, register
constraint or manual padding are involved. Complete cold primary comparisons
are acquisition124/all8, gameplay loader89/all10, actual script extension238/
all5 and title initialization275/all15, each zero differences. Original nominal
class identity and TU partition remain hypotheses. BeginLoad450/454/all20/
full281 remains a separate frontier. The member-recovery checkpoint before
logger corrections gave stage297/all11/full165, also nonexact. Bounded owned-
source cases exercise cached/miss acquisition on an independent renderer;
whole-game runtime behavior and native product closure remain open.

The actual callee audit also finds three owners/four frontier recipes naming
AppendErrorLog207/464300 at the plain AppendLog211/464220 destination. Fix the
actual source operation and binding together; host-state's two failure paths
share that plain log and preserve hasError. No accepted owner used the wrong
binding. Corrected host startup339/all15 and actor-file startup248/all11 in
the host context are now complete cold exact; state334/all21/full36 remains
nonexact. A fixed native destination alone does not prove semantic callee
identity. See [the full finding and selected scope](ANIMATION_ACQUISITION_OWNER.md).


## ASCII initialization and the omitted real factory

401090/391 now has a meaningful ASCII member source with slot2, plain-log
failure, update4/draw69/overlay45 chains and two actual VM reset/sprite0/62h
bindings. The complete cold primary has all18 actual fields and10 differing
parameter-preparation bytes; no exact credit is granted. Sprite binding392,
reset315, acquisition124 and log211 support bodies are independently complete
zero-difference, so do not treat this as a wrong fixed callee binding.

Independent raw scan also finds a real factory at401400..401444, absent from
the function inventory and analyzer's caller summary. Attested read-only span,
recursive CFG28 instructions/69 bytes, CC neighbors, raw/control review and a
bounded canonical neighbor window establish a separate owner; origin remains
indeterminate. Numeric rdata patterns spanning double constants are not entry
pointers. The factory now has actual new/constructor/initialize/failure-delete
source and complete cold primary69/all5/full0 acceptance. Actual host automatic
VM arrays restore standard VM constructor107 and ASCII constructor115 support,
removing the first graph's extra EDI save/restore and factory71/69 rejection.

The real-CRT initialization example passes failure preservation, plain error-
flag semantics, independent owner with another current global, actual sprite
binding and layer/offset preservation, chain order/teardown and both factory
outcomes. Busy sprite-binding results are ignored as in native. Whole-owner
constructor clearing overwrites VM defaults; it is preserved, not normalized.
Next recover the binding source interface/ownership: TH10's actual file member
uses VM/index while TH12's free helper uses file/index/VM. Keep TH12's lack of
an internal VM-file publication. See [contracts, proof and scope](ASCII_INITIALIZATION.md).


## Exact ASCII initialization through the meaningful file binding member

AnimationDocumentView::BindSprite(VM,index) reads its actual data/busy/sprites,
changes no physical layout and preserves TH12's VM-file pointer. The global
file/index/VM entry delegates inline. TH10's file member supplies a natural
source-shape reference, but its VM-file write is absent in TH12 and remains
excluded. Complete cold canonical binding392/all1 stays zero-difference; the
two real ASCII calls now restore index-before-VM preparation, closing the
complete391/all18 primary. Its exact factory69/all5 also remains zero-difference.
Only initialization is newly accepted; original nominal names/TU/origin remain
separate hypotheses. No fake ABI, extra formal, padding or mask is introduced.

All four direct consumer contexts are cold-compared without widening to a
historical cohort: menu2399/2439/all61, event828/960/40-vs42 fields, event actual
execution884/960/all42 and VM13744/12992/421-vs435 fields. All remain strictly
rejected complete frontiers. Binding support is392/full0 in the basic menu/
event graphs,399/392/all1/full359 with stack file/RET4 in real execution graphs.
One bounded cold pre-change VM replay gives exactly the same399-byte binding
body after its sole actual field replay, zero old/new byte differences, and
the same outer VM size/field counts. That old ABI context is not a new member
regression; no equality or exact credit is asserted for the outer VM primary.
All four direct consumer real-CRT source drivers pass, retaining actual
member/facade file preservation, UV/matrix, scripts/callbacks and lifetimes.
See [proof, real receiver and scope](SPRITE_BINDING_OWNER.md).


## Gameplay loader source and isolated native stack-home frontier

GameplaySceneLoadThread42E9B0 now has complete source in GameplaySceneLoading.cpp
and a target-bound35-field recipe with actual ASCII/resource/music/workspace
providers. Captured global scene, fresh chain reads, partial sign/ASCII/text
failure state, plain-log error behavior, settings+200 memory-mode bit, fixed10-
byte pathname copy, ignored negative results and pause-before-workspace order
are preserved. The no-formal/status0/RET body is declared accordingly; startup
explicitly converts the callback address. Original nominal type and runtime
thread cleanup remain unproved.

Early-return helpers gave375/340,37-vs35 fields/full367 with35 extra. A shared
label gave331/340/all35/full330 with9 missing and wrong text-block placement.
The retained conditional failure block gives337/340/all35/full323 with3 missing.
Native PUSH ECX+0 and POP ECX+195/+338 are absent. A separate structural check
omitting just those three stack instructions aligns all94 remaining native/
candidate instruction records and branch identities. Strict complete-size
acceptance still rejects the worker; no exact entry is added. TH10's owner-
argument stack-home explanation is a hypothesis to investigate in TH12's real
caller/member context, not a dummy-formal or forced-save recipe.

The affected startup context retains complete exact Initialize238/all10 and
both10-byte/one-field callbacks. Previously empty update/draw manifests now bind
all6/all4 native fields:83/83/full50 and99/109/full89 (10 missing), still strict
frontiers. The separate117-byte creator context has no edited input and was
not replayed. Final six real-CRT source examples pass, covering partial failure,
late settings/chain mutation, preserved log flag and ignored audio/document
failures. These do not prove original-game runtime equivalence. See
[full contracts, diagnostics and scoped commands](GAMEPLAY_DOCUMENT_LOADING.md).


## Exact ASCII overlay and surface-receiver exclusion

DrawAsciiTextOverlay402030/101 now has complete natural source and strict cold
primary PE/MAP/PDB zero differences with all11 native linked fields. It flushes
current renderer, draws text selector1, reloads/flushes renderer, selects camera1,
applies actual perspective430A70, reloads current device/active viewport and
publishes index1 only after SetViewport. Its stack owner/RET4 and explicit1 result
are native. Actual flush213/all8/full0 and perspective361/all12/full15 support
remain separate. Both direct/callback real-CRT cases pass with renderer/camera/
device mutation and ignored drawing/SDK errors. Text pass340 and request1848
still lack source. See [contracts and scope](ASCII_DRAW_CALLBACKS.md).

A natural runtime capture member plus inline legacy facade does not recover
its EAX receiver: complete198/194/all3/full181 with4 extra, unchanged startup
update83/all6/full50 and draw99/109/all4/full89. Startup238/all10 and both10-byte
callbacks remain strict exact during the trial. The spelling was discarded and
all affected capture source/header/recipe bytes restored. No retained capture
change or extra exact entry follows; do not repeat it. See
[the bounded exclusion](RUNTIME_SURFACE_CAPTURE.md#meaningful-receiver-member-exclusion).


## ASCII pass source and remaining cache/counter home ordering

DrawAsciiTextPass401790/340 now has complete natural source and all23 native
linked fields at their actual positions. Complete final cold strict replay has
six real byte differences at24/34/89/221/225/242: native counter is in the local
frame and camera mode in the dead owner-argument home; candidate swaps them.
No exact credit is added. A function-scope counter initialized early gives344/
340/all23/full67 with4 extra; for initialization and signed-cache variants give
340/all23/full6. Both are discarded; do not repeat declaration/type permutations.
Retain the unsigned-cache/for-local-counter source and recover actual request
rendering context next. Both native contexts link actual pass/overlay sources;
overlay101/all11 remains completely zero-difference throughout.

The cache compares the full request+11C word, captured before Flush: zero selects
camera1, nonzero camera0. Distinct nonzero values still transition. Selector
filter+128 precedes camera work; count+18F7C is freshly read after each request.
Cached zero skips final restoration/flush, while empty/negative count restores
camera1. All six five-source real-CRT examples pass with actual pass/overlay/
callbacks/flush and explicit request/camera fixtures, including live count
publication, mode mutation during flush and renderer/device/viewport replacement.
The previous fixture-backed overlay driver's inputs are unchanged.

The real request owner4018F0 is named/declaration-reviewed but has no source
implementation. Preserve its full1848-byte inventory:1787 instruction bytes,
one alignment byte and three five/four/six-entry switch tables (60 bytes).
Analyzer interior references from those owned table cells are not external
code entries. Both actual callers pass owner/request stack words and RET8;
this pass ignores its result. See [full contracts and scoped commands](ASCII_TEXT_DRAWING.md).


## Exact glyph sprite setter and complete ASCII request source

BindAsciiGlyphSprite402390/90 now passes complete cold primary PE/MAP/PDB replay
with an exhaustive empty field list and zero differences. The real two inputs
naturally use EAX VM/ECX sprite; four ordinary chained UV assignments reproduce
all four float temporary store/reload sequences. Boundary90/24 instructions,
three preceding/six following INT3 bytes and indeterminate origin are reviewed.
It publishes sprite/UVs and changes no VM file, script, flags or size. This is
a distinct owner from file binding392, not a shortcut through that operation.

DrawAsciiTextRequest4018F0 now has complete natural source with all three switch
tables and63 native fields (18 local). Retained cold primary1840/native1848,
full1588 differing/missing positions including8 missing, is rejected by strict
size acceptance. Early VM-pointer source gives1836/all63/full1719; owner field
expressions and late method receiver give1836/all63/full1554. Native font3/4
reload the current character after writing pen Y; preserving that real read
boundary gives the retained1840 result. A precise overlapping-physical-view
negative control fails the cached byte form; the reread form and all source
examples pass. Keep semantic correctness independent of the full-byte count.

Font5 period centering intentionally differs from right alignment; font3/4 reset
Y for each nonblank glyph and comma adds unscaled3.0. Space retains the current
advance, and newline uses scaled line height but unadjusted X. Shadow adds/
subtracts2.0 from live coordinates, halves alpha and reloads foreground color.
File, text and renderer inputs stay fresh across drawing calls. Unknown fonts
reuse the existing sprite. Native required checks/cleanup/returns are preserved.

Actual geometry support is1100/1141 with its third corner stacked/RET12 instead
of native EBX/RET8; submission is1335/1320. Neither gains exact credit. The real
geometry dispatcher/caller ownership context is the next useful ABI evidence,
including canonical rotation/mode/dispatch providers absent from this new graph.
Do not force registers or invent formals. Text pass340/all23/full6 remains open;
overlay101/all11/full0 remains exact with the actual complete request provider.
Only the four connected units were cold-built; unchanged fixture-backed text/
overlay source drivers and historical renderer/camera cohorts were not replayed.
See [complete contracts, source examples and scope](ASCII_TEXT_REQUEST.md).


## Geometry caller context exclusion

Adding the actual rotation/mode/dispatch providers and a genuine independent
corner-array root input to the ASCII request graph does not recover the native
geometry protocol. One complete cold request primary remains1840/native1848,
all63 fields role-bound and1588 full differing/missing positions. Its geometry
support remains1100/1141, with third corner on the stack/RET12 and two calls to
the non-inline floor adapter; submission stays1335/1320. Strict size acceptance
rejects the request. The remaining planned producers were stopped after this
negative result; the probe/recipes were restored to the previous checkpoint.
All five native call sites agree on ESI VM/EBX third/EDI fourth/two stack corners,
including the unsourced43DEC0 owner. Do not repeat the dispatcher addition alone.
See [the bounded context result](ASCII_TEXT_REQUEST.md).

The floor call boundary is a separate, verified cause of geometry's private
input allocation. Canonical /Ob2 inlines the real small float adapter; a private
source control with /Ob1 and the SDK inline floorf(float) does the same. Each
complete primary becomes1104/native1141, all3 fields role-bound/full1094,
including37 missing. Both recover native ESI VM/EBX third/EDI fourth and two
stack corners/RET8, but lack the native aligned frame. Strict size acceptance
rejects both. The canonical source/profile is restored; these are bounded
controls, not exact admissions. See [floor inlining](ANIMATION_DRAWING.md#bounded-floor-inlining-controls).

An isolated geometry-TU /Ob2 override in the unchanged request graph does not
transfer that protocol: geometry1110/1141 remains third-corner stack/RET12,
and request1840/all63/full1588 is unchanged. The old four-unrelated-corner
probe edge distinguishes it from the real array/quad graph; merely adding the
array dispatcher retains that extra edge. A separate /Ob2+/fp:strict canonical
control also fails to recover alignment: floor29/full39, rounded1114/full1037,
unrounded1017/full947, with all expected fields role-bound and all strict sizes
rejected. Those profile edits are discarded. Do not repeat either isolated
profile/caller addition or add an alignment/register workaround.

The combined real-layout control is negative as well: remove the older drawing
root/four unrelated corner inputs, use the actual array/quad dispatcher and
geometry-only /Ob2. One complete cold request primary still gives1840/all63/
full1588, with geometry1110/1141 and third corner stacked/RET12. Therefore that
extra edge alone is not the cause. Every trial source/profile/recipe is
restored; no exact entry or source mapping changes. Do not repeat the isolated
or combined controls. At that checkpoint the next source owner was immediate
variadic4020A0/254 (now exact in the following section): format into256 bytes,
copy the string into a stack138h request,
then stamp live position/color/scales/options and call4018F0 directly. Its
native receiver/position use ESI/EDI with stack format/varargs and caller cleanup;
original nominal spelling and authorship remain unknown. The other unsourced
direct geometry caller is43DEC0/872. These are source-recovery priorities,
not proof that either addition will recover the remaining codegen.


## Exact immediate ASCII formatter and genuine request frame context

FormatAndDrawAsciiText4020A0/254 now has natural source as
AsciiSceneView::DrawTextFormat in AsciiImmediateText.cpp. The first complete
cold primary matches all254 bytes and all4 fixed linked fields. The genuine
independent position/format caller naturally gives native ESI owner/EDI position,
caller-cleaned format/varargs, aligned240h stack storage and the cookie. No
register convention, padding, local-order pragma or fabricated result is used.
All57 native instructions, eleven preceding/two following INT3 bytes, six actual
call sites and indeterminate origin are independently reviewed; both analyzer
and raw direct scans find no exterior interior entry.

Format into the maintained256-byte temporary, copy to a stack138h request,
then read the current position/color/scales/options and directly call4018F0.
Request118 remains untouched. No queue count/capacity, append or camera update
is involved. Exact physical offsets do not uniquely identify the original
nominal buffer capacity or names. TH10's512-byte queued formatter and VC7.1
profile are not transplanted. The real-CRT driver passes mixed varargs, Shift-JIS,
raw position bits, empty/255-byte strings, all initialized options, full/negative
queue bypass, late %n changes and nested stack-request independence. It uses an
explicit request fixture, not a lower-renderer or original-game runtime claim.

The actual immediate source restores request4018F0's native0Ch local frame and
changes its complete frontier from1840/all63/full1588 to1840/all63/full1351,
including8 missing. Owner/request still use EBX/EBP instead of native EBP/EDI;
geometry remains1100/1141 with third corner stacked/RET12, submission1335/1320.
Strict request size acceptance rejects it. Preserve this actual source context
instead of repeating the failed geometry profile/probe controls. The next actual
immediate caller is4021A0/245;43DEC0/872 remains a genuine unsourced geometry
caller. See [immediate contracts and scoped commands](ASCII_IMMEDIATE_TEXT.md).

## Grouped immediate ASCII numbers, 2026-12-02

4021A0/245 now has complete natural source in AsciiGroupedNumber.cpp. The one
actual caller44A6A9 supplies a signed ECX value and EDX position; LTCG obtains
these without a private ABI declaration. The source captures4B43B8 before the
three signed formatting branches and calls the saved scene's real immediate
formatter. Negative values take `%d`; thousands/millions use the exact comma/
precision formats and signed quotient/remainder operations. At>=1e9 native
performs no formatting write before passing the automatic buffer onward. Retain
this input-domain hazard; do not manufacture a fallback or run that path in the
source tests. Boundary81 instructions/245 bytes, adjacent INT3 separation and
actual call/reference review are complete; origin stays indeterminate.

The cold full primary is245/native245/all10/full148 and the strict field-offset
guard rejects it. Native110h locals/entry EBX save versus candidate104h locals/
million-branch-only EBX save are the remaining structural frontier. Adding the
real immediate/request/geometry providers leaves every normalized grouped byte
unchanged. The isolated260-byte buffer hypothesis gives108h locals without
fixing the saves; discarded. No exact ledger credit, padding or ABI workaround.
The real-CRT source examples pass through the actual grouped/immediate sources
with a request fixture. See [contracts and scoped replay](ASCII_IMMEDIATE_TEXT.md#grouped-number-caller).


## Popup drawing and recovered callback gap, 2026-12-02

43DEC0/872 now has complete source in ActorPopupDrawing.cpp. The80Ch owner has
file10/index14/VM18 and13 physical40h popup slots at4CC; the existing publisher
cycles only10. Drawing binds reversed digits, keeps marker10 in base196,
selects bases207/217 at frames52/56, computes alpha48..208 from signed truncated
squared XY distance, and preserves fractional spacing, live sprite width,
quad/submission order, untouched offsetZ and empty-slot behavior. Fog disable
flushes before device acquisition and clears runtime990 before SetRenderState.
Reference4B4514 is captured before traversal and reloaded after nonempty draws.
The bounded source driver uses real CRT and explicit lower fixtures; it skips
the D3D/fog branch and proves neither lower rendering nor original-game frames.

Full cold drawing primary854/native872/all21-vs22/full777 (18 missing) remains
nonexact and is rejected on size. The prior per-active reference spelling was
843/all21/full791 (29 missing). Current source recovers the actual capture/
reload protocol, but its linked candidate still combines the two native
reference-load sites. The selected sources contain no reference writer; whether
the real writer/owner context explains that placement remains open.
Native geometry's two-stack-corner/EBX/EDI contract remains a useful direct
caller constraint. See [popup contracts](ACTOR_POPUP_DRAWING.md).

The real draw caller43E240/7 was outside the provisional inventory. Constructor
43DB40 registers it at43DBE8; all3 instructions and nine INT3 bytes on either
side were independently checked, with no interior entry. Its natural fastcall
facade now passes complete cold normal COFF comparison with its sole relocation
bound to actual stdcall43DEC0/RET4. Add it to the inventory/boundary/origin and
exact ledgers while retaining indeterminate authorship and open inventory
closure. This is one complete exact adapter, separate from its nonexact callee.


## Popup update gaps and near-one clocks, 2026-12-02

Recovered43DE10/162 and43E230/7 from executable gaps. Recursive canonical CFG
covers all61 and2 instructions with no internal unknown/alignment bytes;
adjacent INT3 runs are4/14 and8/9, and direct/absolute scans find no interior
entry. The attested analyzer has no functions there; actual43DB40 registration
at43DB93 and ECX-to-EAX tail bytes establish the callback/provider relationship.
Origin remains indeterminate and inventory closure stays provisional.

ActorPopupUpdate.cpp owns the complete13-slot update: global motion scale moves
Y first, each active timer copies previous and uses its own scale, strict
(double(0.99f),1.01f) clocks increment integer/fraction independently, other
scales round float addition before truncation, and current>60 clears active.
No implicit initialization, scale guard, digit or renderer operation. Whole
owner-byte source examples cover13 slots, flags and inactive preservation,
independent/aliased scales, threshold neighbors, expiry and native integer wrap.

Cold primary162/native162/all5 differs only at104/106: candidate's scale-first
load/add versus native fraction-first. Plain source operand exchange and +=
both produce identical complete code; excluded. Native standalone464A80 itself
uses scale-first loads, unlike this inlined owner; the original shared timer
API/member and inlining context remain open. The independent callback
primary is exact7/all1 with its actual EAX43DE10 binding. Only that callback
enters matches.csv; the updater and standalone464A80 timer remain frontiers.
See [popup update contracts and selectors](ACTOR_POPUP_UPDATE.md).

A bounded write-access scan over tracked function extents finds4B4514 stores
only in4359A0/266 and436270's maintained destructor. The native constructor
builds nested state, clears the entireC59Ch object at435A84, then publishes EDI
at435A8C. This identifies a lifecycle writer, not a per-frame update. Untracked
code is outside that scan's claim. Whether recovering the true constructor/TU
context changes popup drawing's reference-load placement remains open; do not
synthesize a per-frame global writer in a probe for register pressure.


## Genuine registered popup drawing context, 2026-12-02

The popup drawing root now takes and calls actual fastcall43E240 via the new
ActorPopupDrawingCallback.hpp, rather than escaping43DEC0's stack-owner entry
as a synthetic callback. Its real exact normal-COFF source supplies the genuine
stack/RET4 edge. Cold callback7/all1 stays exact; full drawing854/native872/
all21-vs22/full777 (18 missing) is byte-identical. The real-CRT driver passes
with the maintained header and actual callback source.

One bounded /GL callback-provider control, keeping the same actual caller graph
and drawing profile, produces identical complete drawing bytes and a full7/all1
zero-difference support facade. It neither fixes alignment/reference loads nor
proves the production TU partition. The maintained normal recipe and its full
original producer family were restored and verified; no receipt was refreshed
by hand or old cohort rebuilt. Do not repeat that switch alone. Next inspect
actual popup initializer43DB40 or reference-constructor member/array ownership,
not a synthetic writer/parameter for register pressure. See
[registered-edge evidence](ACTOR_POPUP_DRAWING.md#actual-registered-drawing-edge).


## Complete exact popup initialization, 2026-12-02

43DB40/230 now has complete natural source. The first cold primary PE/MAP/PDB
comparison passes every byte and all9 fixed fields. Native EAX owner, ESI
chain/VM, EBX priority and EDX-file/ECX-index/EAX-VM binding emerge from genuine
providers and independent dynamic inputs. The canonical77-instruction extent,
9/10 INT3 boundaries, actual43DDA1 caller and indeterminate origin are reviewed.
A raw unaligned4A4369 coincidence crosses float440.0 and zero, not a decoded
interior code reference.

Copy the current ASCII transition file to popup+10, allocate/register update15
and draw43 chains with actual fastcall callbacks, publish owner+8/+C after each
registration, capture the current file, Reset VM18, explicitly stamp VM.file
and bind sprite196. Ignore binding failure and return0. Unrelated flags and
all13 popup records/ring index are preserved; this is not the parent constructor.
Real-CRT examples execute actual initialization/registration/Reset/Bind sources
with seeded allocation and unexecuted callback fixtures, including busy-file
failure, link/context/flag preservation, UV/matrices, raw storage and redzones.

Both actual callback support bodies remain7/all1/full0. Update support remains
162/all5/two differences104/106 even in this real initializer context. No
lower owner or whole-game runtime credit follows from the exact initializer.
Next creator43DD50/117 constructs VM plus13 timers, clears80Ch storage, sets
flag2, publishes4B4524 and calls initialization; preserve its native failure/
delete branch without inventing an initializer error or inert writes. See
[initializer contracts and selectors](ACTOR_POPUP_INITIALIZATION.md).


## Genuine popup creation and constructor-address context, 2026-12-02

43DD50/117 now has natural C++ creation source: existing4524 lifetime prefix,
actual13 popup members, VM construction, member timer flag initialization,
80Ch clear, DWORD flag2 and singleton publication before unchanged Initialize.
The native error/delete branch stays intact despite Initialize returning0;
no fake status or inert initialization store was added. Recursive CFG41/117,
15/11 INT3 boundaries and both actual40ED9D/422107 callers are reviewed, with
indeterminate origin retained. The real-CRT driver checks clear/publication,
success/failure ownership and automatic real VM cleanup using explicit boundary
fixtures, not original-game execution or a codegen error-return provider.

Initial /GL graph129/native117/all7/full109 has ESI VM-constructor and EBX
parent-destructor inputs. Ordinary-COFF VM source restores ECX but adds new-
expression EH cleanup,204/native117 with unmatched EH/cookie fields; rejected.
Actual Stage construction takes the same constructor address for8+3 VM arrays
at4029BF/4029DC. Including that source under/GL restores public ECX without
losing no-throw information. The real runtime-session teardown is also supplied.
Current complete creator120/native117/all7/full28 (3 extra) matches construction/
publication/initialization and differs in the parent EBX save/move/restore versus
native stack/RET4. Strict size guard rejects; no exact credit. Source, profile
and actual callee input roles remain separate. See
[creation contract and selectors](ACTOR_POPUP_CREATION.md).

## Popup owning type, CRT exception contract and EH closure, 2026-12-02

The actual80Ch owner now contains VM18 and13 popup records at4CC directly,
with its recovered clear/flag2/publication constructor. The historical
SessionVmOwner4524PrefixView spelling remains for existing mappings; the
temporary derived storage projection is removed. That structural refinement
alone leaves creator120/native117/all7/full28 unchanged.

TH10's useful exception-contract lesson applies with TH12's pinned VC9: expose
the real CRT free no-C++-throw contract locally before parsing the inline VM
destructor under/EHs. This removes the extra eight-byte state store and gives
parent43DC30 a complete273/all23/full0 body. A first body-only check is still
insufficient: the initial EH thunk passes ESI to a private30-byte VM destructor,
whereas native saved-owner EBP+4/member18 cleanup needs ECX and34 bytes.

The real Stage8+3 VM arrays supply the observed destructor/constructor address
escapes. In the maintained cold lower ownership graph, parent273/all23 and
every byte agree; full EH handler27/all3, FuncInfo36, unwind map8, ECX cleanup11/
all1 and real VM destructor34/all1 also agree with fixed roles and complete
source/PDB ownership. Native metadata has one unwind state transitioning to -1.
All three existing exact sibling owners retain zero-difference comparisons;
406930 becomes482/native482/all45/full29 with its manager field at133 instead
of130 and settings/register scheduling differences, so remains nonexact.
No metadata bytes, fake destructor ABI or forced registers entered the source.
See [lower cleanup details](SESSION_LOWER_CLEANUP.md).

## Exact popup creation through real exception visibility, 2026-12-02

Creator43DD50 is now cold117/native117/all7/full0. Its earlier120-byte graph's
parent was actually209/native273 without an EH frame, using private EBX.
Keeping only the lower TU under/EHs did not restore that frame in this mixed
graph. The two actual Win32 critical-import callers, ChainRegistration.cpp and
RuntimeSessionLifetime.cpp, inherited/EHsc; selecting/EHs for those two sources
restores the parent EH frame and stack/RET4 input. The creator remains/EHsc.
Combined with the real free contract and Stage VM address escapes, this closes
the unchanged natural creation source without a failing initializer, extra
parameters, forced registers or destructor ABI attribute. Original production
TU partition and flags remain unknown.

In that same cold creation producer, actual initializer230/all9, VM constructor
107/all1, parent273/all23 and the complete handler/FuncInfo/unwind/member/VM
cleanup path also agree. Canonical acceptance counts only the primary117-byte
owner here; support closures retain their independent units. All three existing
creation, lower-cleanup and session real-CRT source drivers pass. The five lower
owners, two release adapters and session teardown were replayed only for their
actual affected sources; no historical header cohort was rebuilt. See
[creation evidence and controls](ACTOR_POPUP_CREATION.md).


## Real lower cleanup settings/event context, 2026-12-02

The isolated406930 graph links the already recovered real host-event and VM
factory/pool/publication/script/flag/sprite sources with independent dynamic
service inputs. Its cold482/native482/all45/full27 restores the native EAX-
settings/EBX-amount inputs, reducing the generic graph's29 differences. Native
ID load/clear scheduling and manager field130 versus candidate133 remain open;
strict full-field rejection and nonexact status are retained. The four exact
lower recipes and their producer are unchanged, and no maintained source body
or public ABI was edited. Settings support remains86/native90, with entry-save
and early-return differences. Native settings direct callers include complete
item pickup426FF0/189 and two edges inside425C20/5072, beyond406930 itself.
These actual callers are the next context evidence; adding diagnostic parameter
permutations or forced register saves would not recover their source.
See [isolated context](SESSION_LOWER_CLEANUP.md#isolated-real-settingsevent-caller-graph).


## Actual item power pickup and shared incoming liveness, 2026-12-02

The complete426FF0/189 owner is now ordinary SecondaryItemView member source.
It uses the already reviewed item position96C and a projection of existing
settings/score cells, with no new storage. Native32-bit score wrap/+1/cap,
amount1 settings return use, current reference refresh4385B0, two popup modes,
sound13 and post-callback adjustment reload/+12/limits are preserved. All57
native instructions/189 bytes are reachable; four incoming edges belong to
425C20/5072. The sole raw absolute-interior hit overlaps aligned float60 at
4A4040, and is not a pointer. Origin remains indeterminate.

The cold maintained member is185/native189/all16/full149 with4 missing;
strict size rejection and nonexact status remain. A bounded ordinary free-
function form has the same frontier. This is not a reason to add a dummy local,
ABI attribute or register spill. Both native pickup189 and settings90 preserve
ECX, while current source185/86 do not, and both services share the unsourced
425C20 caller. Its actual incoming liveness is the next substantive context
hypothesis. The new item source also supplies that genuine settings return-
using edge to the isolated406930 comparison. Other exact lower/item factories
and historical cohorts were not rebuilt merely for a member declaration.
See [pickup contracts](SECONDARY_ITEM_POWER_PICKUP.md).

Reference constructor4359A0's flagged strides now have actual record context:
256 shots atA58 end8258; a contiguous eight-group candidate ends8978 before
tracked/locked8980/8984; areas start8988 with timer4C/flags5C. The128 live area
slots endC388, while construction visits an additional area-sized position
with flagC3E4, endingC3FC before grace timerC400. Whether that is an array129 or
pool128 plus separate member remains unknown. These observations refine the
full owning declaration without overlapping timer arrays or source/exact credit.
See [member observations](ACTOR_POPUP_DRAWING.md).


## Exact full reference construction and real member ownership, 2026-12-02

4359A0/266 now has complete natural constructor source and fullC59Ch owning
layout. Keep the historical SessionReferencesLifetimePrefixView spelling for
existing lifetime mappings, but its two actual VMs, prefix timers,256 shots,
eight emitter groups,129 constructed area-sized positions and late timers are
now real members. Existing lookup/damage views keep their shifted bases and
128-slot allocator domain. Array129 versus array128 plus a separate record is
still a nominal-declaration hypothesis, not proven original source identity.

The body only clears the complete allocation and publishes4B4514, without flag2.
All pre-clear timer masks and pair-array calls come from real C++ construction.
First normal COFF258/all10 validates the layout/roles; first cold linked primary
266/native266/all10/full0 agrees in full PDB/MAP ownership with stack receiver,
RET4 and EAX owner. Distinct no-op pair constructors3/3 and the actual generated
vector iterator33/all0 also agree with402710/4395C0/402790; no returns, registers,
raw bytes or frame padding were manufactured. Stage8+3 VM arrays preserve the
actual ECX VM interfaces. Full handler27/all3, FuncInfo36, unwind map16, saved-
owner EBP+4 thunks for VM14/4C8 (11/14 bytes), VM constructor107/all1 and VM
destructor34/all1 agree. Only the266-byte primary adds canonical credit.

Independent native CFG covers71 instructions/266 bytes including the executed
loop alignment. The actual factory calls at436452, preceding return/INT3 and
following six INT3/helper bytes are reviewed; no exterior interior references
were found. Origin stays indeterminate. Generic references destructor417/415/
all32/full143 and release28/all3/full0 survive the expanded owning type; actual
session remains1140/1135/all116/full1078. The unchanged dispatcher/outer/header
cohorts are not replayed. Constructor source now supplies a real publisher for
the popup drawing-context question; startup435AE0 and factory436410 remain open.
See [constructor contracts and verification](SESSION_REFERENCES_CONSTRUCTION.md).


## Actual reference publisher in the drawing graph, 2026-12-02

The drawing context now links complete exact reference construction, real VM
source and Stage member-array address escapes, exposing independent actual
construction and registered drawing operations. Global4B4514 is published by
the maintained constructor body, not a guessed write inserted into a frame.
Cold drawing is still854/native872/all21-vs22/full777 with18 missing and strict
size rejection. Its same-image support constructor266/all10 and full EH,
FuncInfo, map, member thunks, VM/pair/vector-helper closure all agree, as does
registered normal callback7/all1. These checks do not duplicate canonical credit
or prove original TU partition. No drawing algorithm/ABI or inert pressure
parameter was changed. Keep the real graph, but do not repeat the constructor-
writer addition alone as a load/frame solution. Startup435AE0/1557, factory
436410/151 and actual renderer/caller context remain open.
See [drawing context](ACTOR_POPUP_DRAWING.md#complete-source-publisher-context).

Reference initialization follow-up: TH10-style derived vector values change only
two x87 operand-load bytes; factory normalized bytes are unchanged. Constructor-TU
visibility of the real CRT free nonthrowing contract removes mixed-context extra
destructor EH stores, but leaves the417/native415/all32/full143 slot-address
frontier. Destructor-TU-only visibility and pointer/helper spellings do not close
it. These bounded warm diagnostics grant no exact credit and retain no source
or profile changes. See [reference startup](SESSION_REFERENCES_INITIALIZATION.md).

## Reference reset and actual actor-factory context, 2026-12-02

Reset436100/324 and cleanup435900/78 now have complete ordinary source. Reset
captures the original reference owner across release/global replacement, uses
StageTimer Set(-1) atC420 but SceneVmTimer SetFrame(-1) atA30/A44, zeroes the
released8258 ID, reloads host/settings for actual life-display update, signals
all sixteen emitter IDs, refreshes the captured owner and only then writes825C=1.
The seven-case three-TU real-CRT protocols cover timer states, zero/mutated IDs,
host/settings/reference replacement, callback writes, negative counters and
refresh exceptions, with full owner-byte/redzone checks. Actual event102/all2,
release66/all2 and host-counter210/all0 supports agree completely in the selected
image. Reset's missing native ECX save/restore and UI argument scheduling remain
separate from source behavior; no stack word or private ABI is manufactured.
Cleanup's increasing-index/pointer loop restores the native latch and initial
pointer scheduling. See [complete comparisons and commands](SESSION_REFERENCES_RESET.md).

Adding the actual CreateSecondaryActor graph to viewer Update was independently
cold-tested with79 TUs. Complete Update1228/all78/full304 is rejected; actual
factory610/native582 is a real PDB contribution, and callback5/all1 still agrees.
This control does not close the36-difference canonical spawn frontier. The
unchanged47-TU recipes retain their prior evidence. The79-TU graph is separately
preserved as update-script-viewer-with-factory, with a new output path requiring
its own future cold producer, not a relabeled/refreshed receipt. See
[factory context control](SCRIPT_VIEWER_UPDATE.md#actual-actor-factory-context-control).

The cleanup/constructor gap also contains four further executable entry
hypotheses absent from the provisional inventory:435950/11 returns global
references+988 (the existing quantized-position fields),435960/11 returns+9A0,
435970/11 returns+9AC, and435980/19 updates flagsC414 bit1 from the low bit of its
native ECX input with an EAX owner. Straight-line native bytes and intervening
INT3 establish this follow-up, not complete boundary/origin acceptance. Current
direct-reference helper finds no entry callers. Return types/field bounds for
9A0/9AC, exterior interior references and original ownership still need review;
do not silently count the gap as constructor padding or add a fake EAX/ECX ABI.

## Aligned frames, exact session release and outer startup, 2026-12-02

A native prologue `push ebp; mov ebp,esp; and esp,-8; sub esp,N` establishes an
8-byte-aligned frame. In outer421CD0, a second `push ebp` saves that frame pointer
on the aligned stack, allowing EBP to hold the zero constant in the body. The
matching `pop ebp` restores the frame pointer **before** `mov esp,ebp; pop ebp`
restores entry ESP and the caller's EBP. EBP is not still zero at `mov esp,ebp`.
Two distinct source causes of frame alignment were observed in this target:

* `__declspec(align(8))` on a four-byte local aligns the *frame* and reserves an
  eight-byte slot for that object (CameraTangent4317D0/31 keeps its float at
  `[esp+4]` of an eight-byte frame; two locals grow the slot to `0Ch`).
* A `double` local that the optimizer keeps only in x87 registers still requires
  the aligned frame but consumes no slot. Outer startup421CD0 uses this: an
  eight-byte frame holds only the captured session pointer at `[esp+10h]` and the
  rounded float at `[esp+14h]` while `and esp,-8` is still emitted. Spelling the
  same division as a `float` with `align(8)` yields the same offsets but a `0Ch`
  frame and only three callee-saved registers; spelling it as an informal
  register-only `double` reproduces native's `08h` frame and the full four-register
  allocation (EBP zero constant, EBX event constant2, ESI/EDI pointers).

The rule generalizes only when the frame-allocation input matches the native
layout; a plain `double` temporary that both the front end and the optimizer fold
before frame allocation emits no alignment at all. Bounded warm diagnostics of the
same TU are not acceptance evidence, and LTCG codegen can differ materially from a
standalone non-`/GL` compile (39 bytes here), so only the linked producer is
authoritative for this owner.

`ReleaseSecondarySession` /422770 is a new complete cold exact 38-byte normal-COFF
owner with four bound relocations; it clears `g_RuntimeSceneLoading`, then calls
the stdcall destruction422290 and `operator delete` on the captured secondary
dialogue session. Its callers are seven replay end-menu sites. Origin, nominal
name and production TU remain indeterminate, and the nonexact422290 callee earns
no credit from this binding. See [session release](RUNTIME_SESSION_RELEASE.md).

Outer startup421CD0 now holds a complete 1453-byte candidate against the native
1452 bytes in its selected36-TU actual-provider graph. The aligned frame, the
captured-session local, both wait loops, the fresh-VM reload after notification,
the measured double rounding sequence and the exact factory order are retained.
The earlier "block-layout only" assessment was incomplete. A 2026-12-03 cold
producer confirms the1453-byte extent, all140 source-bound diagnostic fields
and1305 differing/extra positions including one extra byte. Register selection,
score-row addressing, resource-flag read width and instruction scheduling also
differ. The canonical comparator rejects the extent, so none of this is exact
credit. See [the corrected complete frontier](RUNTIME_SESSION_START_REVIEW.md).

Using `CharacterRecord()` twice instead of a cached reference is what restores
native's memory `cmp [index+590h],1869Fh; lea; jge; inc [mem]` counter pattern.
The failure/reuse ordering resisted source-order, `goto success` and `if/else`
spellings of the same CFG; no manufactured cold block or fake branch was added to
force it. See [outer startup review](RUNTIME_SESSION_START_REVIEW.md).

## Small-owner register frontiers, 2026-12-02

Four bounded near-misses were re-examined while looking for the next exact
normal-COFF win. Each is recorded so the same spellings are not retried:

* `LeaveRuntimeCriticalSection`431800/37 is byte-identical except one SIB byte:
  native encodes `dec byte [esi+edi+930h]` (index register as base) where the
  candidate encodes `[edi+esi+930h]`. The two forms are semantically identical.
  Rewriting the subscript as `index[array]`, as `*(index+ptr+930h)`,
  `ptr[930h+index]` and as a compound assignment all canonicalize to the same
  address node and keep the candidate order. The frame-less EDI/ESI convention
  itself already matches, so this is an encoder/valuator ordering frontier, not a
  missing source construct.
* `RebindSecondaryAnimation`461F40/36 differs in two bytes: both sides load
  `*id` for the by-value `AnimationVmId` argument and push it, but native loads
  into ECX before the push while the candidate overwrites the incoming EAX
  pointer. Introducing a named `AnimationVmId` local changes nothing. The callee
  `FindAnimationVmById`461920 already reads the id from the stack and the
  renderer from EDX in both builds, so only the scratch choice differs.
* `SecondaryIntDestination`469080/48 differs in two `add` positions: native
  computes `(frame+reference)+data`, the shared inline
  `SecondaryStack::RelativeAddress` yields `(data+frame)+reference`. Writing the
  additions directly in one call site changes the primary function's LTCG
  register assignment (self moves from EAX to ECX) and makes the extent worse, so
  the shared helper was left untouched. The helper is used by 37 units including
  exact43D4/44F4 owners, so it must not be edited for a layout experiment.
* `TranslateSecondaryDamagePosition`422C10/35 is semantically inverted rather
  than merely encoded differently: the one native caller43A1C8 passes the
  destination in EAX and the source vector in ECX, while the selected probe graph
  assigns the destination to ECX. Swapping the declared parameter order would
  flip the roles but changes the mangled name and every call site (including the
  compute-secondary-damage graph); it was not applied because the native evidence
  shows the *call* convention, not the original parameter order.

Most remaining uninventoried owners take arguments in EAX/EBX/EDI/ESI through
LTCG own-register conventions, so a normal-COFF unit cannot reproduce them at all:
a taint scan over every unreviewed owner smaller than160 bytes finds no
stack-argument or no-input owner except four one-byte library stubs. Those owners
need real linked providers, not new COFF recipes.


## Secondary shot position-angle owner (0043AD50)

The 52-byte owner at 0043AD50 is a separate physical copy of the actor
position-angle calculation. The call at 0043A579 in the still-open 0043A480
shot steering owner passes ECX = shot+14h (motion.position), EAX = tracked
actor+1074h (world.position). Both coordinate differences round to float
before CRT atan2, and the result rounds to float again. The actual field
expressions in the bounded probe recover the native private register inputs
without explicit register declarations. The cold VC9 primary PE/MAP/PDB
comparison is exact over all 52 bytes and the sole __CIatan2 linked field.
The existing reviewed boundary and indeterminate origin remain unchanged.
The complete steering caller is not yet sourced.


## Additional physical XY-angle copies (004088F0, 00439380, 004393A0)

The reviewed 31-byte entries 004088F0 and 00439380 both evaluate atan2 from
XY words at offsets 0/4 and return the float-rounded result in ST0. Separate
indexed-input probes preserve the native EAX pair input and aligned frame.
Each complete primary owner cold-compares exactly, including its single
__CIatan2 linked field. Incoming references and nominal types remain open.
The adjacent 35-byte 004393A0 instead stores the result through ESI and
returns that output pointer in EAX. Its natural C++ body and independent
indexed output/input probe recover the private register transfer, but the
initial candidate is 24 bytes: VC9 stores directly to the output instead
of rounding through a stack temporary. This entry remains a frontier.

The follow-up 004393A0 comparison now passes at all 35 bytes and the sole
CRT linkage. The local `volatile float rounded` expresses the observed
intermediate store/reload before the output store; no original volatile
qualification is claimed. Ordinary local assignment optimized to 24 bytes,
while the explicitly aligned volatile local produced 33 bytes with the wrong
scratch offset. The plain volatile float restores the natural +4 stack home
and ESI-to-EAX output return. All three affected units were cold-rebuilt and
strictly rechecked with zero differences. No ASM, padding or fake ABI inputs.


## Additional position-angle copy (0046A4E0)

The complete 52-byte owner is a distinct physical copy of the XY
position-angle computation also recovered at 00408820 and 0043AD50.
Its ECX origin/EAX target inputs independently round the two differences
to float before CRT atan2, then round the result to float. A bounded
dynamic indexed-vector probe recovers the private register inputs without
explicit register declarations. The selected cold PE/MAP/PDB comparison
replays its single CRT field and all 52 bytes with zero differences.
The reviewed boundary and indeterminate origin remain unchanged; no
original incoming reference or nominal owner is asserted.


## Chain callback cleanup (00462330)

The separate 12-byte physical owner clears the three callback fields at
8h/Ch/10h of an existing ChainElement. Native unwind entries 00496E80
and 00496E88 select the elements at offsets0 and24h, consistent with the
two ChainManagerView heads. The bounded two-head probe retains the native
EAX element input. All12 primary PDB contribution bytes match, with no
linked fields. The ordinary helper does not assert a recovered nominal
destructor or change the class lifetime behavior of unrelated owners.


## Scaled settings value addition (00427CA0)

The 37-byte owner used at 004269B4/00426A8C/00426C33 receives the actual
session settings and a stack float. It scales by double100, truncates
toward zero, adds in the 32-bit word at38h and clamps only against the
signed upper limit atB4h. The existing SecondaryGrazeSettingsView
provides both fields; no new settings allocation is inferred. Native
ESI receiver and two linked fields match in a fresh selected cold
comparison. This leaf does not itself award graze, increment the
separate graze counter or trigger rendering or sound.

The `test-secondary-item-drawing-and-tween.py` real-CRT fixture also
checks scaled value addition, negative truncation, upper clamping,
wrapped signed addition and unchanged unrelated settings fields.


## Physical vector cross product (00431780)

The separate75-byte body computes the same ordered cross product as
the inline CameraCross expression in StagePerspectiveCamera.cpp. The
left and right inputs use EDX and ECX, with caller output storage and
returned pointer in EAX. The natural local CameraVector captures all
three components before assignment to the output; the generated code
rounds X and Y to scratch, loads the final Z operands before storing
X/Y, then rounds and stores Z. This preserves valid input/output
aliasing, unlike three direct independent output assignments. Fresh
selected cold PE/MAP/PDB comparison reproduces all75 bytes with no
linked fields. No original incoming reference or nominal declaration
is asserted, and the existing inline camera path is unchanged.

The same focused item-value/cross real-CRT fixture verifies the physical
cross-product owner with separate output, output aliasing either input,
and all three arguments sharing the same vector. All examples pass.

## Dispatcher publication and creator schedules

[Opcode 273](ACTOR_DISPATCHER.md) and opcode 277 both set the animation
angle and its dirty bit, but the native dispatcher has a separate float
reader at each site. Keeping the explicit post-copy VM reload and the
angle result in 273 recovers that distinction. The argument bridges
`41A900` and `41A950` have 117 and 42 direct references, all in the same
17,740-byte dispatcher. Reordering free-function parameters or co-locating
the accessors with the dispatcher did not recover the integer ABI. The
[three exact indexed bridges](ACTOR_INSTRUCTIONS.md#six-actual-argument-bridges)
instead capture the live owner, then load its current VM. They restore
EAX state / ECX index in the real dispatcher as well as the primary cold
comparison graph. The complete result and sole generic callee field are
verified separately for each bridge.

The [publication controls](SCENE_ANIMATION_FACTORY.md#dispatcher-publication-controls)
separate typed ID wrap from front list linking. A typed counter restores the
native add/compare/add but not EBX for the VM. Copying a whole cleared node
also recovers the front `InsertAfter` successor branch, at the cost of a
stacked VM and a worse dispatcher. Do not confuse the closest publisher
extent in this graph with matching its private ABI in opcode 263.
The [263/272 release split](ACTOR_DISPATCHER.md#retain-both-opcode-263-publishers)
recovers both primary-front calls and both ordinary binds in 263. The source
separates the relative-front flag reload from the release shared by absolute
front and relative back. VC9 still merges the branch suffix and introduces
an extra test in 272. Call-role multiplicity agrees across the whole owner;
release fields, register contracts and fixed destinations do not yet agree.
[Refreshing the operand VM between the script and file reads](ACTOR_DISPATCHER.md#refresh-the-operand-cursor-for-each-detached-publication-read)
retains the same roles and reduces total interval deviation. A synthetic
callback exercises replacement of both the current VM and its owner while
the real integer reader supplies the script. The shared release is still open.
For [273's separate publication tail](ACTOR_DISPATCHER.md#test-the-live-runtime-lock-directly-in-opcode-273),
a direct flags test after publication restores the native memory operand
and lets the ID load sit between `TEST` and the conditional release.
This does not fix the distinct 263/272 releases or publisher registers.
The [309/311 pair setup](ACTOR_DISPATCHER.md#reset-the-speed-tween-before-the-radius-tween-in-309311)
initializes and resets the speed tween before the radius tween, just as
its nonpositive-duration exit clears speed before radius. The second
reset still precedes both motion recomposition and world-position update.
The corrected arm retains its previous extent; equal length alone would
not have detected the reversed destinations of the two reset calls.
The shared [world-position provider](ACTOR_POSITION.md#match-the-complete-world-position-owner)
now matches all 306 bytes in its cold primary graph. The final local
subtraction shares an offset-vector reference; paired with the reordered
Y/Z additions, this restores x87 load and store scheduling without
changing bounds or quantization. The [polar recomposition provider](ACTOR_MOTION.md#match-recomposition-through-a-shared-polar-center)
uses the analogous shared center reference and matches its whole 202-byte
primary contribution. Its Z calculation still adds double positive zero;
signed zero in the source center survives. Other callers can still choose
a different private register assignment for the same source.

For the [actor creator](ACTOR_CONSTRUCTION.md#restore-the-creators-in-body-timer-assignment),
frame 2 belongs to an in-body timer assignment. Keep the actual out-of-line
`SetStageTimer` for callers such as the animation event path, but use the
inline assignment in the creator to recover both native constant fields
instead of a call. The flag25 update's native load/XOR is separated from
its mask/final XOR by the independent +234h store. The selected
dispatcher-context body preserves that sequence;
its remaining byte differences all encode the two reversed constant
registers. The separate primary creator still fails strict linkage layout.
Neither observation accepts the creator or dispatcher. Their related
[script-viewer Update caller](SCRIPT_VIEWER_UPDATE.md) is now exact:
its cold actual-factory recipe matches the whole 1,228-byte owner and
all 78 fields, including the spawn call to the sourced stack/RET8 creator.
The older update graph without that provider remains nonexact. Adding the
genuine viewer, ending controller or runtime-session caller separately to
the dispatcher context does not change the creator's remaining 14
differences.

## Interpreter math argument slots

In the [generic script interpreter](SCRIPT_INTERPRETER.md#outgoing-math-slots),
81 reads and places the magnitude before the angle-read/normalize chain;
89 places current before reading target. The observed outgoing float
slots replace extra local spills on VC9 i386. Typed-pop examples distinguish
the read order. In 86 the native float inputs widen to doubles only after
rounding; the selected build recovers the X round and X-first square,
while Y's intermediate still folds. Both selected complete owners are
nonexact. Distinct target calls missing from the current graph cannot be
credited through a shared destination store or matching opcode interval.

## Record position tween and live redispatch

[Control 2000000h](SESSION_ACTOR_RECORD_TICK.md#control-2000000h-position-tween)
uses two independent clocks: the vector tween advances before calculating
the XY displacement, then the worker advances the timed slot. Reaching the
slot's deadline takes a different path: restore all three saved position
components and the saved speed, keep the live heading, rebuild XY velocity,
and return one so the tick re-enters its decoder. The compiler preserves
the native EAX worker boundary in both selected graphs; the remaining
aggregate return copy and frame layout prevent exact acceptance.

The related [record cleanup](ACTOR_INSTRUCTION_UI.md#session-actor-record-cleanup-chain)
does not call the generic animation factory out of line in the original.
Its native inline path uses a layer-23 relative offset, ordinary BindScript
and primary-back publication. The selected specialization restores every
linked field role in both the cleanup and tick contexts. It does not accept
the differing register saves, local branches or whole contribution.

## Timed record decoder switch and polar tail

The [control decoder](SESSION_ACTOR_EMISSION.md#decoder-in-the-actual-tick-context)
takes the skip sentinel out of the main switch. That changes VC9's compare
tree and restores the required out-of-line timer calls. Preparing the two
polar calls with matching argument lifetimes recovers the backward edge
from 20000000h into the angle store before control 4's shared polar call.
This is a compiler-generated edge, unlike the rejected dispatcher 260
trial that moved the common code to the later arm.

The native descriptor operands in both sprite rebind arms are indexed
DIR32 fields even though their effective addresses also depend on a
register. The low-range opcode byte map is distinct from its jump table.
Both must remain in the complete manifest; the prior inventory omitted
those seven fields. The 100h bounce command uses a shared timed-control
layout, but its duration field is an elapsed count, its limit is the
requested bounce limit, and its count field is the wall mask. The 2000000h
command copies the external control point twice as raw bytes. Aggregate
assignment consolidated the native six absolute loads into three in the
decoder; two explicit copies plus the native-frame profile recover all six.

[Control 20h](SESSION_ACTOR_RECORD_TICK.md#control-20h-timed-retargeting) uses
its timer's fractional frame to decelerate **velocity**, not to overwrite
stored speed. Reset takes a live reference angle and restores the configured
speed. The final retarget still writes polar velocity and resets the timer
before clearing the active bit, but leaves that reset timer unadvanced.

The [rectangle classifier](SESSION_ACTOR_RECORD_TICK.md#axis-aligned-contact)
uses strict separation, so touching edges and unordered comparisons on an
axis do not reject it. Its typed edge object and direct half-extent
expressions preserve the native four rounding stores and remove the
alignment frame produced by separate double temporaries. This is distinct
from the circular and rotated contact predicates.

The [ending startup](SECONDARY_ENDING_SPAWN.md) illustrates two independent
LTCG effects: the genuine outer update restores the callee's private
ESI/EAX and frame, but shared whole-program access to the session host lets
VC9 remove an otherwise native stack-argument load. Normal-COFF compilation
of the ordinary stdcall refresh provider recovers that field in each real
caller without declaring a fake private convention.

- [Independent replay input held-frame query](REPLAY_INPUT_HELD_FRAMES.md):
  native input mask selects a live held-frame word or sentinel 999.
- [Replay preparation conditional stage reload](REPLAY_SESSION_PREPARATION.md#restore-conditional-playback-stage-reload):
  completion at stage 3 causes a second live index read; other stages reuse
  the captured index for the frame cursor.

The independently emitted [replay input chunk deleting owner](REPLAY_INPUT_CHUNK_DELETION.md)
at 0043CC90 uses the actual intrusive-link destructor and CRT operator delete;
64/64 bytes and its sole native linked field match cold.

The independent [replay USER header initializer](REPLAY_USER_BLOCK.md)
0043C910 is a complete 7-byte exact owner; it only writes the signature,
preserving length, type and reserved bytes.

The [replay slot writer checkpoint](REPLAY_MENU_SLOT_SAVE.md#typed-user-extent-and-per-chunk-copy-checkpoint)
uses the typed USER trailer prefix and preserves each captured chunk across
its copy/cursor increment. Its resumed diagnostic owner is 1856/1856,
93/93 bound fields and 1286 normalized differences (previously 1390);
11 real CRT cases pass. Uninterrupted cold validation remains open.

- Independent replay timestamp conversion 0043C900: ordinary `_localtime64`
  wrapper retains its native EAX pointer/return, cold 10/10 and one bound
  call field with zero differences. See [REPLAY_LOCAL_TIME.md](REPLAY_LOCAL_TIME.md).

- Independent replay timestamp owners 0043C9A0 and 0043BBE0: native
  `_time64` forwarding and captured replay payload timestamp/variant
  publication, cold 10/10 and 44/44 with four bound fields total. See
  [REPLAY_TIMESTAMP.md](REPLAY_TIMESTAMP.md).


- Replay writer 0043BC10: normal COFF caller retains the native external
  fastcall (ECX filename, EDX name, stack finish, RET4), unlike the all-LTCG
  independent caller's RET8 and actual title caller's constant-finish
  specialization. Incremental diagnostic 1856/1856, all 93 fields, 1276
  differences; the frame and code layout remain nonexact. See
  [REPLAY_MENU_SLOT_SAVE.md](REPLAY_MENU_SLOT_SAVE.md).

- Independent score workspace cleanup 0043D020/0043D0B0/0043D100:
  typed buffer release, global destruction and deleting owner are cold
  exact 45/45, 76/76 and 56/56 through actual CRT free/delete; all ten
  linked fields agree. See [SCORE_RECORDING_CLEANUP.md](SCORE_RECORDING_CLEANUP.md).

- Replay writer 0043BC10: early first/last-stage initialization restores
  the native 11Ch frame and first eleven linked offsets. Typed disk USER
  offset and captured stage copy verified by 15 CRT cases. Incremental
  diagnostic 1880/1856, all93 roles, 1216 differences; later offsets regress,
  nonexact. See [REPLAY_MENU_SLOT_SAVE.md](REPLAY_MENU_SLOT_SAVE.md).

- Independent replay presentation 0043AE40 and 0043BAE0: typed live rate
  query and direct replay update interval, cold exact 9/9 and 53/53,
  all three linked fields. Unlike the registered auxiliary callback,
  the interval owner has no runtime flags gate. See
  [REPLAY_INDEPENDENT_PRESENTATION.md](REPLAY_INDEPENDENT_PRESENTATION.md).

- Script interpreter 00467170: the timed jump payload contains a signed
  relative displacement and signed script time. Snapshot the instruction
  for the time gate and dispatch, but use the live cursor to advance after
  a host callback. This recovers opcode 12's direct pointer store and jump
  to the time check. Cold comparison retains all 198 roles, the 90 selector
  bytes and the 120h frame; the whole owner still fails exact comparison.
  See [SCRIPT_INTERPRETER.md](SCRIPT_INTERPRETER.md#snapshot-the-dispatch-cursor-at-each-time-check).

- Independent replay lifetime 0043AE50/0043B6D0: actual inline constructor
  emitted as a 45-byte primary owner under /Ob0; deleting entry retains
  /Ob1 /EHs, actual destructor and scalar deletion, cold 18/18. Both
  strict exact with all six linked fields. The placement-new wrapper
  itself is not the selected native constructor. See
  [REPLAY_SESSION_INDEPENDENT_LIFETIME.md](REPLAY_SESSION_INDEPENDENT_LIFETIME.md).

- Independent animation VM offset setters 0043E340 and 0043E350: actual
  Y/X float lane stores at +434h/+430h with no flag updates, cold exact
  13/13 each. The real CRT full-storage fixture passes 90 cases.
  See [SCENE_ANIMATION_OFFSET_CONTROLS.md](SCENE_ANIMATION_OFFSET_CONTROLS.md).

- Replay reader 0043C350 closes cold at 441/441 with all 18 linked fields:
  capture the allocation length and returned pointer, then independently
  capture packed size once for each cipher call. This resolves the six
  residual register differences without changing its live decode/cleanup
  protocol. The 14-case real CRT reader fixture passes; the larger
  integration fixture was interrupted. See [REPLAY_MENU_SLOT_READ.md](REPLAY_MENU_SLOT_READ.md).

- Score workspace reader 0043D140: explicit decoder input and chunk
  extent captures restore native prefix scheduling, complete diagnostic
  388/405, eight fields, 274 differences (prior 286). Ten real CRT
  reader cases with actual checksum pass. Nonexact; see
  [SCORE_RECORDING_WORKSPACE.md](SCORE_RECORDING_WORKSPACE.md).

- Independent session settings owners 00423150–0042321B: ten typed
  operations, three strict cold exact (15-byte signed power clamp,
  25-byte scaled value setter and 12-byte transition reset). Seven direct
  setters have one receiver/value register byte mismatch apiece.
  Real CRT full-storage fixture passes 113 cases. See
  [SESSION_SETTINGS_CONTROLS.md](SESSION_SETTINGS_CONTROLS.md).

- Session settings scalar setters: the seven prior one-byte ABI
  differences close using ordinary members of the established settings
  view, with unchanged storage layout and compiler profile. All ten
  owners now cold exact (89 bytes) and 113 CRT cases pass. The wrappers
  are not additional native matches.

- Replay writer 0043BC10: the native packed-length capture after freeing
  the uncompressed allocation stays live through both cipher calls, the
  packed header store and compressed file write. An output-word replacement
  fixture fails the former source and passes the explicit capture.
  All 16 writer CRT cases and six actual-file codec round trips pass;
  the complete diagnostic remains 1880/1856, 93/93 fields and 1216
  differences. No exact credit. See [REPLAY_MENU_SLOT_SAVE.md](REPLAY_MENU_SLOT_SAVE.md).

- Independent runtime session start queries 004230C0/00423220/00423230:
  mode and newSession word/zero predicate, cold exact 4/4, 6/6, 12/12
  with both real global field bindings. Real CRT 13 input patterns
  preserve all storage. See [RUNTIME_SESSION_START_QUERIES.md](RUNTIME_SESSION_START_QUERIES.md).

- Independent session resource flags at settings +A0h: 004230E0,
  00423100/20/40/60 cold exact (84 bytes). Unsigned one-bit member
  assignments recover native ABI and XOR-memory sequence for bits 3/1;
  all 242 CRT input/flag combinations preserve unrelated storage.
  See [SESSION_RESOURCE_FLAG_CONTROLS.md](SESSION_RESOURCE_FLAG_CONTROLS.md).

- Stage destruction 00402CC0 closes strict cold 603/603 with all 47
  linked fields. Explicitly capture the document before destruction and
  reload the same slot for scalar deallocation. This natural C++ change
  removes the four residual register differences, including generated
  member cleanup register allocation. Actual CRT Stage lifecycle fixture
  passes. See [STAGE_LIFECYCLE.md](STAGE_LIFECYCLE.md).

- Menu selection independent controls 0040F7C0/7D0/7E0/7F0/800/840:
  six strict cold exact owners (68 bytes), two actual MoveMenuSelection
  call bindings. Member count assignment recovers native ABI; defaults
  preserve saved state and previous selection. All 40 CRT cases pass.
  See [MENU_SELECTION_CONTROLS.md](MENU_SELECTION_CONTROLS.md).

- Stage initializer 00402A40 closes cold at 630/630, all 21 linked
  fields. Retaining an ordinary dynamic update-chain registration
  consumer in the small lifecycle graph restores the genuine priority
  argument and five-byte EBX load. No owned source or compiler options
  changed; use its separate selected registration graph.
  See [STAGE_LIFECYCLE.md](STAGE_LIFECYCLE.md).

- Stage loader 004044F0 closes cold at 297/297, all 11 fields:
  explicitly capture allocation size, returned working buffer, live
  copy size/source, post-acquisition header and signed VM count.
  All 17 former register-byte differences disappear; affected actual
  CRT Stage lifecycle fixture passes. See [STAGE_LIFECYCLE.md](STAGE_LIFECYCLE.md).

- Independent VM appearance controls 00402330/40/50/60 cold exact
  7/7, 7/7, 7/7 and 24/24 bytes. Ordinary member alpha/color writes,
  sprite getter, and dimension/flag publication. The real CRT fixture
  preserves complete VM storage/guards across 387 cases.
  See [SCENE_ANIMATION_APPEARANCE_CONTROLS.md](SCENE_ANIMATION_APPEARANCE_CONTROLS.md).

- Independent Stage lifecycle 00402FE0/00403000/00403EF0:
  cold exact 18/18, 18/18, 17/17, all five actual destructor/delete/loader
  bindings. Real CRT Stage fixture adds five lifetime/load cases.
  See [STAGE_SCENE_INDEPENDENT_LIFETIME.md](STAGE_SCENE_INDEPENDENT_LIFETIME.md).

- Scene VM dispatcher 0045C900: scope rounded geometry separately for
  rectangular/radial primitive families and capture the reloaded parent
  for scale/rotation. Complete retained-provider diagnostic 1264/1264,
  57/57 roles, 425 to 415 differences; external offset deviation 8.
  Six added world-state reselect/captured-geometry cases pass with the
  actual CRT fixture. Nonexact. See [SCENE_VM_DRAWING.md](SCENE_VM_DRAWING.md).

- Independent sound-test menu deleting entries 0043D830/0043D850:
  both 18/18 strict cold exact with actual destructor and scalar
  delete fields. Distinct original-pointer return and guarded void
  deletion; six real CRT lifetime cases under both lock modes pass.
  See [SOUND_TEST_MENU_INDEPENDENT_LIFETIME.md](SOUND_TEST_MENU_INDEPENDENT_LIFETIME.md).

- Independent actor popup lifetime 0043DAF0/0043DB30/0043DDD0:
  cold exact 58/7/18 bytes. Parent matches with the actual VM
  constructor compiled as normal COFF; actual implicit slot
  constructor and deleting entry match the small lifetime graph.
  Nine additional guarded/lock-mode CRT cases pass.
  See [ACTOR_POPUP_INDEPENDENT_LIFETIME.md](ACTOR_POPUP_INDEPENDENT_LIFETIME.md).

- Independent scene VM geometry 00402380/00402480/004024D0: cold
  exact 13/52/8 bytes using existing document sprite, matrix identity
  and pair-width tween duration contracts. Three guard patterns and
  seven sprite indexes pass real CRT storage preservation tests. See
  [SCENE_VM_INDEPENDENT_GEOMETRY.md](SCENE_VM_INDEPENDENT_GEOMETRY.md).

- Main runtime 0044F560: recover the low option snapshot, fullscreen
  post-window-rect reload and four presentation-field publications.
  Complete retained-provider diagnostic 2128 to 2115/2117,
  2007 to 1973 differences, 204 candidate fields/202 role-bound.
  Actual reset helpers pass 128 real CRT parameter/guard examples.
  Nonexact; selected cold receipt verifies and reproduces the diagnostic.
  See [RUNTIME_MAIN_LOOP.md](RUNTIME_MAIN_LOOP.md).

- Independent frame clock/power owners 00450020 and 004509C0:
  cold exact 62-byte linked-PE and 124-byte normal-COFF contributions,
  all 5/11 fields. Non-LTCG clock recipe restores native unaligned
  frame; eleven real CRT cases with explicit API observers pass.
  See [FRAME_CLOCK_INDEPENDENT.md](FRAME_CLOCK_INDEPENDENT.md).

## Link-graph shape and the x87 fast model

Two effects dominate large frontier owners and are cheap to test before
rewriting source:

- A native `fld dword` of a float literal followed by `fcom/fcomp` against
  memory means the function was compiled with the fast model. The precise model
  loads a `qword` literal after the operand. `#pragma float_control` selects the
  model per region, so vector temporaries can stay precise in the same file.
- A function that is the only caller of a real callee in the reduced graph gets
  that callee's arguments folded away. Link the callee owner and, where the
  shipping program passes varying values, call it from the unit's context probe
  with values loaded from memory.

## Inlined lookup helpers: check the early return first

A candidate with the native instruction count but a much larger size usually
repeats one badly shaped inline helper. Native `jne; xor eax,eax; jmp` before a
list walk means `if (!id) return 0;`. Writing `if (id) { walks } return 0;`
produces `je` and duplicated found-node exits at every call site. Apply the same
check to other registry and relation walks before tuning callers.

Two related shapes: when a related-node walk is used only for one field, the
native helper returns that field (no second null test after the found exit);
and a flags update through a reference (`unsigned int &f = vm->flags.value`)
emits `add reg,off; or [reg],imm` and keeps the constant out of a register.
Also check whether a normal (non-LTCG) support object references a callee: it
pins that callee to the standard convention in the whole graph.

## Title pages: member access, row clamp and real callees

The history and music room pages moved much closer once these were applied:

- Read selection members through the scene. A local `MenuSelectionView &`
  turns into a kept pointer; without it the native code stores a constant
  count and reloads it for the clamp.
- Selecting a row is an inline clamp: with a nonzero count, a value at or
  past the count becomes `count - 1`, otherwise it passes the nonnegative
  mask of `SelectMenuItem`; a zero count stores the value unchanged.
- `const AnimationVmId id = file->CreateVmId(...)` followed by `id.value`
  reads the result from the stack temporary, as the native owners do.
- Link every callee that has a source owner. A link-anchor stub lets LTCG
  fold or drop arguments (`position`, event numbers, `font`) that the real
  program keeps variable. The linker map lists these symbols under
  `link-anchors.obj`.
- An `and esp,-8` prologue with a larger frame pointed to a `double` local
  holding the list row origin.

## Title pages: input predicates, globals, remainders and factory results

- A menu test written as `pressed & m || repeat & m` inside a small inline
  predicate emits `mov al,m; test byte ptr [pressed],al`. Writing the two
  tests at the call site emits the immediate form.
- The full program takes the address of runtime globals, so it reloads them
  after calls through pointers. A probe case that returns such an address
  restores that. It can also move the page argument into a custom register, so
  check the prologue after adding one.
- `x % c` read straight through a pointer or member divides with `idiv`. A
  value copied into a local first uses the magic multiply, and so does a
  compound `g %= c`.
- An inline helper that returns a lookup result by value, then passes that
  local on, shares the return temporary with the outgoing argument slot and
  removes the extra frame slot.
- A file factory's register convention needs its own callees linked
  (allocation, script binding and publication) together with one caller that
  passes independent arguments.
- Lists numbered from one are written with the number as the loop counter and
  `number - 1` as the index.

## Argument load order exposes the source parameter order

When an LTCG callee takes its arguments in registers, the callers load them in
reverse of the source parameter list. `SelectMenuItem` receives the value in
ECX and the selection in EDX, yet every caller loads ECX first: the source
order is `(selection, value)` and the registers are a private LTCG assignment,
not `__fastcall`. Fixing the declaration made the caller sequences and the
callee body match together. Check this before declaring `__fastcall` from a
callee body alone.

The rule is not settled for this callee. None of its 13 native call sites
reads `ECX` or `EDX` after the call, and the delayed difficulty path keeps its
value in `EDI` across it, which is what a normal-COFF `__fastcall` provider
produces. Three sites (`004466FA` and `00448293` among them) also load `EDX`
first. A controlled swap to that form changes the affected caller sizes by at
most four bytes, gains the `EDI` home and loses the load order at other sites,
so the `__stdcall` declaration is kept.

## Link-graph composition, alignment and accessor shapes, 2026-12-23

Observed while working on the state updater `00413840` and the session host
`0041E020`. Check these before rewriting a large owner.

- An unrelated support source can change a callee's private convention. When a
  caller's argument registers disagree with the target, bisect the support list
  instead of editing the source. See
  [the state updater](ACTOR_STATE_UPDATE.md#alignment-tween-output-register-and-branch-layout-2026-12-23).
- A native `and esp,-8` that the candidate lacks can come from LTCG lifting the
  alignment into a sole probe caller. A probe case that returns the owner
  address makes it align itself. A `double` that stays only on the x87 stack
  across branches also produces the aligned frame.
- A native test that repeats a flag test on a register without jump threading
  can come from an inline accessor returning the flag. A local holding the
  same expression is threaded.
- A held `unsigned char *` to vertex color made strength reduction walk the
  channels. An inline accessor kept the vertex pointer and recovered eight
  frame bytes.
- A return type with a user-declared special member is read in place; a POD
  return is copied to a second temporary first.
- VC9 chose the operand order of a commutative x87 addition independently of
  the source order in several variants; swapping which object is the first
  inline argument changed only one component.

## Register allocation carries across switch cases, 2026-12-23

VC9 c2 picks scratch registers for a block according to how many temporaries
were allocated earlier in the same function. An earlier switch case can emit
exactly the native bytes and still shift every later register choice, because
its IL used one temporary more or fewer. In the replay menu handler a by-value
struct local (`AnimationVmId id = fields.menuId;` then passing `id`) did that;
passing the member directly matched.

The visible symptom was far away: `cmp mem, ecx; lea eax, mem` instead of the
native `lea eax, mem; mov ecx, score; cmp ecx, [eax]`. The address is folded
back into the compare only when its components survive the score load, which
depends on the registers they were given. When a late block differs only in
register rotation or in this kind of folding, perturb an *earlier* case first.
A quick probe is any real extra assignment there; if the late block moves, the
original differs in temporary count somewhere above it.

The same counter orders `[base+index]` in inline `strcpy` loops. To measure the
gap, insert `k` dead assignments in an early case and binary-search the `k` that
flips the late block (the replay menu modes 20-26 needed 36). Then add natural
inline forms and watch the threshold fall. Calls that return a value or bind an
argument count; a helper nested inside another inline may add nothing. Keep only
forms that leave every other byte alone, and never keep the dead statements.
Helpers that change bytes are wrong forms, not progress.

## Inline callees and early returns, 2026-12-23

An out-of-line `inline`, in-class or template function is a COMDAT, and VC9
callers do not rely on which registers it preserves. `SelectMenuItem` at
`0040F790` never writes ECX, yet native callers hold a live value in EDI or
ESI and copy it into ECX for the call. A plain function in any translation
unit makes the candidate keep the value in ECX instead. Defining the same body
as a member in the header, with `__declspec(noinline)` where the compiler would
otherwise expand it, leaves the 33 callee bytes unchanged and gives the native
caller allocation. Expect the same for other small shared helpers.

A switch arm containing `return` (even `return 1` like the common exit) keeps
VC9 from moving the `EBX`/`ESI`/`EDI` pushes past the range check. Replace such
returns with `break` or a jump to the single trailing return.

Hand-merged tails change allocation too. A `goto` or a shared selector variable
that replaces repeated switch arms removes references before register
assignment. On the title main page that let c2 keep a byte constant in BL and
spill the object pointer. Write each arm out and let the compiler merge the
tails; identical final size is the sign that it did. Dead statements used as a
ruler must be checked in the disassembly: assignments to a global whose address
is taken are emitted, and an unused local has no effect at all.

## Volatile slots, ID views and clock copies, 2026-12-24

Measured while closing the session host update `0041E020`.

- A `volatile` access added to force a reload can also cost a stack slot: the
  frame grew from 8 to 16 bytes. A target reload is often explained by a helper
  which receives the loaded pointer while another value occupies the register.
- Constructing a one-word ID class as a by-value argument and passing a
  `const Id &` view of the stored word number temporaries differently; this
  moved registers far away from the construction.
- `previous = current; int value = previous;` and
  `int value = current; previous = value;` emit the same integer code but can
  flip the operand order of a later `*scale + fraction` through a register base.
- Which of two loads follows a null test can show that a local was declared
  inside the guarded block rather than before the condition.

## Static objects make globals aliasable, 2026-12-24

A native loop which re-reads a global field after every pointer store means the
global's address escapes somewhere in the program. For the text workspace it is
the constructor of the static object (`0044D570`, which returns `this`). A
candidate link graph without that constructor hoists the field and may replace
the loop with `rep stos`. Look for a tiny unreferenced function which stores
the initial fields and returns the object's address.

Two related observations from the same owners:

- A constructed `RECT` subclass reserves two more stack slots than a brace
  initialised `RECT`, without changing the instructions.
- Giving a structure a destructor turns every by-value copy of it, including
  test snapshots, into an owner of its resources.

## Aligned math wrappers compiled with /GL change conventions, 2026-12-24

A translation unit holding a `__declspec(align(8))` local which is compiled
with `/GL` changes private register conventions in unrelated functions of the
same link. `CameraMath.cpp` or `SecondaryScriptMath.cpp` alone is enough: the
event signal `00461970` then takes its event on the stack (`RET 8`) instead of
BX, the sprite text adapter and the outlined renderer also change, and every
caller drifts. Listing those two files in the unit's `normal_support_sources`
(plain COFF, as the script math units are already built) restores the native
conventions. The target wrappers keep their `and esp,-8` frames either way.

Check this first for any large owner whose link includes these files. On
2026-12-24 `execute-secondary-actor-instruction` compiled
`SecondaryScriptMath.cpp` and `LaserLineInitialization.cpp` with `/GL`, and
`execute-animation-vm` compiled `SecondaryScriptMath.cpp` and
`CameraMath.cpp` with `/GL`; neither had been re-measured with the change.

## Parameter declaration order chooses LTCG registers, 2026-12-24

For a private convention VC9 does not simply take the first parameters as
register parameters. Moving `text` and `font` to the end of
`RenderSpriteText`, and ordering the outlined renderer `(x, text, font, ...)`,
moved them into the native registers without changing any body. When a callee
takes the right values in the wrong registers, try the declaration order before
changing the body.

Formatter buffers of 132 bytes (not 128) explain the `460760`/`460800` frames.

## Source forms from 2026-12-25

- Write consecutive array elements through a running pointer (`p->x = ...; ++p;`)
  when the original advances one register between them. `T &left = a[i * 2]`
  references fold into one base with fixed offsets (ribbon effect `469530`).
- A by-value float parameter is copied to a temporary; `const float &` restores
  a direct memory compare (ending controller factor).
- `idiv` by a register holding a constant means the divisor was a non-const
  local, for example `int unit = 10;`.
- The load order of a commutative float add followed how the array base was
  formed; a local `const AnimationQuadUv *corners` flipped it.

## Stage culling bounds, 2026-12-25

For `403F10`, repeating the bound expressions inside the corner initializer and
removing the probe's direct call give the native `1F4h` frame without stack
alignment (342 of 429 aligned, previously 219). `CameraMath.cpp` also has to be
plain COFF. The owner is still not exact. The only ledger unit linking
`StageSceneCulling.cpp`, `begin-primary-stage-scene-transition`, replays.

## Only the recipe named in the ledger row is accepted evidence

`match-units.toml` keeps several recipes for one address. A failing recipe that
no `matches.csv` row names is not a broken exact unit:
`draw-stage-scene-overlay-integrated`, `begin-retained-stage-scene-transition`
and `update-secondary-scripts` fail on unchanged source while the ledger's
`draw-stage-scene-overlay`, `begin-retained-stage-scene-transition-inline` and
`update-secondary-scripts-actor-context` are the accepted recipes. Select
replays from the `unit` column of `matches.csv`.

## Missing tail copies can be a register-rotation problem, 2026-12-25

The retained animation interpreter was 272 bytes short although no statement
was missing: cross-jumping merged switch arms that the target keeps apart. The
candidate loaded every argument into EAX, so the arms were byte-identical; the
target rotates ECX/EDX/EAX. Passing the stored word to the animation services
through a `const AnimationVmId &` view, not as a constructed temporary, restored
the rotation and most of the separate arms (4,196 to 4,436 bytes before other
changes). The same arms also showed that the target reloads `g_RenderBatch` for
each lookup rather than caching it in the layout helper. When a candidate is
much smaller, compare per-case sizes and look for a `jmp` into a sibling arm
before looking for missing source.

## A wrong private register usually means a small link graph, 2026-12-25

The actor record update callback differed in three bytes because LTCG passed
the pool owner in EDI. The target uses ESI. No source change was needed:
linking the unit with the support list of the largest related unit
(`tick-session-actor-record`) made it exact, and took the pool pass from
256/265 to 265/265 bytes. Before editing the source of a small inexact owner,
relink it with the biggest recipe that shares its callees.
