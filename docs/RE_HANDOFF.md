# TH12 shared-core handoff

The original Japanese TH12 **1.00b** now has independently
accepted VC9 normal-COFF and linked `/GL` owners. Read generated [PROGRESS.md](PROGRESS.md) for
counts and [BORROWED_CORE.md](BORROWED_CORE.md) for scope, target bindings,
boundary evidence and source-reference provenance. The linked group is covered
in [LINKED_SHARED_CORE.md](LINKED_SHARED_CORE.md), with stage owners in
[STAGE_TWEENS.md](STAGE_TWEENS.md), music in [MUSIC_AUDIO.md](MUSIC_AUDIO.md),
text/timing in [TEXT_CLOCK.md](TEXT_CLOCK.md), and rendering in
[RENDER_DEVICE.md](RENDER_DEVICE.md), with animation math in
[ANIMATION_MATH.md](ANIMATION_MATH.md), and sound dispatch in
[SOUND_DISPATCH.md](SOUND_DISPATCH.md), and Pbg sessions/files in
[PBG_SUPPORT.md](PBG_SUPPORT.md), with script helpers in
[SCRIPT_SUPPORT.md](SCRIPT_SUPPORT.md), and animation drawing in
[ANIMATION_DRAWING.md](ANIMATION_DRAWING.md).

Keyboard polling and repeat state, angle helpers, disk readability, replay and
menu primitives, score insertion and Pbg file/memory streams are maintained.
The linked lane adds runtime/random/log/window and chain helpers, compression
tree operations, and the archive/resource loading path.
Generic-support origins remain indeterminate. Whole-product build, dual-runtime
validation and portability remain open.

## Resume

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/ghidra.py check
scripts/repo-python scripts/ghidra.py query .analysis/functions.txt list_functions 0 30 ""
# Example affected exact replay; select only the units being changed.
scripts/repo-python scripts/replay-exact-units.py \
  --unit poll-keyboard-input --unit input-repeat-state
