# TH12 reconstruction handoff

Transfer checkpoint: 2026-12-13. This document does not assign an active task,
commit prefix or publication permission. Start with [agent rules](../AGENTS.md),
the live Git status, and the chosen owner's source and recipe. The
[checkpoint history](RE_CHECKPOINTS.md) records earlier rounds; it is not a
work queue.

## Status and authority

The target is the original Japanese TH12 1.00b i386 executable at ignored
`resources/th12.exe`. Use the pinned VC9 RTM toolchain and TH12's own Wine and
Ghidra state. [Generated progress](PROGRESS.md) is the count authority. Reviewed
tracked boundaries do not close the inventory, and origin may remain
indeterminate. `config/build.toml` is an open skeleton: this checkout does not
produce a runnable reconstructed game. The linked comparison images use
address anchors; never run them as the game.

| Fact | Authority |
| --- | --- |
| Native extents, source roles and status | [`config/functions.csv`](../config/functions.csv) |
| Boundary and origin decisions | [`function-boundaries.csv`](../config/function-boundaries.csv), [`function-origins.csv`](../config/function-origins.csv) |
| Source mappings | [`implemented.csv`](../config/implemented.csv), [`reccmp-functions.csv`](../config/reccmp-functions.csv) |
| Accepted complete exact units | [`matches.csv`](../config/matches.csv) |
| Selected source/probe/compiler and binding recipes | [`match-units.toml`](../config/match-units.toml) |
| Product closure | [`config/build.toml`](../config/build.toml) |

Only complete, target-bound cold replay with zero differences earns new exact
credit. Source presence, a matching extent, decoded field roles and bounded
VC9/CRT fixture results are separate facts. The exactness of a leaf in one
selected graph does not prove its private ABI in other callers' graphs.

## Current large-owner frontiers

The table records selected observations, not a claim that the producer outputs
are still present. Sizes are candidate/native. Start with a large owner and
its real callers or providers; historical topic sections explicitly labeled
as diagnostics are not selected recipes.