```

## Current frontier

`seek-stage-script-marker`, `0x004055D0..0x00405640`, is complete semantic source
and a reviewed boundary, but remains nonexact. Its native marker is in EDX;
normal-COFF one-argument C++ produces 117 bytes instead of 113. Recover the
original LTCG context without adding an artificial unused argument. The caller
is the large secondary script dispatcher at `0x004154D0`, including the call at
`0x00419597`.

Other concrete reuse leads remain in private `.analysis/borrow/coff-leads.json`.
Ambiguous callbacks, viewport tests and singleton deletes were not promoted
merely because their byte shapes match. Inspect callers and physical owners
before importing them. The existing graph metrics live in
`.analysis/architecture/`. The linked survey found further substantial animation,
stage-tween, archive/resource, audio and rendering candidates; the retained lead
list is `.analysis/borrow-linked/leads.json`. A lead is not an accepted owner.

The animation chunk/document/texture group is now accepted; see
[ANIMATION_RESOURCES.md](ANIMATION_RESOURCES.md). Its TH12 file-texture path uses
D3DXCreateTexture in the resize branch and reports a failed surface copy before
continuing cleanup. Natural producer graphs also recover the private document
and sprite calling conventions.

The vector step, fog arithmetic/factors, timer setter and full easing owner are
now accepted; see [STAGE_TWEENS.md](STAGE_TWEENS.md). The 764-byte easing boundary
includes its 16-entry inline table, repairing the initial seven-byte inventory.
`step-stage-fog-tween` remains a 794-byte candidate for a 737-byte target;
`advance-stage-timer` has the correct 83-byte size but twelve byte differences.
Their natural C++ source, complete manifests and diagnostic context are retained.
The native fog call at `004052BB` returns its stack aggregate buffer through EAX;
recover that real caller/inlining context. TH11 `StageTimerExact.cpp` uses naked
assembly and must not be copied here. Further audio/rendering leads remain.
The music buffer lifecycle, decoder positioning and queue entry are covered in
[MUSIC_AUDIO.md](MUSIC_AUDIO.md). TH12 manager fields differ from TH11: enabled
+10, effects +20, records +1984, commands +1FEC, filenames +416C. Track lookup,
prepared file start, prepared cleanup and the WINAPI worker are now accepted;
see [SOUND_DISPATCH.md](SOUND_DISPATCH.md). Controller/event cells are manager
members +526C/+5270, rather than independent C++ storage. All sixteen affected
historical music/audio owners passed cold comparison after this change.

The dispatcher boundary is repaired to 1292 bytes, including its eight-entry
inline table at `0045448C..004544AB`; the natural producer is still 1408 bytes.
The 200-byte effect helper uses the actual 24-byte records but schedules the
volume test before the pan store and remains nonexact. Full native manifests,
reviewed source and current compiler context are retained. Prepared load/start
and device factories remain uncredited graph bodies. Stream refill/read/update
and constructors now have independent owner/source review; see
[MUSIC_PLAYBACK.md](MUSIC_PLAYBACK.md).

The text workspace and frame clock are covered in [TEXT_CLOCK.md](TEXT_CLOCK.md).
The 396-byte text creator includes three internal alignment bytes. Preserve its
physical -65 DIB height/logical 64 height and the native clock fallback arithmetic.
Camera application, tangent, viewport reset, back-buffer priming, runtime surface
release, fog disable and full batch flush are accepted; see
[RENDER_DEVICE.md](RENDER_DEVICE.md). TH12's batch queue fields are +4B56A0 and
+8356A4/+8356A8, with a new global stage-operation cache at +4B5647. The shared
camera-vector header passed cold replay for all affected stage owners. Remaining
rendering leads include ASCII overlay and rotated animation drawing. Avoid importing
large producer graphs before examining actual TH12 dependencies.

The scalar-float animation step, scalar timer reset, four type-specific factors
and four random wrappers are accepted; see [ANIMATION_MATH.md](ANIMATION_MATH.md).
The full integer-vector step at `004589E0` remains 768 bytes with 21 differences;
integer scalar `00458CF0` is 324 candidate / 332 target bytes; float pair `00458E40`
is 677 / 673. Their natural source, complete reviewed boundaries, manifests and
instruction diffs remain available. The four factor roles are distinguished by
their real step callers; a byte-similar stage/secondary helper is a different
physical owner.

Document load/destruction, slot free/update and VM invalidation now have
independent owner/source review; see [ANIMATION_LIFECYCLE.md](ANIMATION_LIFECYCLE.md).
Destroy/slot-free/slot-update/VM-mark pass complete canonical comparison. Load
is 450 versus 454 bytes; acquisition is 128 versus 124 after exposing its actual
RET-only variadic trace callee. Recover real caller/register/loop context rather
than forcing a private ABI. TH12 allocates 138h-byte documents, frees extra storage
at +134 and uses renderer slots +4B50C0. Invalidation follows lists +8856B8/+8856C0 and sets VM flag
10000000h, rather than TH11's 04000000h. Transparent-pixel processing now has
independent source/boundary review; see [ANIMATION_PIXELS.md](ANIMATION_PIXELS.md).
TH12 adds A8R3G3B2, and the repaired 1866-byte owner includes both switch tables.
Four neighbor accumulators are exact. The equal-size main producer still moves
local case targets and uses a 40h rather than 44h frame; do not relax that guard.
Other probe-only bodies still need independent owners. Byte transforms and
decompression are now independently exact; see [ARCHIVE_CODECS.md](ARCHIVE_CODECS.md).

File-loaded texture creation, whole-surface upload and region upload now have
reviewed source; see [ANIMATION_TEXTURE_LOADING.md](ANIMATION_TEXTURE_LOADING.md).
The 237-byte file loader at 0045F550 was an initial inventory gap and contains a
fourth transparent-pixel call at 0045F610. Preserve dynamic resource modes in the
producer: a sole constant-mode caller specializes away a native loader argument.
TH12 clears texture flag bit zero on both uploads; the TH10 source does not.
Whole upload is complete 252-byte exact with all eight fields. File loading
is 237/237 with six frame/cookie/argument offsets differing; region upload is
319/319 with 33 stack-layout differences. The natural typed embedded-header
accessor restores the whole uploader's LEA/indexed calculation.

Pbg session construction/destruction/release, archive size lookup, disk path
resolution and low-level Open are accepted; see [PBG_SUPPORT.md](PBG_SUPPORT.md).
The 20-element session array uses real vector lifecycle callbacks. File Open
retains its standard vtable-call ABI and the post-selection mode-byte recheck.
Session opening and the full THA1 directory chain now have reviewed source;
see [PBG_DIRECTORY.md](PBG_DIRECTORY.md). File opening/path duplication/entry
construction are exact. Reload stream +C across virtual calls; do not restore
the borrowed cached-stream or zero-header behavior. Resource opening is 101/101
but moves its vtable field from +48 to +27; loading is 343/336 and parsing
350/363. Complete canonical guards reject those frontiers.

The two 284-byte block transforms and full 472-byte decoder now pass canonical
complete-owner comparison. Their source uses TH10's explicit cursor/bit-reader
forms under the TH12 VC9 profile. Consumption updates precede the advanced cursor
store. Decoding and replay compression share one window at 004CC550; do not
reintroduce a separate history array or reset it at decoder entry. Source-semantic
examples use a real CRT-linked VC9 i386 executable, never the address-anchor
comparison images. Private reports are in `.analysis/archive-codecs/`.

Thread lookup/stop, subroutine binary search and stack frame entry/exit are
accepted through a small independent dynamic producer; see
[SCRIPT_SUPPORT.md](SCRIPT_SUPPORT.md). Lookup includes the manager's root VM,
while stop skips it. Preserve the stack's separate frame-entry/raw-push capacity
tests. Subsequent thread and program groups refine the initial physical views;
the helpers import no unreviewed virtual implementations. The wider script
interpreter and full program loading graph remain open.

Auxiliary-thread release, embedded-main reset and typed stack pop now have
independent complete-owner acceptance; see
[SCRIPT_THREAD_LIFETIME.md](SCRIPT_THREAD_LIFETIME.md). The two real actor-update
sites call release before reset. Release leaves root links dangling, whereas
reset preserves stack contents/top/frame and difficulty. VM/manager allocation
extents are independently 1024h/103Ch; the physical header imports no virtual
implementations. Pop at 00469660 is an 83-byte initial inventory gap with no
identified entry references. Its full type-conversion behavior establishes the
role. Push remains 70/71 because the candidate folds the destination address
addition into its store; keep the complete size rejection. Five affected script
helpers passed cold regression, and bounded actual-source VC9/CRT examples pass.
Private reports are under `.analysis/script-lifecycle/`.

Integer/float reference reads and the float destination now pass complete native
comparison; see [SCRIPT_VALUES.md](SCRIPT_VALUES.md). A declaration-only virtual
interface models the four reviewed global slots without implementing game globals.
The stack RelativeAddress member preserves the receiver/address lifetimes;
float parameter access stays attached to its actual instruction cell. Underflow
preserves -1 for standalone reference reads, but the argument-index bit pattern
for argument reads. Destination -1 dispatches a pointer and never pops. Integer
argument remains 146/146 with four pop-cursor operand differences, float argument
179/175, and integer destination 48/48 with two ADD-order differences. Keep those
complete guards. All affected existing script owners passed cold replay; actual
source/CRT examples cover dispatch, conversions, pointer roles and underflow seeds.
Private evidence is under `.analysis/script-values/`.

The SCPT installer, base lifecycle, initialization/selection and virtual file-load
entry now have complete reviewed source; see [SCRIPT_PROGRAM.md](SCRIPT_PROGRAM.md).
Destruction, default extension, initialization, selection and file loading are
exact. Base construction clears all 1098h bytes, including its just-written vptr;
do not repair that native behavior. Destruction frees only the subroutine table.
Installation retains duplicate names, full-allocation shifts and ignored extension
results. LoadFile is the derived table's third virtual method, not a private
nonvirtual entry. Its real resource producer keeps dynamic modes independently.
The full 513-byte installer and 38-byte constructor retain exhaustive moved-field
rejections. Four initial inventory gaps are reviewed; adjacent tiny getters remain
uncredited. Existing affected script owners passed cold replay, with synthetic
SCPT/CRT examples passing. The remaining actor/resource lifecycle stays open.
Private reports are in `.analysis/script-program/`.

The derived extension, constructor, host startup and two-chain pause helper now
have independent source; see [SCRIPT_EXTENSION.md](SCRIPT_EXTENSION.md). Startup,
derived construction and pause are exact. The repaired 238-byte extension joins
the false 25+213 analyzer split and retains its eight owned dead/alignment bytes.
It is 238/238 with one difference: the current acquisition producer accepts its
slot in EAX rather than native ECX. Keep ordinary declarations and the full
rejection. Reload the master after acquisition; publish null before logging failure.
ECLI loads use virtual slot +8 and ignore their results. Host startup uses draw
priority 21, master program +64 and an anchor reset at +50, distinct from the
current-frame setter. Inline base/derived constructors recover startup's full
318 bytes; public constructor recipes bind to that real host primary TU. Native
master allocation/document capacity and callback implementations remain open.
Existing affected owners passed cold replay. Source examples run the maintained
parser/setup/file/program/log/chain code with explicit service fixtures; they do
not run original resources or diagnostic images. Reports are in `.analysis/script-extension/`.

Master precleanup/destruction/creation/singleton release now have independently
reviewed source; see [MASTER_LIFETIME.md](MASTER_LIFETIME.md). Allocation is 7Ch,
not TH11's 78h. Typed construction reproduces creation's complete 97 bytes and
singleton deletion's 29 bytes are exact. Precleanup remains 201/201 with fourteen
tail scheduling differences; destruction is 362/362 with two slot-address SIB
differences. No matching-size/effective-address waiver is used. Native precleanup
marks both VM lists even for null document slots, captures next before virtual
actor deletion at slot +14, clears +74/+1C and unpauses both chains. Destruction
owns all 32 program blob cells, releases animation slots 8..11 unconditionally
and clears the singleton without freeing its receiver. The factory/singleton
wrapper own final deallocation. The observed master view now includes +64 program,
+68/+6C/+70 list fields and +74/+78 tails; indexed capacity and actor/node ownership
details remain open. Base program destruction is inline and bound to its actual
destruction primary TU. Owned-source fixtures cover actors mutating next, null
VM files, COM Release, real critical sections and the complete setup/teardown
pipeline. Historical affected owners pass cold replay. Reports are in `.analysis/master-lifetime/`.

Complete rounded/unrounded geometry, submission, state/cache transitions and
buffer reset have reviewed TH12 source; see [ANIMATION_DRAWING.md](ANIMATION_DRAWING.md).
UV conversion, channel scaling, draw state and append are exact. The remaining drawing
owners retain full manifests and specific compiler frontiers. TH12 adds parent
scale/translation handling and caches drawn XYZ at VM +448 before culling.
Draw state owns 344 bytes including its seven-entry table, repairing the initial
315-byte span. The independent-corner selector at `0045CDF0` is now reviewed as
108 bytes including its four-entry table; rotated builder `0045AF10` also has
reviewed source, including TH12 parent-angle/scale/XY handling. See
[ANIMATION_GEOMETRY_MODE.md](ANIMATION_GEOMETRY_MODE.md). The geometry recipes
retain both actual output strides through these real calls and scratch wrappers.
Native FSINCOS, private argument placement and geometry frames remain open.
Fast diagnostics remove native float rounds and are not retained canonically.
Pinned VC9 reports C4163 for `_frnd` as an intrinsic; native FRNDINT lowering
also remains open.

Playback/decoder review now closes eleven initial inventory gaps with explicit
read-only spans. Query/play-state, four fade steps, memory binding, file close,
controller forwarding, position saving, device initialization and the controller
deleting entry are exact; see [MUSIC_PLAYBACK.md](MUSIC_PLAYBACK.md). Native read
has only refill/update callers; the playback producer preserves that graph.
The bigger stream paths and constructors retain specific complete-owner
frontiers. Controller construction moves its vtable field from native +35 to
candidate +38; first-buffer lookup has thirteen differences despite equal size.
The device initializer's apparent interior reference is CRT locale text SVF,
not an entry; its data proof is retained. Do not promote ambiguous tiny getters
or overwrite these manual gap owners with an unreviewed inventory refresh.

New exact owners were compiled cold and strictly compared over complete extents
with every TH12 relocation or linked field replayed. Linked acceptance also
checks complete PE/MAP/PDB-bound primary-TU ownership. The private compiler logs and per-unit
reports are under `.analysis/borrow/`, `.analysis/borrow-linked/`,
`.analysis/animation/`, `.analysis/stage-tween/`, `.analysis/music/` and
`.analysis/text-clock/`, `.analysis/render-device/`, `.analysis/animation-math/` and
`.analysis/sound-dispatch/`, `.analysis/pbg-support/`, `.analysis/script-support/`
and `.analysis/animation-draw/`, with mode/rotation work in `.analysis/animation-mode/`
and playback reviews in `.analysis/music-decoder/`, with animation document
lifecycle evidence in `.analysis/animation-lifecycle/` and transparent-pixel
reviews in `.analysis/animation-pixels/`, with file/upload evidence in
`.analysis/texture-loading/` and Pbg directory work in `.analysis/pbg-directory/`;
canonical objects/receipts are in
`build/match/` and `build/match-linked/`. The bounded byte-map decoder extension
is covered by positive/negative Oracle controls; complete local destinations
remain enforced.

Master scheduling, both registered callbacks and three physical accessors now
have independent complete-owner review; see
[MASTER_SCHEDULING.md](MASTER_SCHEDULING.md). The scheduler and four small owners
are exact. Its actor state updater at `00413840` remains declaration-only; the
existing StageTween callee's separate frontier remains enforced. TH12 tests
actor flag 01000000h and clears 00020000h, unlike TH11. Preserve saved-next and
the post-update actor reload. The +40 indexed store remains ten candidate versus
eleven native bytes because its actual private EAX/EDX payload/index convention
differs from public fastcall. Five reviewed missing entries were added without
changing the private Ghidra database. Source examples cover callback mutation
and actual timer advancement; full actor implementations remain open.

The secondary integer counter arithmetic, scaling/flag setters and adjacent
positive/reset prefix helpers now pass complete canonical comparison; see
[SECONDARY_COUNTER.md](SECONDARY_COUNTER.md). Four missing small entries were
reviewed without database mutation. Preserve modulo-2^32 intermediates,
signed division by seven toward zero, input-low-bit replacement and reset's
ordered +0/+4/+8 stores. Reset clears only flag bit one and preserves +C/+10;
do not substitute full initialization. The source examples cover signed limits
and negative remainders. Original enclosing classes and actor integration remain
open; neighboring generic accessors have not been classified by proximity.

The manager's real six-slot virtual layout, five default methods, base/scalar
destruction and 103Ch factory now have independently reviewed source; see
[MANAGER_LIFETIME.md](MANAGER_LIFETIME.md). Native RTTI binds this base class to
SptInf. Keep the source role name separate from candidate RTTI/data exactness.
The inline destructor is emitted by the actual factory primary TU. Construction
sets the vptr and embedded stack counters only: factory.current remains an
unresolved runtime precondition. Do not add reset/zero-fill/allocation guards to
make the native factory appear safe. The runtime examples exercise initialized
lifetime and default virtual calls, and do not run that unresolved factory path.

Animation VM lookup, missing-ID clear/validation, release marking, two separate
copy entries, converted/direct position writes and the mutable offset getter
now have independently reviewed source; see
[ANIMATION_BINDINGS.md](ANIMATION_BINDINGS.md). Five explicit missing entries
were reviewed without database mutation. Preserve renderer-list precedence,
the zero-ID early return, flags +47C bit 10000000h and marker-controlled direct
related-node marking. TH12's position owners write only VM +430; the borrowed
TH11 related-position propagation is absent. Event notification at 00461970
now passes all 102 bytes; see [ANIMATION_EVENTS.md](ANIMATION_EVENTS.md).
Notification-plus-execution at 004619E0 has faithful source and a 113/129-byte
frontier. TH12 invokes optional callback +494 before event +3C4 storage. Keep
live parent marker/head and node.next reads. The execution variant reloads the
child payload after callback/store before passing it to the interpreter at
00455630. That 12544-byte interpreter is declaration-only here; recover its
real alignment/profile context without padding or invented source locals.

The 126-byte actor-state constructor is exact and the complete actor constructor
at 00413230 has a retained 825/819-byte frontier; see
[ACTOR_CONSTRUCTION.md](ACTOR_CONSTRUCTION.md). RTTI identifies EnemyInf with
SptInf as its base. Allocation is 27B8h, state begins +1040 and only its 1774h
extent is cleared; +103C is explicitly zeroed and +27B4 remains untouched.
Preserve state member construction before that clear, record-sentinel erasure,
member timer reset semantics and sixteen final FFFFFFFFh values at state +1E0.
The actual sixteen VM IDs remain at state +E0 and start zero. Virtual
EnemyInf game-global overrides remain declaration-only. Its subsequent destructor
and ownership review is in [ACTOR_LIFETIME.md](ACTOR_LIFETIME.md). The actual
factory allocation/call is evidence, not a reconstructed factory owner.

Actor unlinking and attached binding cleanup now pass their complete 82/231-byte
owners; see [ACTOR_LIFETIME.md](ACTOR_LIFETIME.md). The 384-byte actor destructor
and 31-byte generated deletion wrapper retain 414/30-byte candidates. Preserve
the native stack-receiver user-destructor boundary without inventing arguments.
Constructor/lifetime review now distinguishes actual VM IDs at state +E0 from
the sixteen unrelated FFFFFFFFh constructor cells at +1E0. The actor caches its
renderer; binding cleanup reloads the second-list renderer and skips the last
ID element. External reference cleanup uses +AAC/78h/256 and tracked +8980/+8984.
Runtime examples use actual destruction, attached-buffer and auxiliary VM/node
ownership, with game-global virtual service bodies still explicit fixtures.

The shared 34h actor/projectile motion group has independently reviewed owners
and natural TH11-derived source; see [ACTOR_MOTION.md](ACTOR_MOTION.md). TH12
normalizes angular advance twice, and its ellipse path uses the separate
one-turn angle-difference helper followed by two normalizations. Preserve the
distinction between frame composition and script-triggered recomposition:
Cartesian recomposition only quantizes, without adding velocity. The polar
member multiplies unrounded trig results before storing float components;
the float trig overload would introduce an observable extra rounding step.
The source examples cover that one-bit distinction, signed zero and rotation
aliasing. Ordinary thiscall support preserves the actual polar callee boundary;
its native FSINCOS instruction selection remains open.

World-position composition and shared reference position/refresh/tracking/status
owners now have independent complete review and natural TH11-derived source;
see [ACTOR_POSITION.md](ACTOR_POSITION.md). Preserve TH12's clamp flag 10000h,
float-rounded velocity followed by real motion composition, double half-extents
and local XYZ recomputation only in the enabled bounds branch. The source's
309/306-byte frontier still differs in load/store scheduling and flag access.
Reference positions truncate to 1/128, unlike motion's downward floor to 1/100.
The equal-size 133-byte quantizer retains 38 differences because refresh stores
are interleaved with float stores. Refresh/tracking/status helpers have exact
complete owners. Existing construction and lifetime views/producers are unchanged.

Script frame entry, thread creation and scheduling now have complete reviewed
source; see [SCRIPT_CALLS.md](SCRIPT_CALLS.md). TH12 adds a post-argument stack-top
snapshot before time/instruction metadata: initial arguments start at 16, nested
arguments at savedTop+12. Retain caller-context reference reads and reload target
tags after them. A lookup miss clears caller.instruction, keeps the selected
manager.current and does not roll back metadata. Thread creation publishes the
allocation before calling frame entry and ignores failure. Scheduling snapshots
next before execution and distinguishes main failure from auxiliary cleanup.
The complete interpreter now has maintained source and a repaired 7194-byte
boundary including both inline tables; see
[SCRIPT_INTERPRETER.md](SCRIPT_INTERPRETER.md). Preserve TH12's 61 explicit
opcodes, opcode 89 signed-angle difference, opcode 87 argument indices 1..4,
double squared-distance intermediates and opcode 85 word negation. The final
actual-root graph produces a 7202/7194-byte interpreter, 158/142-byte scheduler
and 34/30-byte script polar member; these receive no exact credit. A diagnostic
with extra helper entry paths matched the scheduler but produced a larger
interpreter; its receipt is retained privately. Real-bytecode tests execute call/return, thread
creation/control and deferred scheduling without the earlier interpreter fixture.
Five independently reviewed math wrappers pass normal-COFF comparison. The
interpreter's 90 selectors agree and fixed120h frame is retained, but ESI VM
caching versus native EDI and the scheduler frame/flag allocation remain open.

Joystick gameplay merge, capability probing, binding defaults and retry trace
now have complete source; see [JOYSTICK_INPUT.md](JOYSTICK_INPUT.md). The actual
keyboard caller supplies the retained merge producer. Merge remains 816/812;
its normal RET-only hook preserves the observed call, whereas the LTCG hook
trial removes it and is rejected. Capability probing 105, nine WORD defaults 98
and hook 1 have full exact owners. The defaults are an independently reviewed
initial inventory gap at 004654C0. Capabilities own the axis limits; thresholds
project MainRuntime+1DE/+1E0. Preserve fixed device-zero capability lookup after
slot-one fallback, strict threshold comparisons and the 401-call Acquire cap.
Mocked WinMM/COM source examples also exercise existing button-array and repeat
owners; physical controller and original-game runtime validation remain open.


DirectInput setup, parent release, device/axis callbacks and both availability
wrappers now have complete reviewed source; see
[DIRECTINPUT_SETUP.md](DIRECTINPUT_SETUP.md). The 63-byte device callback passes
normal-COFF comparison. The 108-byte axis callback retains ten register/scheduling
differences. Both 79-byte wrappers are real native bodies:451C20 is an initial
inventory gap with no known incoming reference,451D20 is called from main init.
The retained actual-path linked producer specializes setup/release to the fixed
runtime address:424/440,28/23 and74/79 for both wrappers, all rejected by strict
size guards. Native setup receives EAX and release uses ESI; recover original
TU/visibility before changing calling conventions. Do not manufacture input
registers. COM source examples pass all fatal cleanup paths, pointer clearing,
ignored later HRESULTs, continuation/range protocol and availability updates.
Canonical scope-specific replay uses the six `*directinput*`/enumeration unit
names in the manifest; do not broad-replay the historical input cohort.


The joystick configuration controller, assignment, shared selection stack/movement,
page/state timer reset and raw keyboard snapshot are maintained; see
[MENU_INPUT.md](MENU_INPUT.md). State82 and pop48 pass complete linked comparison
in the integrated page graph. Controller824/872, assignment197/199, page-change95/91,
push63/61, Move121 with40 differences and snapshot115/101 remain frontiers.
The controller boundary includes its private five-entry table. Core source
examples cover full18-byte persistence with adjacent canaries and keyboard
backend/reacquisition semantics.

Digit refresh, selection highlighting and sprite binding now have complete
reviewed source; see [MENU_ANIMATION.md](MENU_ANIMATION.md). Binding392 passes
complete linked comparison. Digits2399/2439 and highlight2279/2297 remain
frontiers. The retained highlight expands native two-list lookup; an initial
public-lookup variant1519 is superseded. Do not pad digits'20 missing MOVs or
invent register arguments. Integrated source examples execute actual lookup,
binding, callbacks/events, display/highlight and controller bodies, including
signed digits, ID collisions, mutable selection/root/renderer and save flow.
Shared sound requests and stopping now have complete source; see
[SOUND_ENQUEUE.md](SOUND_ENQUEUE.md). Zero-pan134/135, positioned168/164 and
stop131/133 are all frontiers. Descriptor+0A (stride20) writes existing runtime
record+4; signed pan samples use double intermediates. Positive stop queues-1;
negative IDs stop60 records without flushing requests, reloading buffers after
GetStatus. Focused tests pass and the full menu-animation driver now uses actual
sound requests. All13 affected linked units have complete current comparisons;
state82, pop48 and binder392 remain exact. Native queue inputEDX/pointer-end
iteration differs from the source's ECX/counter loop. Do not force those with an
unused receiver or padding. Positioned/stop have no recovered incoming call in
this page graph; concrete native caller leads are406BF0/216 and43A6B0/331,
43D6D0/260 or44A2D0/537. Their callers ignore the stop result.

Scene creation, file binding, allocation and publication have reviewed source;
see [SCENE_ANIMATION_FACTORY.md](SCENE_ANIMATION_FACTORY.md). The lifetime graph
now adds the real VM destructor, Stage constructor/creator, two update callbacks,
both list updates, removal and related/inherited creation; see
[SCENE_ANIMATION_LIFECYCLE.md](SCENE_ANIMATION_LIFECYCLE.md). Stage's real 8+3 VM
arrays pin constructor callbacks to ECX and close the earlier 200-byte allocation
frontier. Destruction 34, Stage construction 186, removal 325 and the secondary
callback 10 pass canonical comparison. Construction 107 and Reset 315 remain exact.

Keep TH12's callback-before-unlink/occupancy-clear order and lack of pool Reset.
Root draw nodes mark following VMs through parent +3C/flag10000000; attached nodes
do not. Primary update honors nonzero update callbacks, secondary ignores them.
Both cache next before calling out. Related creation links only after binding
and publication; inherited creation reloads rotation/position after execution.
The lifecycle driver covers these protocols with actual member callbacks and
an explicit interpreter fixture, with Stage examples in their own integration driver. All three owned-source runtime
checks pass. Complete measured compiler frontiers live in the owner documents.

Stage loading, initialization, full destruction and the three registered Stage
callbacks now have independently reviewed source; see
[STAGE_LIFECYCLE.md](STAGE_LIFECYCLE.md). The actual full destructor closes
Stage creation's earlier stack-receiver frontier: its complete 159 bytes now
compare exactly. Draw/overlay callbacks at 403ED0/403EE0 are seven-byte reviewed
inventory gaps, excluding following CC padding, and pass normal-COFF comparison.
Stage header refinements preserve all previously accepted affected owners.

Stage initialization remains 625/630; destruction is 603/603 with four register
bytes differing; loading is 297/297 with seventeen register-operand differences.
The update callback is seven candidate versus ten native bytes, requiring its
real EBX-receiver update callee. Keep full guards. The final Stage graph retains
the existing dynamic-mode resource producer so LTCG cannot remove the native
third resource-loader argument. Destruction preserves signed and unsigned range
predicates separately. All twenty-five affected units have current cold reports;
the six earlier exact affected owners retain zero differences.

The Stage driver now owns the actual construction/loading/initialization/cleanup
examples, real chain removal, document invalidation/destruction, binding cleanup
and logs, with explicit resource/acquisition/update/draw fixtures. The old VM
lifecycle driver no longer supplies Stage service stubs. Both owned-source
VC9/CRT checks pass. Source semantics, byte comparison and original-game runtime
validation remain separate.

Stage primary/overlay drawing, perspective camera application, runtime camera
selection, animation-layer traversal and timer offset now have independently
reviewed source; see [STAGE_DRAWING.md](STAGE_DRAWING.md). All six native owners
have complete CFG/field review. Stage construction storage remains unchanged;
independent projections name Stage presentation, camera fields, runtime camera
selection/fog and renderer tint. The shared callback header only changes its
status comment, and all eight affected historical units have current cold
comparisons with prior exact results preserved.

Overlay drawing is complete 854-byte exact. Primary drawing remains 1132/1133;
camera selection is 70/62; perspective is 361/361 with fifteen x87 operand-order
differences. Layer traversal is 125/126 and timer offset 106/96. Keep all full
size, field and operand-order guards. TH11's natural temporary-vector/copy
CameraCross restores the perspective extent, while no arithmetic-order waiver
or padding is used.

TH12 overlay uses animation layers 26/27, consumes primary tint alpha and
requests transition `(3,30,0,0,0)`. The first embedded VM's sprite gates the whole
eight-VM pass. Layer traversal reloads next after callback and draw, captures the
renderer and rechecks the lock flag. The owned-source driver exercises these
protocols with real CRT/critical sections and explicit D3D/D3DX/drawing service
fixtures. It does not run original resources or diagnostic comparison images.

Stage update 403020/1742, object update 404620/153, Stage-layer drawing
4046C0/728, mesh reset 410020/325 and publication 4101F0/123 now have independent
review/source; see [STAGE_OBJECTS.md](STAGE_OBJECTS.md). Keep the update's
thirteen skipped bytes and publication's three-byte skipped LEA in their
complete extents. Native sine binds to __CIsin. Sphere phase Y at 403604 is
loaded after an argument push; do not mistake it for the radial temporary.

Publication is complete 123-byte exact. The actual reset/publication producer
restores reset's complete 325 bytes, but eleven x87 add-order bytes differ.
Update is 1840/1742 and object update 151/153. Layer drawing now measures
724/728 with actual culling, as detailed below. The update callback now uses a real linked body but remains
7/10 with a stack receiver instead of native EBX. Keep full calling convention,
size, field and operand-order guards; do not add unused arguments or padding.
All nineteen affected units have current cold reports and prior exact results
are preserved. Both owned-source Stage object/update and reset/publication
checks pass with real CRT and critical sections, synthetic D3D/D3DX and explicit
open-service fixtures. Original-game runtime equivalence remains unproven.

Culling 403F10/1503 now has complete reviewed source, sixteen-sample geometry,
x87 predicate review and an owned-source integration driver; see
[STAGE_CULLING.md](STAGE_CULLING.md). Depth includes zero/one and screen bounds
include equality at all four edges. Min/max updates are independent and ordered;
do not import TH11's twelve samples or its asymmetric branches. A finite native
store walk and status-mask truth table are retained privately. The initial
strict-edge interpretation was corrected before acceptance.

Culling remains 1493/1503 with a stack camera instead of native EAX. The actual
layer/culling graph is 724/728. Reference fastcall, a natural camera receiver
method and reordered genuine inputs all retained that frontier in private
probes; do not repeat them as acceptance evidence. All seven affected units
have current cold reports; publication remains exact. Source tests exercise
actual culling and layer drawing with explicit D3DX/D3D/drawing fixtures,
including the 2^24 rounding boundary, NaNs, all samples and edge equality.

Stage script interpretation 4049A0 now has complete source; see
[STAGE_SCRIPT.md](STAGE_SCRIPT.md). Its complete owner is 3120 bytes: 3016
executable bytes plus two owned switch tables, not the old analyzer-only code
span. The 685-instruction CFG and all 26 destinations were reviewed; the
manifest retains 92 native fields. TH12 adds an up-vector tween at E8 and moves
fog interpolation to 134. Oscillator mode 1 uses cosine minus one; mode 5
doubles phase after accounting for the intervening stack push. Disabling the
oscillator clears eye offset only. Mesh dimensions are 17x7 for mode 1, 17x17
otherwise, through a two-dimension constructor declaration.

The real CRT-linked `test-stage-script.py` examples pass with the maintained
interpreter, timer/tween, angle, VM-reset/binding and binding-destructor owners.
ANM execution and mesh construction are explicit fixtures in that focused
interpreter driver; the later mesh integration driver uses the real mesh
owners. The actual Stage update diagnostic context includes the maintained
interpreter body.
Cold receipts/comparisons are retained in `.analysis/stage-interpreter/`;
superseded initial inputs/producers are in `build/history/stage-script-initial/`
and the prior caller context in `build/history/stage-script-before/`.
Before mesh body insertion, interpreter 3116/3120 and update 1840/1742 both
failed complete-size acceptance; their complete candidate decoded inventories
had 92 and 54 fields. Interpreter
frame allocation is A8 versus native A0. Native places the up-tween branch
between up assignment and FOV; current source emits it after mesh handling.
Inspect natural source grouping and genuine TU/caller context, not padding or
artificial register inputs. Those interpreter-only changes granted no exact
credit.

Mesh construction 40FF10/267, row creation 4314D0/171 and callback 40FF00/16
now have complete source and independent review; see
[STAGE_MESH_CONSTRUCTION.md](STAGE_MESH_CONSTRUCTION.md). The callback was not
in the initial analyzer function inventory and was added from the constructor's
address use. Retain the constructor's three skipped LEA bytes. Its native
inputs are ESI receiver, EAX rows and stack columns; do not add a third flags
argument. Row creation uses script 51/layer 1C, point count 3FC, vertices 478,
callback 48C and mesh 498. TH12's masks are F67FFFFF/06000000 for large rows,
F07FFFFF for columns <=2, and constructor clear E0. Preserve the native
`rows*4-1` allocation expression and the small-row initialization branch.

The selected interpreter/update contexts now include the real mesh constructor,
row helper, publication, lookup and VM factory. Current cold outputs and source
test reports are in `.analysis/stage-mesh-construction/`, with prior caller
outputs under `build/history/stage-mesh-construction-before/`.
The complete callback is now exact at 16 bytes with one reviewed call to the
actual mesh publisher. Constructor remains 231/267, row creation 153/171,
interpreter with the mesh graph 3088/3120, and update 1840/1742. Constructor
currently takes rows on the stack and columns in EAX; lookup/factory calls
specialize away genuine inputs in the reduced graph. Independent real service
calls and original TU/caller context are concrete leads. Keep these full-size
rejections separate from the callback's strict exact acceptance.

`test-stage-mesh-construction.py` passes with real CRT and actual interpreter,
mesh, factory/reset/binding/list-publication/lookup and binding destructor
owners. Only pool allocation and ANM execution are service fixtures. Its old-VM
release assertions start with bit 10000000 clear, so they verify a real flag
transition. Original-resource and original-game runtime equivalence remain
unproven.

Scene VM drawing now has complete dispatcher, strip/fan, position composition
and fog-enable source; see [SCENE_VM_DRAWING.md](SCENE_VM_DRAWING.md). Dispatcher
45C900 owns 1264 bytes, not the analyzer's 1151: include the NOP at 45CD7F and
both tables through 45CDEF. Do not add a second draw callback or hoist primary
alpha into a common gate. Strip uses global texture-stage cache 4B5647; fan
uses receiver geometry 4B5642 and leaves depth writes disabled. Primitive paths
capture geometry before world state but reload mode, colors and count after it.

`test-scene-vm-drawing.py` exercises the maintained dispatcher, strip/fan,
position, fog enable/disable, draw-state and layer owners with real CRT and
critical sections. D3D, batch flush and still-open draw helpers are explicit
service fixtures. Current cold comparisons and review records are under
`.analysis/scene-vm-draw/`; the prior Stage-layer context is retained under
`build/history/scene-vm-draw-before/`. Only the selected Stage-layer context is
extended with these actual draw owners; other historical contexts are unchanged.
Fog enable 4302C0/54 and fan 45C800/246 are now exact after full cold replay,
with two and ten linked fields. With actual world and primitive owners, strip remains 309/294,
dispatcher is 1396/1264, position composition 91/115 and Stage layer 724/728.
All candidate
field inventories are complete. Strip uses a word alpha mask and later return
labels versus native byte comparison/early return; natural color typing and
separate gates are concrete leads. Dispatcher frame is now aligned 0x64 versus
native 0x24; its older scene-only producer had an unaligned 0x54 frame. Position
uses a 0x0C frame/direct output versus native 0x18 and
commutes x87 input loads. Do not credit source-semantic tests as code matches.

World drawing 45BCE0/1123, renderer world state 459A60/648 and four draw wrappers
now have complete source; see [WORLD_VM_DRAWING.md](WORLD_VM_DRAWING.md).
The state's old 617-byte analyzer span omitted three skipped alignment bytes
and its seven-entry table through 459CE7. TH12 blend mode 2 uses SRCALPHA/ONE
and REVSUBTRACT. Both adaptive wrappers always build rotated geometry, including
zero angle. World drawing preserves the repeated U-offset test, UV scales at
50/54, matrix override flag 8000, early XY capture and post-state Z reload.

`test-world-vm-drawing.py` passes with real CRT and actual world state/drawing,
wrappers, dispatch and fog owners. D3DX marker fixtures test alias/call protocol
only; they do not prove original matrix numerics. Current reviews and cold
reports are under `.analysis/world-vm-draw/`, with prior drawing/layer contexts
retained under `build/history/world-vm-draw-before/`.
World drawing is now complete 1123-byte exact with all 21 fields and actual
world-state/D3DX bindings. Fan remains complete 246-byte exact in the new graph.
World state is 624/648, adaptive wrappers 47/45 each, billboard now 39/33 and
projected 48/48 with seven byte differences after actual geometry integration.
All affected owners have current full cold comparisons
and exhaustive candidate field inventories. World state lacks native EBX
preservation and merges a device field; wrapper builder/submission conventions
remain concrete calling-context leads. Keep the state table and full extents.

Billboard construction 45B210/976 and projected transform preparation
45B930/338 now have full reviewed source; see
[PROJECTED_VM_DRAWING.md](PROJECTED_VM_DRAWING.md). The latter only writes the
renderer world matrix at 4B5140. Its bootstrap name was corrected everywhere to
`PrepareProjectedAnimationVmTransform`; do not add TH11's quad projection work.
The ADD of 4B5140 at 45BA48 is a fixed receiver-relative offset, not a relocatable
image pointer. Billboard captures angle/world translation before projection,
reloads the active camera for the second projection, and reads dimensions/flags
afterward. Depth endpoints and unordered depth continue: AH,05/JNP rejects less,
not NaN. Do not transplant the reference source's positive ordered depth gate.

Source examples and renamed world regression pass under real VC9 i386 CRT.
They use actual billboard/transform/wrapper/math bodies with explicit D3DX and
submission fixtures; original projection numerics and FP-environment effects
remain unproven. Native billboard has two FSINCOS pairs, including an early
pair whose results are overwritten. Keep that as a codegen frontier rather
than inventing inert trigonometric work. Invalid anchor-three behavior is open.
Current records are under `.analysis/projected-vm-draw/`; prior source inputs,
producer families and manifest are in `build/history/projected-vm-draw-before/`.
Transform preparation is now exact at the complete 338 bytes and all six D3DX
fields; the fixed receiver offset remains unnormalized. World 1123 and fan
246 exactness both survive the renamed actual graph. Billboard is 926/976 with
23 candidate fields versus 20 native. The projected wrapper's equal 48-byte
size has seven register/flags-placement differences at offsets 1/2/3/9/10/12/14;
do not promote it. All thirteen affected owners have cold reports and complete
candidate field inventories. Existing strip/state/dispatcher/position/Stage-layer
frontiers otherwise retain their prior extents.

The eight immediate scene primitive owners 45CE60 through 45D8AD now have
reviewed bodies, boundaries, native operand inventories and genuine compiler
contexts; see [SCENE_PRIMITIVES.md](SCENE_PRIMITIVES.md). They implement
solid/gradient rectangles, the half-alpha expanded two-pass variants,
filled/outlined circles, global-renderer polylines and polar XY. Corrected
zero-status interfaces are used in the actual dispatcher and test fixtures.
Source examples cover geometry/colors, mode/geometry cache separation,
global replacement, ignored HRESULTs, post-flush pointer reload, counter
updates and strict buffer capacity. Native line counts come from original
stack arguments, not decompiler loop/radius aliases. The outline owns its
three-byte alignment gap within 375 bytes; the fan's six-byte LEA is reachable.
Prior producers/inputs are in `build/history/immediate-primitives-before/`,
with current reports under `.analysis/immediate-primitives/`.

All 22 affected owners now have cold current-source comparisons, public primary
PDB ownership and complete decoded field inventories. Exact world 1123,
projected transform 338, fan 246 and fog enable 54 survive with zero differences.
All eight new primitive owners remain nonexact; expanded solid has native
148-byte size but ten differences, and polar is 39/30. A standalone normal
/fp:fast polar probe is 32/30 with separate FCOS/FSIN and grants no acceptance.
Dispatcher with actual primitives is 1396/1264 with aligned locals 0x64 versus
native 0x24. The other existing owner extents remain unchanged; projected
wrapper is still 48/48 with seven differences. All three owned-source drivers
(primitive, scene dispatcher and world drawing) pass with real CRT and explicit
D3D/service fixtures. No original-game runtime claim follows from those tests.

Next substantial reuse leads are fogged drawing 45B610/791 and 45BAC0/534,
alternate row creation 431580 and renderer ownership. Fogged billboard
truncates fog channels through __ftol2_sse; both fog
paths use current-mode FISTP for final color products. Keep truncation and current
rounding distinct; do not substitute ordinary casts or unproved double rounding.
The culling private ABI needs original caller/TU/profile or receiver context;
do not force EAX with unused inputs. The genuine Stage initializer's callback
address use remains a concrete lead for EBX update input. Transition creation
4529A0/85 and initialization stay open. Renderer construction 45DFA0/2676 owns
the scene callback uses at 45E15D/45E1A2; the primary scene wrapper still folds
to five bytes. Native scene update frames align to eight.

Exact script/mesh/culling/update codegen, full VM/renderer ownership,
original resources and dual-runtime closure remain open. Current culling
reports are in `.analysis/stage-culling/`; old canonical and first new
producers/inputs remain in `build/history/stage-culling-before/` and
`build/history/stage-culling-initial/`. Earlier object/drawing/lifecycle reports
remain in their existing private folders. All commits stay local; do not push.

## Setup state

Original inputs and manuals remain private; original Windows files and saves
are untouched. Ghidra import, complete mapped-text attestation, inventory/graph
export, queries and bounded decompilation have been exercised. Compiler and
runtime Wine prefixes remain separate, and the original title-screen image is
`resources/title-screen.png`. See [TOOLS.md](TOOLS.md) for commands and
[RE_ARTIFACTS.md](RE_ARTIFACTS.md) for recovery.

Use commit prefix `gpt-6.1-sol:` and the repository's local tools; the operator
requested no REA calls.