| Owner | Last result and open issue |
| --- | --- |
| [`ExecuteInstruction` `0x004154D0`](ACTOR_DISPATCHER.md#refresh-the-operand-cursor-for-each-detached-publication-read) | Cold **17,640/17,740**, 143 ordered classes and all 486 calls, deviation 186. Opcodes 263/272 explicitly resample the current VM; 403's entire 64-byte interval agrees by instruction and branch role. The [actual creator](ACTOR_CONSTRUCTION.md#restore-the-creators-in-body-timer-assignment) still has **582/582** with all 14 fields and 14 register differences. The separate release and `0x320/0x308` frame remain open. |
| [`ExecuteAnimationVm` `0x00455630`](ANIMATION_VM_EXECUTION.md#compare-the-two-rounded-lanes-without-an-x87-exchange) | Cold **13,028/12,992**, all 435 roles and 112 switch entries, deviation 406. Five float predicates remove the extra x87 exchange while retaining both rounded reads. Role-bound differences fall to 11,373; the 104 width arm stays **52/52**. CCh/D4h frame and private registers remain open; strict extent rejects. |
| [Generated animation creator `0x0045D9A0`](GENERATED_ANIMATION.md#retain-one-position-snapshot-across-generated-creation) | Cold actual VM provider **803/805**, all 46 fields and native 28h frame. A single rounded position snapshot serves center and ring; the parent interpreter and both callbacks retain their bytes. VM register and field layout remain nonexact. |
| [Generic script interpreter `0x00467170`](SCRIPT_INTERPRETER.md#separate-the-time-check-from-the-esi-dispatch-cursor) | Cold **7,194/7,194**, 120h frame, EDI receiver and ESI dispatch cursor, all 198 roles/90 selector bytes. Native 45-byte thread arm, retained 21-byte timed arm. Whole-owner bound differences **6,470→4,480**; the strict field layout still rejects. Trace is **517/506**, comparison and angle homes remain open. [Frame entry](SCRIPT_CALLS.md#guard-the-transfer-cursors-and-retain-the-checked-metadata-index) stays **614/614** with a 154-byte equal suffix; three field positions differ. [Float argument](SCRIPT_VALUES.md#limit-the-float-arguments-index-seed-to-the-typed-pop-path) remains **179/175**. |
| [Title main-menu update `0x0043FDE0`](TITLE_SCENE_LIFETIME.md#restore-the-cancel-row-branch-and-the-selection-call-boundary) | Cold **5,044/5,092**, all 156 roles, opening **2,290/2,289**. Cancel recovers the count/decrement store; the real **33/33** normal-COFF selector restores EDI across the delayed difficulty call. Role-bound differences fall to 2,870. Opening result homes and Extra exits remain open. [The actual slot helper](TITLE_SCENE_LIFETIME.md#match-the-slot-helper-through-the-actual-factory-body) is **37/37 exact** through the typed file member. |
| [General scene creator `0x004615A0`](SCENE_ANIMATION_FACTORY.md#recover-the-factory-bind-order-and-the-unseeded-result) | Cold **369/369** with all 18 roles and 94 differing positions after role binding. Both binder fields are at native offsets; publication/release field layout still rejects. No exact credit. |
| [Ordinary and positioned scene binding](SCENE_ANIMATION_FACTORY.md#match-both-binders-through-the-actual-capture-caller) | Cold **223/223 and 228/228 exact**, all five fields each. Actual normal-COFF surface capture and typed creator separate the ABIs; one script-table read after Reset feeds both cursors. Factory CRT and six affected cold exact replays pass. |
| [Retained item update `0x00425C20`](SECONDARY_ITEM_UPDATE.md#recover-the-live-item-cursor-and-separate-queue-rejection) | Cold **5,076/5,072**, 85/87 calls and **159/162** decoded absolute fields. Actual timer and binder context restores the EDI cursor; the rejection release separates from the full-queue path. Lookup and homing providers stay exact. CRT covers rounded Z movement and discards callback-published replacement IDs. Two releases still fold; strict extent rejects. |
| [Actor state update `0x00413840`](ACTOR_STATE_UPDATE.md#publish-the-distortion-slot-through-the-actual-file-creator) | The distortion slot now calls the file member directly and publishes the staged ID before positioning. CRT create/reuse/retire cases pass. The **4,654/4,773** complete layout retains 139/141 roles; the aligned frame and two late distortion reads remain open. |
| [Actor world position `0x00413700`](ACTOR_POSITION.md#match-the-complete-world-position-owner) and [motion recomposition `0x00464EB0`](ACTOR_MOTION.md#match-recomposition-through-a-shared-polar-center) | Cold **306/306** and **202/202 exact**; both position fields and all eight recomposition fields. Shared vector references recover the native x87 schedules. The dispatcher and state-update caller ABIs remain graph-specific. |
| [Title options display](TITLE_SCENE_LIFETIME.md#join-the-final-visible-tens-lookup) | `ApplyTitleOptions` is **4,122/3,836**, all 110 native roles plus two lookup calls. Join the final visibility lookup without dropping either related-script walk. `HighlightTitleOptions` is **4,883/4,476**, all 61 roles. The sprite binder ABI and lookup branch layout remain open. |
| [State-relative tracking exclusion](SECONDARY_ACTOR_STATE_TRACKING_FLAGS.md) | New 0x00407B30 **26/26 exact**; state+16B8h flags, distinct from actor-relative 0x00407B60. Real CRT 32 individual bits and five combined patterns pass. Original standalone caller unverified. |
| [Runtime loading presentation duplicate owner](RUNTIME_LOADING_PRESENTATION_START.md#independently-emitted-second-loading-start-owner) | New 0x00430720 and existing 0x004305A0 both **275/281** cold, all 13 linked roles; independent contributions from shared source. Worker Stop 16/16 exact regression, both-entry CRT fixture passes. Factory ABI still nonexact. |
| [Independent replay record initialization](REPLAY_RECORD_INITIALIZATION.md) | New 0x0043CB00/20/40/70 **19/19, 26/26, 46/46, 63/63 exact**, four linked fields. Actual settings/CRT initializer and complete storage/guard fixture pass; standalone callers unverified. |
| [Independent replay controls](REPLAY_INDEPENDENT_CONTROLS.md) | New five exact name, runtime, RNG and chunk unlink owners, **104 bytes**; all six linked fields and real CRT fixture pass. Standalone original callers unverified. |
| [Replay preparation](REPLAY_SESSION_PREPARATION.md#restore-conditional-playback-stage-reload) | Cold 0x0043C590 **409/415**, all 27 native linked roles, offset deviation 26. Conditional stage-3 reload and native playback snapshot sequence restored; entry/exit and recording scheduling open. Allocation 150/150, record 83/83 and sample 37/37 strict exact regressions; preparation and lifetime CRT fixtures pass. Nonexact. |
| [Independent replay input metrics](REPLAY_INPUT_METRICS.md) | New six exact record/sample count and cursor snapshot owners, **145 bytes**; real CRT 30 count combinations, 25 snapshot word pairs and full storage/guard preservation pass. Standalone callers unverified. |
| [Independent replay input chunk deletion](REPLAY_INPUT_CHUNK_DELETION.md) | New 0x0043CC90 **64/64 exact**, actual destructor and CRT delete; all four neighbor/guard CRT cases pass. Standalone callers unverified. |
| [Independent replay held-frame query](REPLAY_INPUT_HELD_FRAMES.md) | New 0x0043CA40 **29/29 exact**, no linked fields; all 32 active/inactive bit positions and full-storage guard CRT checks pass. Standalone original callers unverified. |
| [Independent VM position and related queries](ANIMATION_VM_POSITION_QUERIES.md) | New 0x00461E00/70 and 0x004620B0 **45/45, 45/45, 38/38 exact**, all eight native linked fields. Real CRT registry priority, raw copy, rounding, alias and valid-root related script cases pass. Missing-root query retains native lower-call precondition; standalone callers unverified. |
| [Independent scene animation controls](SCENE_ANIMATION_CONTROLS.md) | New 004063E0 and 00406400 **17/17 exact each**, 00406430 **12/12 exact**; dirty scale bit and instruction pointer predicate; full VM preservation CRT fixture passes. Original standalone callers unverified. |
| [Retained shot factory `0x00439630`](ACTOR_CROSS_SYSTEM.md#recover-the-shot-scan-and-returned-animation-id-homes) | Cold **926/928** (was 917), all 30 native linked roles, no extras or unbound fields; offset deviation 138 to 46. Bounded scan, explicit angle branches and returned ID homes recovered; focused real CRT regression passes. Strict extent rejects. |
| [Recorded hint creation](HINT_DATA_CREATION.md) | New 0x00424BD0 **229/229 cold**, all eight linked roles; actual constructor inlined and raw coordinate stores restored. CRT 24-hint append/text/count fixture passes; strict field layout rejects. |
| [Periodic actor record emission hook](SECONDARY_ACTOR_RECORD_EMISSION_HOOK.md) | New 0x0041B0B0 **223/223 cold**, four external roles; strict field layout rejects. Real emitter CRT frame/record/host reload fixture passes. ESI request and parallel position cursor remain open. |
| [Marked secondary actor batch operations](SECONDARY_ACTOR_MARKED_BATCH.md) | New 0x0041AD00, 0x0041AD90 and 0x0041ADD0 **132/132, 54/54, 67/67 exact**; existing counter and script variable projections, full list/actor preservation CRT fixture passes. Original standalone callers unverified. |
| [Independent animation texture cleanup](ANIMATION_TEXTURE_LIFETIME.md) | New 0x004605E0 **44/44 exact**, one actual CRT free field. Six real CRT source/COM cleanup, reload, idempotence and guard cases pass; original standalone caller unverified. |
| [Animation texture rectangle copy](ANIMATION_TEXTURE_COPY.md) | New 0x00460B10 **243/285 cold**, both linked roles, native private argument layout and initial null checks. Actual RenderBatch CRT failure/reload/transfer/release fixture passes; COM pointer reads and duplicate cleanup tail remain nonexact. |
| [Update chain execution](CHAIN_EXECUTION.md#preserve-the-actual-callback-traversal-stack-homes) | `0x004624C0` **352/352 exact** (was 312), all 26 linked fields and switch table; saved-next/count stack homes. Draw 284/284, clear 106/106, locked remove 76/76 and allocation 82/82 exact regressions; both CRT fixtures pass. |
| [Allocated runtime chain registration](RUNTIME_CHAIN_REGISTRATION.md) | New 0x00462930/950/970/990 **31/31 exact each**, all eight linked fields through actual allocator and update/draw registration bodies. Real CRT enabled/disabled callbacks, priority insertion, heap release and both lock modes pass. Wrapper standalone callers unverified. |
| [Independent runtime chain operations](RUNTIME_CHAIN_OPERATIONS.md) | New 0x004627E0 **82/82 exact**, actual new and four native call sites; locked removal **76/76 exact**, corrected null-element guard and native ESI/stack input roles; stop/clear 46/46, all five field offsets and four differing bytes. Real CRT allocation, locks, signaled worker and paused update/list clear fixture passes. |
| [Main runtime startup graph](RUNTIME_MAIN_LOOP.md#cold-integrate-all-five-direct-startup-providers) | Cold `0x0044F560` **2128/2117**, 203/205 bound fields vs 202 native; native aligned 12Ch frame. All five direct startup providers now real source contributions, plus scene callback and chain registration bodies. Strict extent rejects; no full runtime execution. |
| [Runtime startup options dialog](RUNTIME_OPTIONS_DIALOG.md) | Actual main-loop callback 0x004518C0 **416/416 exact**, 22 linked fields; complete checkbox/radio/close protocol and guard CRT fixture passes. Actual callback is now linked in the selected main-loop cold graph; independent exact receipt remains separate. |
| [Independent quantized pair operations](QUANTIZED_CAMERA_PAIR_OPERATIONS.md) | Six new natural owners at 00439470–00439542. Conversion **26/26 exact** and predicate **20/20 exact**; four complete nonexact integer arithmetic helpers. Real CRT 486-case wrapping/division/alias fixture passes. |
| [Independent scene animation rotation controls](SCENE_ANIMATION_ROTATION_CONTROLS.md) | New 0x004620E0/100/120 **17/17 exact each**; actual rotation fields and dirty flag, 135 full-VM/guard CRT examples pass. Original standalone callers unverified. |
| [Animation document companion map](ANIMATION_DOCUMENT_MAP.md) | New 0x004550C0 **226/226 exact**, seven linked fields through real FileExists/LoadResourceFile owners. Real disk/CRT rebasing and lock fixture passes; original standalone caller unknown. |
| [Independent vector tween controls](STAGE_VECTOR_TWEEN_CONTROLS.md) | Seven complete natural owners, six **exact (79 bytes)**; duration setter 4/4, one register byte differs. Real CRT raw vector payload, alias, signed mode/duration and full-storage preservation fixture passes. |
| [Independent vector normalization](CAMERA_VECTOR_NORMALIZATION.md) | New 0x00406190 **4/4 exact** and 0x004065C0 **38/38 exact**, real D3DX normalization field. Actual D3DX/CRT alias, scale, payload and guard fixture passes; original standalone callers unverified. |
| [Independent in-place normalized angles](SECONDARY_ANGLE_IN_PLACE.md) | New 0x00406630 and 0x00406650 **30/30 exact each**, real NormalizeAngle field; guard, rounding and wrap CRT fixture passes. Original standalone callers unverified. |
| [Independent normalized angles](SECONDARY_ANGLE_VALUES.md) | New 0x00408730 **20/20 exact**, 0x00408750 **30/30 exact**, each one real NormalizeAngle field. Output identity, alias, rounding and adjacent guard CRT fixtures pass. Original standalone callers unverified. |
| [Independent motion accessors](SECONDARY_MOTION_ACCESS.md) | New 0x00408790, 0x004087A0 and 0x00408980 **4/4, 4/4, 18/18 exact**. Real CRT float payload, live pointer, alias and full motion/guard preservation passes. Original standalone callers unverified. |
| [Independent motion controls](SECONDARY_MOTION_CONTROLS.md) | Eight complete Exact owners, **101 bytes total**; new 0x00408950 30/30, actual NormalizeAngle field, real CRT 11 angle cases pass. Combined 0x00408690 19/21, both motion calls retained; strict extent rejects. Original standalone callers unverified. |
| [Independent vector utilities](SECONDARY_VECTOR_UTILITIES.md) | New 0x00408610 and 0x00408770 **17/17 exact each**. Raw vector assignment and rounded absolute float return; real CRT payload, guard and sign cases pass. Original standalone callers unverified. |
| [Independent session descriptor queries](SESSION_DESCRIPTOR_QUERIES.md) | New 0x00409440, 0x00409450, 0x00409460 **9/9, 13/13, 13/13 exact**; one global field each. Real CRT signed indices, descriptor rows and float payload preservation pass. Original standalone callers unverified. |
| [Secondary shot alignment update](SECONDARY_SHOT_ALIGNMENT.md) | New 0x0043A810 **293/293, 12/12 native link offsets, four differing register bytes**. Real nearest/ID/event/timer/angle providers; focused CRT behavior passes. Nonexact. |
| [Scene animation batch owners](SCENE_ANIMATION_BATCH.md) | New 004588F0 102/110, 00458960 **46/46 exact** and 00458990 **79/79 exact**; both execute and bind cold strict comparisons pass through actual interpreter and runtime surface caller graph. CRT batch behavior passes. Notify texture predicate remains nonexact. |
| [Independent batch cursor and vertex color](RENDER_BATCH_CURSOR.md) | New 0x0045A530/550 and 0x0045C370 **25/25, 17/17, 36/36 exact**. Full renderer cursor/count and VM vertex color/guard CRT fixture passes. Original standalone callers unverified. |
| [Independent renderer controls](SCENE_RENDERER_CONTROLS.md) | New 0x00406420, 0x00406590 and 0x004066A0 **13/13, 22/22 and 13/13 exact**; one relocation each. Full-renderer preservation and float payload CRT fixture passes. Original standalone callers unverified. |
| [Independent three-dimensional vector operations](CAMERA_VECTOR_OPERATIONS.md) | Four new exact owners, 43/33/23/31 bytes; add and accumulate each 25/25, six/two operand register differences, nonexact. Real CRT reciprocal-rounding, alias, guard and length cases pass. Original standalone callers unverified. |
| [Independent vector arithmetic](SECONDARY_VECTOR_ARITHMETIC.md) | New 0x00406150 **31/31 exact** and 0x004065F0 **22/22 exact**. Natural scale output pointer and rounded XY squared-length return; real CRT alias and single-rounding fixture passes. Original standalone callers unverified. |
| [Independent position access](SECONDARY_POSITION_ACCESS.md) | New 0x00406830 and 0x00407B50 **6/6 exact each**; 0x00406610 **25/25 exact** with the natural output-pointer return. Real CRT pointer identity, result return and aliased vector fixture passes. |
| [Startup infinite-laser steering](SESSION_LASER_STEERING.md) | New 0x0042C260 complete natural C++ owner, cold **390/391**, all 11 linked roles, strict extent rejects. Real geometry, angle, polar and cursor CRT fixture passes. Original standalone caller unverified. |
| [Secondary shot update](SECONDARY_SHOT_UPDATE.md#separate-the-ordered-edge-rejection-paths) | Cold **910/903** (prior cold 917), all 25 roles; ordered edge rejection, field-offset deviation 308 to 269. Thirteen new edge/NaN cases and full CRT fixture pass; strict extent rejects, nonexact. |
| [Session actor update callback](SESSION_ACTOR_RECORD_DRAWING.md#complete-registered-update-callback-0040a1f0) | Full registered 0x0040A1F0 replaces internal 0x0040A20E fragment; **40/40**, both field offsets, three private register differences. Actual pool 256/265; real-CRT outer/inner gate and list/timer fixture pass. Nonexact. |
| [Weighted actor record corner query](SESSION_ACTOR_CORNER_COUNT.md) | New 0x0040D290 **411/407**, all five constant roles; actual four corner captures, rounded opposite edges and ordered width weights. Real-CRT fixture passes; nonexact, original caller unverified. |
| [Upper-line record and actor sweep](SESSION_ACTOR_UPPER_SWEEP.md) | New 0x0040CBE0 **275/275**, nine native fields, eight differing bytes; actual continuation 0x004150C0 **300/300**, six fields, 130 differences. Real-CRT boundary, NaN, phase and successor checks pass. Nonexact. |
| [Global actor circle continuation](SESSION_ACTOR_RECORD_AREA.md#restore-the-global-circle-vector-result-homes) | 0x00414F40 **369/369**, 11 roles, ten fixed offsets; 25 to 20 normalized differing bytes, native 10h frame. Both circle CRT fixtures pass; nonexact. |
| [Session stock acquisition](KNOWLEDGE_BASE.md#recover-the-actual-stock-sound-call-boundary) | **56/56 GrantSessionBomb and 112/112 AddSessionBombFragments exact**, all 5/9 fields, real sound provider and captured stock context. Life pair nonexact 76/76 and 61/64; both CRT fixtures pass. |
| [Frame pulse worker](FRAME_PULSE_WORKER.md) | New 0x0044D190 **158/181**, all 13 roles; thread entry 0x0044D250 **18/18 exact** and start 0x0044D140 **70/70 exact**, two/four fields. Real-CRT pulse and actual base Stop/start fixtures pass. |
| [Selection and timer predicates](SESSION_SELECTION_AND_TIMER_PREDICATES.md) | Seven independent complete Exact owners; new 0x004064E0 and 0x00406740 **15/15 each** (signed inclusive frame tests), previous four timer owners replay. Real CRT all 36 signed frame pairs and object preservation pass. Original standalone callers unverified. |
| [Session reference controls](SESSION_REFERENCE_CONTROL.md) | 0x00406F20 15/15, 0x00406F30 18/18, 0x00406F50 9/9, 0x00406FC0 12/12 and new 0x00409430 **12/12 exact**; one relocation each. Live reference, host and actor-files owners; real CRT owner replacement and null-file fixtures pass. |
| [Distortion record counters](SESSION_DISTORTION_RECORD_COUNTERS.md) | New standalone 0x0040D7F0 and 0x0040D810 **21/21 exact** each; signed counter cap and complete real-CRT record preservation examples pass. Original standalone callers unverified. |
| [DirectInput setup](DIRECTINPUT_SETUP.md#recover-the-two-availability-wrappers-in-the-same-owner-graph) | 0x004318F0 **23/23 exact**, both availability wrappers 0x00451C20 and 0x00451D20 **79/79 exact** (seven fields each). Actual receiver-taking setup 438/440 with all 28 roles and native instance-load scheduling; format call register and joystick gate open. Real CRT independent-owner fixture passes. |
| [Keyboard input variants](KEYBOARD_INPUT_VARIANTS.md) | New 0x004635D0 **825/825 exact** (8 relocations) and 0x00463260 **867/867**, all 10 roles, 174 normalized differences. Original 888-byte global poll remains exact; all three real-CRT input protocols pass. Original callers unverified. |
| [Stage fog tween controls](STAGE_FOG_TWEEN_CONTROLS.md) | Four new source owners: 0x00405F80 **7/7**, 0x00406010 **7/7**, 0x00406080 **11/11 exact**. Setter 0x00405FC0 7/7, one private register byte differs. Real CRT fixture passes. |
| [Stage presentation controls](STAGE_PRESENTATION_CONTROL.md) | New 0x00405650 **65/65 exact**, 0x004056A0 **11/11 exact**, 0x004056B0 39/35 with both release roles. Raw vector copies and real release/lookup CRT fixture pass. Original standalone callers unverified. |
| [Runtime loading start](RUNTIME_LOADING_PRESENTATION_START.md) | New 0x004305A0 **275/281**, all thirteen native roles; 0x00430590 **16/16 exact**, actual Stop. Real-CRT ID publication, missing VM and worker-handle fixture passes. Original callers unverified. |
| [Runtime depth-write helpers](RUNTIME_DEPTH_WRITE.md) | New 0x00430340 and 0x00430380 **54/54 exact each**, 0x004303C0 **34/34 exact**; two fields each. Actual flush and real-CRT live-device/cache fixture pass. Original callers unverified. |
| [Independent raw scene primitives](SCENE_RAW_PRIMITIVES.md) | New 0x0045C4D0 **138/138 exact**, 0x0045C560 and 0x0045C6B0 **336/336 exact each**; all 5/16/16 fields, real-CRT actual batch/state and live renderer/device fixture passes. Original callers unverified. |
| [Scene animation draw dispatcher](SCENE_VM_DRAWING.md#restore-native-dispatcher-extent-through-the-real-outline-caller) | Cold **1264/1264**, native 24h frame/EBX VM, all 57 roles, external deviation 8; strict field manifest rejects. Outline provider **378/375**, native stacked renderer/RET28, all 11 fields, deviation 186 to 12; position **115/115**, 20 differing bytes. Real CRT fixtures and same-graph strip/fan Exact regressions pass. |
| [Session actor record drawing](SESSION_ACTOR_RECORD_DRAWING.md) | New 0x0040A150 **163/151**, all seven roles; six-layer entry 0x0040A130 **25/25** and registered draw callback 0x0040A220 **44/44**, two register differences each. Real-CRT draw fixture passes; nonexact. |
| [Retained item update `0x00425C20`](SECONDARY_ITEM_UPDATE.md) | **5,064/5,072**, complete worker source and three dispatch tables. The cold callback graph has 160/162 absolute fields and 87 calls, missing two release roles and duplicating two event roles. The actual ending pair gives an EDI cursor and ESI angle argument, but the angle loses its aligned frame (149/158). Keep the independent angle recipe exact. Work on the value effect continuation and worker frame `0x84/0x8C`. |
| [`UpdateSecondaryActorState` `0x00413840`](ACTOR_STATE_UPDATE.md#preserve-the-normal-coff-reference-accessor-call-boundary) | Cold **4,654/4,773**, both timer calls and 139/141 roles. Actual normal-COFF reference accessors retain their exact bodies and restore the damage-window owner reads. Two late distortion loads and the aligned frame differ. The 16 live-owner window CRT cases pass; strict extent rejects. |
| [Session host update `0x0041E020`](SESSION_HOST_UPDATE.md) | **3,780/3,976**, all 93 field roles and EDI receiver in the registered graph. The 10-byte callback at `0x0041F8D0` is exact. The aligned worker frame, native timer ABI and local layout remain open. |
| [Retained animation interpreter `0x0041FCC0`](SESSION_HOST_UPDATE.md#read-each-text-height-from-the-packed-instruction) | **4,348/4,468**, all 136 calls and 152 absolute roles, native `0x48` frame, EBP stack child and EDI formatter font. Opcode 25 recovers all four direct signed loads. The real child-lookup control is **4,464/4,468** but loses native frame size; factory, lookup and layout remain open. |
| [Session host overlay `0x0041F040`](SESSION_HOST_DRAWING.md) | **2,045/2,191**, 121/122 field roles, native stack input and alignment with the actual providers; frame `0x44/0x2C`. Overlay and HUD adapters and the 260-byte queued-number formatter are exact; the 125/142-byte EBX-input HUD remains nonexact. |
| [`CreateSecondaryActor` `0x00412990`](ACTOR_CONSTRUCTION.md) | **582/582** in the dispatcher graph, all 14 fields and tables, 14 register-encoding differences. The standalone graph lacks the early ECX save and does not pass linkage validation. Update precedes publication. |
| [`ComputeSecondaryDamage` `0x00439ED0`](SECONDARY_DAMAGE.md#share-the-sustained-shot-timer-predicate) | Cold **1,349/1,438**, all 23 native field roles. Beam and sustained shots share one timed damage gate; the actual state graph also loses its extra timer call. The bottom clip is still folded, and the frame, area cursor and private creation ABI remain open. |
| [Scene factory and publishers](SCENE_ANIMATION_FACTORY.md#match-all-four-publishers-in-the-actual-title-graph) | The actual title graph matches both **123-byte** back publishers and both **118-byte** front publishers. The general creator, caller-specific publisher registers, and publication release tails remain open in the large dispatcher. |
| [Curve laser rectangle area](LASER_AREA.md#recover-a-single-return-path-and-test-the-rectangle-protocol) | New complete `0x0042D9C0` slot+18 source, **1,336/1,336** in the resumed diagnostic with 44/44 field roles. 41 field offsets and frame `0x13C/0x144` remain open; no cold receipt or exact promotion. Both focused lock modes pass. |
| [Straight laser rectangle areas](LASER_AREA.md#restore-the-shared-sampling-vector-and-first-length-test) | Newly sourced line `0x00429BC0` **1,541/1,583**, 38/39 native roles; infinite `0x0042B1D0` **1,392/1,395**, 39/39 roles in the final selected cold graph. Both source fixtures pass; no exact promotion. |
| [Laser list callbacks](SECONDARY_EFFECTS.md#recover-the-live-removal-links-and-rounded-timer-threshold) | Draw traversal `0x004283A0` and callback `0x00428430` are exact (45/25 bytes). Update worker `0x00428270` **292/296**, wrapper `0x004283D0` **87/92**, all six field roles each in the cold update graph. +60 flags, live removal links and rounded 0.99f boundary recovered; focused fixture passes. |
| [Infinite laser update and commands](LASER_FAMILY_INITIALIZATION.md#preserve-ordered-live-position-accesses) | Cold `0x0042ADA0` **852/852**, all 27 native linked fields at exact offsets. Strict differing bytes 67 to **7**, all within the first x87 velocity product; ordered position publication and phase load recovered. Full real CRT fixture passes; nonexact. |
| [Line laser update](LASER_LINE_INITIALIZATION.md#retain-the-single-control-redispatch-entry) | Newly sourced `0x00429610` **1,206/1,233** in selected cold graph; all 12 native indirect call sites and 30/32 linked roles. Single live decoder loop, separate settings limit, timer/contact/VM fixture pass; frame alignment and two fields remain open. |
| [Curve laser update and drawing](LASER_FAMILY_INITIALIZATION.md#curve-family-node-update-0042c770) | New complete `0x0042C770` **1,278/1,327**, 27/29 linked roles; `0x0042CCA0` **918/911**, 39/39 roles. Both cold graphs and focused history/strip fixtures pass compilation and source protocols; strict extent rejects. |
| [Line and curve packed commands](LASER_FAMILY_INITIALIZATION.md#line-and-curve-packed-command-decoders-00428b00-0042d030) | New complete `0x00428B00` **1,596/1,604**, `0x0042D030` **1,684/1,712**, 22/23 and 23/24 external roles plus seven local switch fields each. Native selector maps and focused real-CRT protocols pass; strict extent rejects. |
| [Line and curve vector controls](LASER_FAMILY_INITIALIZATION.md#recover-vector-control-temporary-storage) | `0x00429520` / `0x0042D890` both **231/231**, all five native field offsets, six differing bytes in X addition load order. Selected aligned scalar and focused fixture pass; not exact. |
| [Curve turn control](LASER_FAMILY_INITIALIZATION.md#match-the-curve-turn-control) | `0x0042D800` exact **137/137** bytes, five bound fields; immediate angle store/live reload and captured speed. Existing 57-byte wait control replays exactly, focused fixture passes. |
| [Rectangle list service](LASER_AREA.md#protected-rectangle-list-service-0x004285f0) | `0x004285F0` now exact: full cold 114-byte owner, one bound DIR32, zero differences. Both vectors, state/byte gate, captured successor, protected virtual dispatch and return sum recovered. Focused list fixture passes. |
| [Session owner rectangle sweep](LASER_AREA.md#session-owner-rectangle-sweep-chain-0040cd00-004151f0-0046abe0) | New exact `0x0046ABE0` 119 bytes, seven linked fields. Record `0x0040CD00` **273/273**, nine roles; secondary actor `0x004151F0` **328/331**, all seven native roles after expanding the actual counter arithmetic. Both workers nonexact; focused whole sweep protocol passes. |
| [Session 43C4 sweep mesh](LASER_AREA.md#session-43c4-sweep-mesh-update-0046a970) | New `0x0046A970` **559/590**, 25/28 linked roles; `0x0046A5F0` **888/891**, 38/39 ordinary roles and generated EH entry. Actual mesh/reset/random/expiry and initialization source fixtures pass both lock modes; neither exact. |
| [Additional 43C4 sweep wrappers](LASER_AREA.md#time-expanding-and-full-playfield-rectangle-wrappers-00407a30-00408c30) | New expanding `0x00407A30` **170/167**, 9/9 roles; full `0x00408C30` **112/117**, 5/7 roles; circles `0x00408510` **108/111**, 6/6 roles. All focused source protocols pass; nonexact. |
| [Mode 2/3 startup and update](LASER_AREA.md#mode-2-and-mode-3-startupupdate-00407010-004072d0-00407780-00407950) | Triple sweep `0x00407580` exact **384 bytes**, 23 roles. Four new mode owners `0x00407010`, `0x004072D0`, `0x00407780`, `0x00407950` selected cold **624/703**, **171/194**, **412/457**, **106/106**, all external roles bind. Mode 3 update has all six native field offsets, four register-encoding differences after preserving the variable event adapter. Fixture passes; nonexact. |
| [Mode 1 record and owner chain](LASER_AREA.md#mode-1-eight-record-motion-00407b80) | Six new owners: motion `0x00407B80` **786/798**, lifetime **405/392**, **178/190**, startup/update/exit **452/433**, **502/518**, **137/138**. All native linked roles bind; focused motion/lifetime/owner fixtures pass. Nonexact. |
| [Mode 4/5 update and expanding circle](LASER_AREA.md#mode-45-update-00408b90-00408f00) | Newly mapped `0x00408B90` **112/112**, all seven native field offsets, four ID register-encoding differences; `0x00408F00` **764/765**, all 47 fields; `0x00409220` **154/157**, all twelve fields. Selected cold and real-CRT fixtures pass; private ABI/layout remains open; nonexact. |
| [Mode 4/5 startup](LASER_AREA.md#mode-45-startup-004089c0-00408cb0) | Newly mapped `0x004089C0` **429/460**, all 26 roles; `0x00408CB0` **524/584**, all 36 roles. Both selected cold builds and real-CRT startup fixtures pass; nonexact. |
| [Laser initialization](LASER_LINE_INITIALIZATION.md) and [factory/boundary](LASER_CONSTRUCTION.md) | Line Slot04 **758/758**, 16 roles, 12 native offsets; integrated preserving binder still stacks the file argument. Factory **207/208** with a stacked settings pointer instead of native EDI. Slot40 **691/677** standalone, **701/677** in the dispatcher. All are nonexact. |
| [Actor record transformations](ACTOR_RECORD_TRANSFORMS.md) | Mesh conversion `0x0041B1C0` **716/720** (prior 708), all 21 external roles and 12 local fields; corrected native distance rounding and wide radius, recovered EAX sound ID and memory loop decrement; motion `0x0041AE20` **446/452**, all eight roles and native reference-motion interval. Both focused real-CRT fixtures and cold builds pass; strict extents reject. |
| [Explicit-owner circle cleanup](SESSION_ACTOR_RECORD_AREA.md#explicit-owner-circle-pair-0040ce20--00415340) | New record sweep 0x0040CE20 **320/318**, ten native roles; actual 0x00415340 continuation **369/369 exact**, all eleven fields. Source fixture passes. |
| [Secondary beam update](SECONDARY_SHOT_BEAM_UPDATE.md) | New 0x0043A6B0 **332/331**, all 16 roles, 13 exact field offsets, native EDX input; actual event/lookup/sound queue fixture passes. Final incremental diagnostic, cold receipt pending; nonexact. |
| [PBG named resource read](PBG_RESOURCE_READ.md) | New 0x0044C230 **218/218 exact**, all 11 fields; 0x0044C310 **197/202**, all ten roles. Actual archive/disk/memory-file real-CRT fixture passes; size wrapper nonexact. |
| [PBG Win32 resource memory open](PBG_RESOURCE_READ.md#win32-rcdata-memory-file-opener-0044d020) | New 0x0044D020 **169/169**, eight native relocation roles, two shifted field offsets; real Win32 RCDATA copy/reopen/missing-resource fixture passes. Nonexact. |
| [Sound Test menu](SOUND_TEST_MENU.md) | Update **381/376** and adapter **10/7** nonexact; drawing **208/208** and draw adapter **10/10** exact. Newly recovered lifetime: constructor **142/142**, 14 differences; registration **195/195**, destructor **260/260**, factory **68/68** all exact. Real-CRT full menu and chain lifecycle fixture passes both lock modes. |
| [Interleaved animation strip texture writers](ANIMATION_STRIP_TEXTURE.md) | New 0x0045C150 and 0x0045C260 **264/264 exact each**, no linked fields; real-CRT odd/even count, reversed span and position sentinel fixture passes. Original callers unverified. |
| [Runtime launch context](RUNTIME_LAUNCH_CONTEXT.md) | New 0x00451530 **353/344** (all 18 roles), shortcut 0x004517A0 **264/274** (all 11 roles, one extra cookie check); actual caller, real COM and Win32 child fixture pass. Nonexact. |
| [Four-color transition gradient](SCENE_TRANSITION_GRADIENT.md) | New 0x00452140 **517/517 exact**, all 14 linked fields; independent colors, native live D3D state and pending-batch fixture pass. |
| [Scoped GDI font drawing](TEXT_SURFACE_FONT.md) | New 0x0044D420 **248/111**, temporary wrapper 0x0044DD70 **221/222**, drawing 0x0044DE50 **506/525**; actual caller and all eight/six wrapper/drawing field roles. Real-CRT/GDI pixel fixture passes; nonexact. |
| [Text workspace surface transfers](TEXT_SURFACE_TRANSFER.md) | New read/write/blend owners 0x0044E060 **201/201**, 0x0044E130 **205/217**, 0x0044E210 **658/657**. Native memcpy roles and three pixel-format loops recovered; real-CRT COM/expected-byte fixture passes. All nonexact. |
| [Reference emitter motion](REFERENCE_EMITTER_MOTION.md) | Newly sourced orbiting 0x00438D70 **255/255**, trailing 0x00438E80 **465/495**; ten and 19/20 linked roles in the actual adapter caller graph; trailing native aligned frame recovered. Real-CRT motion fixture passes; neither exact. |
| [Rotated reference contact geometry](SECONDARY_CONTACT_GEOMETRY.md#in-place-vector-reuse-and-aligned-angle-storage) | Newly sourced segment-only `0x00437D00` **557/555** and centered owner `0x00437F30` **682/674**; all 5/6 external fields, aligned prologues, real-CRT geometry and transition-gate fixture. Native 34h frame and x87 scheduling remain open; neither exact. |
| [Replay pause drawing](REPLAY_PAUSE_DRAWING.md#recover-the-native-keyboard-loop-and-live-score-bank) | New full menu draw `0x00432260` **1161/1169**, all 64 external roles and six local fields; selector map and first two case lengths agree. Keyboard `0x004320F0` **362/362**, all 19 field offsets and five register-encoding differences. Both selected cold and real-CRT fixtures pass build/state; neither exact. The 7-byte registered draw adapter is exact. |
| [Session record tick](SESSION_ACTOR_RECORD_TICK.md) and [decoder](SESSION_ACTOR_EMISSION.md) | Tick **1,630/1,586** with 56 fields/30 calls. Decoder **2,948/2,932** in the selected `/GS-` graph. Live redispatch and many workers are implemented; frame, private registers, stores and branch placement remain open. |

Related accepted checkpoints include the 62-byte camera selector, 228-byte
positioned script binder, 185-byte preserving binder, 35-byte damage position
translator, 1,228-byte script viewer update and
[142-byte script scheduler](SCRIPT_CALLS.md#scheduler-caller-context). The
[96-byte timer offset](STAGE_DRAWING.md#exact-timer-offset-at-00464a20) also
matches as support in the cold animation VM, actor state, and retained
interpreter graphs. It is distinct from the assignment provider
`SetStageTimer` in the event-timer split. The canonical scheduler graph
uses the actual actor-state parent and interpreter.
The selected camera graph uses real variable-renderer flush callers; the
dispatcher still specializes its sole constant-input call. The seven-byte `0x0044A860` ending update callback
is exact, not an inventory gap; see [the ending update](SECONDARY_ENDING_SPAWN.md).

The host update graph has all native field roles. Its now-sourced child at
`0x0041FCC0` has native case order and the complete call roster, but the
local placement and helper ABIs still differ. The 32-byte alternate
parent at `0x0041FCA0` is exact in its own
normal-interpreter/real-timer graph, not a match for the interpreter. The native
selector maps, wait behavior and completion setup are in
[the host update notes](SESSION_HOST_UPDATE.md). Replay the accepted host
callback only if its selected source or producer graph changes.

There are three well-bounded places to resume. Choose one per package:

- **Actor dispatcher:** work on 263/272's shared release continuation and
  the real publisher caller graph. Read the reviewed inbound sites and
  rejected controls before changing a caller or sharing a stack slot.
- **Animation VM:** preserve the selected raw offset copy, secondary bitfield
  join, generated-mode reload, event call and field roster. Recover the D4h
  frame and private register placement against the complete native body; the
  frame-only rounded-position variant grows the owner and is not selected.
- **Script interpreter:** preserve the direct assignments and both opcode-84
  pushes. Recover DL tag placement and low operand homes. The
  [frame helper](SCRIPT_CALLS.md#th12-frame-metadata) now stores raw caller
  metadata; its native per-argument shift and stack skip are still open.

The [roadmap](RE_ROADMAP.md), [topic index](README.md) and
[knowledge base](KNOWLEDGE_BASE.md) cover other owners.

## Resume and replay only affected owners

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
```

Use one selected unit after an actual change. For example, the expected result
for the unchanged dispatcher is a strict extent rejection, not a new match:

```bash
scripts/repo-python scripts/build-match-unit.py --unit execute-secondary-actor-instruction
scripts/repo-python scripts/compare-linked-function.py --unit execute-secondary-actor-instruction
```

For retained-item worker changes select `update-secondary-item-pool` and run
`scripts/repo-python scripts/test-secondary-item-update.py`. Treat the standalone
ending angle, callback registration, and the diagnostic graph with the actual
ending providers as distinct comparisons.

For damage changes select `compute-secondary-damage`, run
`scripts/repo-python scripts/test-secondary-damage.py`, and use the manifest to
find affected consumers. `update-script-viewer-with-factory` is the accepted
viewer recipe that binds the real creator. Use `scripts/replay-exact-units.py`
with explicit `--unit` selectors for affected accepted owners. Do not replay a
cohort just because a header is shared. The normal-COFF comparator is
`scripts/compare-coff-function.py`; use the comparator declared by the recipe.
Run `verify-toolchain.py --execute` after setup or compiler/Wine changes, not as
an ordinary documentation check.

Do not edit producer inputs during a run, refresh receipts without a producer,
copy target bytes into source, or add fake ABI parameters or padding. Keep
compiler/analyzer work serialized at low priority, one CPU and bounded Java
heap. Use the existing Ghidra project (`ghidra.py check`); initialize only if
missing. Read [shared tools](SHARED_TOOLS.md) before changing environment state.

## Transfer and storage

This transfer removed `build/` and private experiment outputs under the
[artifact policy](RE_ARTIFACTS.md), after the selected replays and fixtures
finished. Missing receipts are expected; recreate only the next selected
family. Do not omit `--unit` merely to restore caches. Historical
report paths in topic notes refer to earlier runs. The target, game, manuals,
analyzer project, toolchain, operational Java state and both Wine prefixes
remain private and in place. Commits remain local unless the operator
explicitly authorizes a push. Ask for the incoming agent's commit prefix if
none was assigned.

Replay USER header: [0043C910](REPLAY_USER_BLOCK.md) cold exact, with 256-pattern real CRT fixture.

Replay slot writer 43BC10: [native initial summary state and typed disk boundary](REPLAY_MENU_SLOT_SAVE.md#recover-the-native-initial-summary-state-and-typed-disk-boundary); 16 CRT cases and six actual-file integration round trips pass, incremental diagnostic 1880/1856, 93/93 fields, 1216 differences, first eleven field offsets and 11Ch stack frame restored. Captured packed length preserved across both ciphers and file writes; later offsets regress, not exact. Next selected cold command: `scripts/repo-python scripts/build-match-unit.py --unit save-replay-menu-slot`.

Independent replay timestamp conversion 0043C900: [cold 10/10 exact](REPLAY_LOCAL_TIME.md), one CRT call field; eight real CRT timestamp cases pass. Original standalone caller unverified.

Independent replay timestamp capture 0043C9A0/0043BBE0: [cold 10/10 and 44/44 exact](REPLAY_TIMESTAMP.md), four native linked fields; actual CRT clock and five selection/guard cases pass. Original standalone callers unverified.

- Independent [score recording cleanup](SCORE_RECORDING_CLEANUP.md):
  0043D020/0043D0B0/0043D100 cold exact 45/45, 76/76 and 56/56;
  real CRT buffer combinations, deletion order, null and guard cases pass.
  Standalone original callers remain unverified.

- Independent [replay presentation queries](REPLAY_INDEPENDENT_PRESENTATION.md):
  0043AE40/0043BAE0 cold exact 9/9 and 53/53; seven float payloads and
  900 signed-frame/input/mode/flags CRT cases pass. Standalone callers unknown.

- Independent [replay session construction and deletion](REPLAY_SESSION_INDEPENDENT_LIFETIME.md):
  0043AE50 and 0043B6D0 cold exact 45/45 and 18/18; separate /Ob0 actual
  constructor and /Ob1 deleting graphs, real CRT lifetime fixture passes.
  Standalone callers remain unverified.

- Independent [animation VM offset controls](SCENE_ANIMATION_OFFSET_CONTROLS.md):
  0043E340/0043E350 cold exact 13/13 each; real CRT 90 payload/flag/axis
  combinations pass. Standalone original callers remain unknown.

- [Replay slot reader exact closure](REPLAY_MENU_SLOT_READ.md): 0043C350
  cold 441/441, all 18 linked fields, zero differences. Independent
  allocation and cipher-size captures remove the last six register
  differences; all 14 CRT reader cases pass. The previously interrupted integrated replay-menu-file fixture was subsequently
  completed; six actual-file codec round trips pass.

- [Score workspace reader capture recovery](SCORE_RECORDING_WORKSPACE.md#capture-the-live-decoder-inputs-and-chunk-extent):
  0043D140 diagnostic 388/405, all eight fields, 274 differences
  (previous 286), ten real CRT reader cases pass. Cold selected
  reader and dependent writer comparisons remain open.

- [Independent session settings controls](SESSION_SETTINGS_CONTROLS.md):
  all ten cold exact (89 bytes); ordinary member functions restore the
  seven scalar setters' EAX receiver/ECX value. Both scaled-setter fields
  bind; real CRT full-storage/guard fixture passes 113 cases.

- Independent [runtime session start queries](RUNTIME_SESSION_START_QUERIES.md):
  004230C0/00423220/00423230 cold exact 4/4, 6/6 and 12/12; real CRT
  signed mode and global word patterns pass. Original callers unknown.

- [Independent session resource flag controls](SESSION_RESOURCE_FLAG_CONTROLS.md):
  004230E0, 00423100/20/40/60 cold exact 23/19/22/12/8 bytes;
  242 CRT cases pass, no standalone original callers recovered.

- [Stage destructor exact closure](STAGE_LIFECYCLE.md#exact-closure-capture-the-document-and-reload-the-released-slot):
  00402CC0 strict cold 603/603 with all 47 fields, four former register
  differences eliminated. Actual CRT lifecycle fixture passes; constructor 186/186 and creator
  159/159 pass cold exact regressions. Sibling initializer remains 625/630;
  separate large resource-context recipes not rebuilt.

- [Independent menu selection controls](MENU_SELECTION_CONTROLS.md):
  six strict cold exact owners, 68 bytes and two movement call bindings;
  40 real CRT cases pass. Lower MoveMenuSelection remains nonexact.

- [Stage initializer exact closure](STAGE_LIFECYCLE.md#exact-initializer-closure-retain-the-dynamic-registration-priority):
  00402A40 cold 630/630, 21/21 fields, zero differences. Dynamic chain
  registration input restores the missing native priority load in
  the small lifecycle graph. The destructor's exact graph is unchanged;
  larger resource graphs remain open.

- [Stage loader exact closure](STAGE_LIFECYCLE.md#exact-loader-closure-capture-allocation-and-live-copy-inputs):
  004044F0 strict cold 297/297, 11/11 fields, zero differences.
  Changed-loader CRT lifecycle fixture passes. Other selected graphs
  include the loader as support and require refreshed receipts.

- [Independent VM appearance controls](SCENE_ANIMATION_APPEARANCE_CONTROLS.md):
  00402330/40/50/60 cold exact 45 bytes in total; 387 real CRT cases
  pass. Original standalone callers remain unverified.

- [Independent Stage lifetime and loader entries](STAGE_SCENE_INDEPENDENT_LIFETIME.md):
  00402FE0/00403000/00403EF0 cold exact 53 bytes in total, all five
  linked fields. Five added real CRT Stage lifecycle cases pass.

- [Scene VM primitive capture recovery](SCENE_VM_DRAWING.md#scope-primitive-parameters-and-capture-the-live-parent):
  0045C900 diagnostic 1264/1264, all 57 roles, 415 differences (was
  425), external offset deviation 8. Six added CRT shape capture
  cases pass. Fresh selected cold graph reproduces the diagnostic; strip
  294/294 and fan 246/246 exact regressions pass.

- [Independent sound-test menu deleting entries](SOUND_TEST_MENU_INDEPENDENT_LIFETIME.md):
  0043D830/0043D850 cold exact 18/18 each; all four genuine linked
  fields, six real CRT lifecycle cases including guarded null release.

- [Independent actor popup lifetime](ACTOR_POPUP_INDEPENDENT_LIFETIME.md):
  0043DAF0/0043DB30/0043DDD0 cold exact 58/7/18, all five linked
  fields. Actual parent/slot construction and deletion tests pass.

- [Independent scene VM geometry](SCENE_VM_INDEPENDENT_GEOMETRY.md):
  00402380/00402480/004024D0 cold exact 13/52/8 bytes; real CRT
  matrix, tween and sprite guard/preservation cases pass.

- [Main runtime reset presentation recovery](RUNTIME_MAIN_LOOP.md#retain-the-reset-option-byte-and-presentation-publication):
  0044F560 retained-provider diagnostic 2115/2117 (was 2128),
  1973 differing positions (was 2007), 204 candidate fields and
  202 role-bound, native aligned 12Ch frame. 128 actual helper CRT
  cases pass. Fresh selected cold graph reproduces these metrics; strict
  extent rejects the two-byte gap.

- [Independent frame clock and power owners](FRAME_CLOCK_INDEPENDENT.md):
  00450020/004509C0 cold exact 62/124 bytes, all 16 fields.
  Eleven actual CRT source cases pass; API observers avoid changes
  to host settings. Standalone original callers remain unknown.
