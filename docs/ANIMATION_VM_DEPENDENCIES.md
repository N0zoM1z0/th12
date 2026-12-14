# Animation VM dependency register

R00 is complete for the first animation VM group.
[R02 B](ANIMATION_VM_EXECUTION.md) now supplies the complete interpreter, passing
source examples and actual helper-context replays. Its source gate passes with
explicit exact frontiers. [R02 C](ANIMATION_CONSUMERS.md) now passes actual
consumer integration; **R03 A renderer state/buffer submission** is next.
The rows below retain the scoped dependency assignments and their later owners.
[R02 A](ANIMATION_VM_ARGUMENTS.md) supplies all four argument/destination owners:
three exact owners and a float-reader precision/code-generation frontier.
[R01 C](GENERATED_ANIMATION.md) supplies the polar/generated-storage group,
including the now tracked draw callback: two exact polar owners and three
documented creation/update/draw frontiers.
[R01 B](ANIMATION_VM_TWEEN_SETUP.md) supplies all six initializers: three exact
and three documented code-generation frontiers.
[R01 A](ANIMATION_VM_TIMERS.md) now supplies both timer owners with complete
cold exact comparisons. The analysis observations below describe the R00 state;
current source and acceptance states take precedence in the ledgers. This
register identifies actual owners, native interfaces, data aliases and remaining providers required
by `00455630`; it does not implement them or grant source/exact credit.
[Architecture](ARCHITECTURE.md#startup-and-storage-roots) records the associated
startup, initializer, storage and vtable roots. [The roadmap](RE_ROADMAP.md)
remains the batch order, and CSV/TOML ledgers remain the acceptance authority.

## Evidence and owner coverage

The original Japanese 1.00b target and pinned tool identities were checked before
analysis. All local Ghidra runs were read-only, without auto-analysis, and passed
full mapped-text attestation. Independent Capstone 5.0.6 traversal checked the
canonical PE bytes and guarded table destinations. No maintained source, recipe,
ledger, analyzer function definition or target byte changed.

| Owner | Complete extent | Reachable instructions | Code bytes | Table and map bytes | Alignment bytes |
| --- | --- | ---: | ---: | ---: | ---: |
| `00455630` | `00455630..004588EF` | 3461 | 12538 | 448 | 6 |
| `004551B0` | `004551B0..004553E7` | 143 | 462 | 104 | 2 |
| `004553F0` | `004553F0..004554C2` | 33 | 138 | 71 | 2 |
| `004554D0` | `004554D0..00455571` | 29 | 95 | 66 | 1 |
| `00455580` | `00455580..004555E7` | 17 | 62 | 40 | 2 |

The VM has 271 direct CALL sites targeting 40 distinct entries and three indirect
CALL sites. All direct targets agree with the analyzer's callee set; the native
byte count and call-site enumeration are independent checks. All code bytes,
private tables/maps and alignment above are accounted for, with no external
interior reference in the mapped reference set. The integer argument reader has
four fixed tail jumps to `004931E0`, counted separately from CALL sites.

The main table is `00458730`, with 112 entries through `004588EF`. A signed
16-bit opcode is incremented before the unsigned `<=111` guard, so table indexes
represent opcode values -1 through 110. Repeated/default destinations are
retained; table size is not a claim of 112 distinct implemented operations.
Instruction +2 is the unsigned byte length, +4 the signed time, and +6 the
argument/reference flag word. R02 B confirms high bits 100h/200h in opcode 100
at `004567B0`/`004567CD`; most other arms test only its low byte. The time gate compares the instruction's signed
time with VM +6C. R02 must implement every native dispatch arm and exit.

The helper tables are `00455380`/26 entries, `0045547C`/12 entries with byte map
`004554AC`/23 bytes, `00455530`/11 entries with byte map `0045555C`/22 bytes,
and `004555C0`/10 entries. Raw table values and every bounded map byte were
checked against instruction boundaries and the actual dispatch destinations.

## Every direct VM dependency

The source column describes current ledger state, not a cold replay performed
in R00. Existing exact contexts stay intact. Frontier source can be reused only
with its documented native interface; source presence does not resolve its
code-generation differences. Missing entries below remain unmapped owners.

| Native entry | VM CALL sites | Provider | Current source or next package |
| --- | ---: | --- | --- |
| `00405900` | 3 | StepStageVectorTween | [StageTween.cpp](../src/StageTween.cpp); exact ledger; `step-stage-vector-tween` |
| `00406170` | 1 | SecondaryScriptCosine | [SecondaryScriptMath.cpp](../src/SecondaryScriptMath.cpp); exact ledger; `script-cosine` |
| `00406340` | 3 | Reset vector-tween timer at receiver +30 | [AnimationVmTimers.cpp](../src/AnimationVmTimers.cpp); exact ledger; **R01 A complete** |
| `00406680` | 1 | SecondaryScriptSine | [SecondaryScriptMath.cpp](../src/SecondaryScriptMath.cpp); exact ledger; `script-sine` |
| `004067E0` | 4 | SetStageTimer | [StageTween.cpp](../src/StageTween.cpp); exact ledger; `set-stage-timer` |
| `0040D660` | 1 | AnimationRandomRange | [AnimationRandom.cpp](../src/AnimationRandom.cpp); exact ledger; `animation-random-range` |
| `00425790` | 1 | Configure VM tween at +1AC | [AnimationVmTweenSetup.cpp](../src/AnimationVmTweenSetup.cpp); exact ledger; **R01 B complete** |
| `004317D0` | 1 | CameraTangent | [CameraMath.cpp](../src/CameraMath.cpp); exact ledger; `camera-tangent` |
| `0043ADB0` | 1 | Negate integer offset and delegate to the timer offset service | [AnimationVmTimers.cpp](../src/AnimationVmTimers.cpp); exact ledger; **R01 A complete** |
| `00454B80` | 2 | BindAnimationSprite | [AnimationSpriteBinding.cpp](../src/AnimationSpriteBinding.cpp); exact ledger; `bind-animation-sprite` |
| `004551B0` | 92 | Read float argument/reference value | [AnimationVmArguments.cpp](../src/AnimationVmArguments.cpp); source frontier; **R02 A complete** |
| `004553F0` | 78 | Read integer argument/reference value | [AnimationVmArguments.cpp](../src/AnimationVmArguments.cpp); exact ledger; **R02 A complete** |
| `004554D0` | 15 | Resolve float destination pointer | [AnimationVmArguments.cpp](../src/AnimationVmArguments.cpp); exact ledger; **R02 A complete** |
| `00455580` | 13 | Resolve integer destination pointer | [AnimationVmArguments.cpp](../src/AnimationVmArguments.cpp); exact ledger; **R02 A complete** |
| `004555F0` | 4 | SetAnimationUv | [AnimationDrawingMath.cpp](../src/AnimationDrawingMath.cpp); exact ledger; `set-animation-uv` |
| `004589E0` | 2 | StepAnimationIntVectorTween | [AnimationTween.cpp](../src/AnimationTween.cpp); source frontier; `step-animation-int-vector-tween` |
| `00458CF0` | 2 | StepAnimationIntScalarTween | [AnimationTween.cpp](../src/AnimationTween.cpp); source frontier; `step-animation-int-scalar-tween` |
| `00458E40` | 2 | StepAnimationFloatPairTween | [AnimationTween.cpp](../src/AnimationTween.cpp); source frontier; `step-animation-float-pair-tween` |
| `00459100` | 2 | StepAnimationFloatScalarTween | [AnimationTween.cpp](../src/AnimationTween.cpp); exact ledger; `step-animation-float-scalar-tween` |
| `004592B0` | 2 | ResetAnimationScalarTweenTime | [AnimationTween.cpp](../src/AnimationTween.cpp); exact ledger; `reset-animation-scalar-tween-time` |
| `004594B0` | 4 | Compute a float pair using FSINCOS and radius | [Generated animation](GENERATED_ANIMATION.md); exact ledger; **R01 C complete** |
| `00459530` | 1 | Configure VM tween at +1E8 | [AnimationVmTweenSetup.cpp](../src/AnimationVmTweenSetup.cpp); exact ledger; **R01 B complete** |
| `004595C0` | 1 | Configure VM byte scalar tween at +270 | [AnimationVmTweenSetup.cpp](../src/AnimationVmTweenSetup.cpp); exact ledger; **R01 B complete** |
| `00459640` | 1 | Configure VM color-triple tween at +224 | [AnimationVmTweenSetup.cpp](../src/AnimationVmTweenSetup.cpp); source frontier; **R01 B complete** |
| `00459830` | 1 | Configure VM color-triple tween at +E8 | [AnimationVmTweenSetup.cpp](../src/AnimationVmTweenSetup.cpp); source frontier; **R01 B complete** |
| `004599B0` | 2 | Configure VM byte scalar tween at +134 | [AnimationVmTweenSetup.cpp](../src/AnimationVmTweenSetup.cpp); source frontier; **R01 B complete** |
| `0045CDF0` | 2 | BuildAnimationQuadForMode | [AnimationGeometryMode.cpp](../src/AnimationGeometryMode.cpp); source frontier; `build-animation-quad-for-mode` |
| `0045D9A0` | 1 | Replace generated storage and install update/draw callbacks | [Generated animation](GENERATED_ANIMATION.md); source frontier; **R01 C complete** |
| `00461720` | 5 | CreateRelatedSceneAnimationVmId | [SceneAnimationRelations.cpp](../src/SceneAnimationRelations.cpp); source frontier; `create-related-scene-animation-vm-id` |
| `00461840` | 2 | CreateInheritedSceneAnimationVmId | [SceneAnimationRelations.cpp](../src/SceneAnimationRelations.cpp); source frontier; `create-inherited-scene-animation-vm-id` |
| `00461C50` | 2 | ClearMissingAnimationId | [AnimationVmBindingOps.cpp](../src/AnimationVmBindingOps.cpp); exact ledger; `clear-missing-animation-id` |
| `00464440` | 4 | RandomNext32 | [Random.cpp](../src/Random.cpp); exact ledger; `random-next32` |
| `00464640` | 6 | AddAngles | [AngleMath.cpp](../src/AngleMath.cpp); exact ledger; `add-angles` |
| `004646E0` | 1 | NormalizeAngle | [AngleMath.cpp](../src/AngleMath.cpp); exact ledger; `normalize-angle` |
| `00464A20` | 1 | AddStageTimerOffset | [StageTimerOffset.cpp](../src/StageTimerOffset.cpp); source frontier; `add-stage-timer-offset` |
| `0046D04A` | 2 | CRT `_malloc`, cdecl stack byte count; EAX pointer | Pinned library provider; binding audit, no new exact claim |
| `004931E0` | 1 | CRT `__ftol2_sse`, x87 input; EAX converted word used here | Pinned library provider; binding audit, no new exact claim |
| `004933CA` | 2 | CRT `__CIfmod`, two x87 inputs/result | Pinned library provider; binding audit, no new exact claim |
| `00493440` | 1 | CRT `__CIacos`, x87 input/result | Pinned library provider; binding audit, no new exact claim |
| `00493590` | 1 | CRT `__CIatan`, x87 input/result | Pinned library provider; binding audit, no new exact claim |

This accounts for 21 source-mapped targets, five CRT targets and fourteen missing
targets. The four argument helpers are part of R02 A; the other ten missing
entries are R01 prerequisites. The VM itself has no direct file I/O, device,
input, clock-query or Win32 CALL. Its resource/file and locking paths are through
already identified binding/factory services, so broad reconstruction of those
subsystems is not a prerequisite for this package.

The float argument reader additionally calls `004645B0`, `004645E0` and
`00410920`: `AnimationRandomUnit`, `AnimationRandomSignedUnit` and
`AnimationRandomSignedRange` in `AnimationRandom.cpp`, all mapped exact owners.
Its other two dependencies (`RandomNext32` and `__ftol2_sse`) already appear
above. The remaining argument readers add no new external provider.

The generated-storage service adds this small closure:

| Edge | Provider and required handling |
| --- | --- |
| `0045D9A0 -> 0046C941` | Real CRT free; old +478 storage is freed and cleared before the new allocation. |
| `0045D9A0 -> 0045DF50` | Missing second physical FSINCOS pair helper; R01 C. Same code shape as `004594B0` does not merge ownership. |
| `0045D9A0` stores `0045DCD0` at VM +488 | Complete [R01 C source](GENERATED_ANIMATION.md); 604/598-byte frontier, ECX VM, EAX zero; calls `0045DF50`. |
| `0045D9A0` stores `0045DF30` at VM +48C | Now registered/reviewed with complete [R01 C source](GENERATED_ANIMATION.md); `0045DF30..0045DF49`, 29/26-byte frontier; ECX VM, EAX zero. |
| `0045DF30 -> 0045C800` | Existing `DrawSceneAnimationVertexFan` source frontier in `SceneAnimationVmDrawing.cpp`; VM in EAX, stack renderer/vertex pointer/count, RET12. The callback supplies current `g_RenderBatch`, VM +478 and count 33. |

The creator allocates `4B0h` bytes and publishes that pointer at +478 without a
new null guard. Its update/draw callbacks are consumed by the existing
`SceneAnimationUpdate.cpp` and `SceneAnimationLayerDrawing.cpp` protocols.
Remaining device behavior of the draw provider belongs to R03; it is not
replaced by a successful no-op to close R01 C.

## Native ABI contracts

These are observed machine interfaces, not proposed fake C++ calling conventions.
Natural C/C++ declarations and genuine callers must recover the compiler context.

| Owner | Inputs and result | Native evidence |
| --- | --- | --- |
| `00455630` | Stack VM pointer; EAX status; RET4 | Entry `45563F` loads [EBP+8] into EDI. Callers push the VM. Terminal/absent-instruction paths yield 1; ordinary/disabled paths yield 0. |
| `004551B0` | EAX VM, stack float value; ST0 result retaining full integer precision; RET4 | `4551B0..4551B9` loads the float, captures EAX and converts a duplicate for selector lookup. VM call `45586F` supplies both real inputs. |
| `004553F0` | ECX VM, EAX integer value; EAX value; RET | Example `4556EA..4556EC`; float-cell arms tail to `4931E0`. |
| `004554D0` | ESI VM, EDI pointer to float argument; EAX destination pointer; RET | `457248..45724D` supplies both registers; unmatched selectors return the original pointer. |
| `00455580` | EDX VM, EAX pointer to integer argument; EAX destination pointer; RET | `4556D5..4556DB`; unmatched selectors preserve the original pointer. |
| `00406340` | EAX tween base; RET | Resets timer words +30/+34/+38, initializes scale +3C/flags +40 when needed, leaves previous=-1. Native call example `45672E`. |
| `0043ADB0` | EAX signed integer amount, ESI timer; RET | Integer NEG, signed x87 conversion, stack float passed to `AddStageTimerOffset`; call example `45643B`. |
| `00425790` / `00459530` | EAX VM, EDX initial pair pointer, ECX target pair pointer; stack duration and byte mode; RET8 | Calls `456C79`/`456CF4`; write tween bases +1AC/+1E8 and timers +1CC/+208. |
| `00459640` / `00459830` | EAX VM, EDX initial color-byte pointer, ECX target color-byte pointer; stack duration and byte mode; RET8 | Calls `456A90`/`4569A2`; zero-extend three bytes in native order into integer triples at +224/+E8. |
| `004595C0` | EAX VM, ECX duration, DL mode; stack initial/target byte values; RET8 | Call `456ADD`; scalar tween +270, timer +280, duration/mode +294/+298. |
| `004599B0` | EAX VM, ECX duration; stack byte mode/initial/target; RET12 | Call `4562AD`; scalar tween +134, timer +144, duration/mode +158/+15C. |
| `004594B0` / `0045DF50` | ECX output pair; stack angle/radius; RET8 | FSINCOS writes radius*cos(angle) and radius*sin(angle). Preserve separate physical owners. |
| `0045D9A0` | EBX VM; EAX zero; RET | Caller `456E2B` supplies VM; native creator installs the storage and callbacks above. |

Other direct providers retain the calling conventions recorded in
`functions.csv` and their existing recipes. In particular, sprite binding is
EDX file/ECX sprite/EAX VM, RandomNext32 uses ESI state, vector/pair tween steps
have hidden output pointers, and related/inherited factories have real
hidden-result and stack contracts. Do not turn these observations into extra
unused source arguments to force registers.

The integer-offset wrapper performs 32-bit NEG before signed integer-to-float
conversion. Preserve wrapping behavior at INT_MIN rather than substituting a
float negation. Destination helpers return the original argument pointer on a
nonmatching selector, so a store can alias the writable instruction operand.
Do not silently replace that alias with a local copy.

The four parameter helpers expose six integer cells at VM +3FC/+400/+404/+408/
+41C/+420 and four float cells at +40C/+410/+414/+418. Float reads also expose
position +424/+428/+42C, rotation +24/+28/+2C and external vector cells listed in
architecture. Their complete selector tables/maps belong to their extents.
`SceneAnimationVmView` currently leaves +3FC..+423 and +498..+4B3 opaque; add
supported views when implementing them without changing its `4B4h` allocation
or creating duplicate storage for overlapping projections.

The float reader converts a duplicate of its argument with `__ftol2_sse`, then
biases by 10000 and guards the 26-slot range. The integer reader guards the
10000..10022 range before its byte map. Integer destinations guard
10000..10009; float destinations convert the pointed float, bias by 10004 and
guard through 10025. The selector maps still contain literal/fallback arms:
being within a numeric range does not make every ID a writable VM reference.

## Dynamic hooks and recursive ownership

| Hook or cycle | Contract and unresolved provider |
| --- | --- |
| VM +4AC at `455E06`, `455EBA` | ECX VM/EDX resolved integer, EAX sprite selector result. Both results feed the following sprite binding, including the negative-result ASCII-file fallback. Concrete installation/target provenance is not proven; producer audit belongs to R05/R06. Preserve the typed runtime call in R02. |
| VM +4A8 at `4586AD` | ECX VM, EAX status. A nonzero result branches to `455B44`, returning 1 before normal timer advancement. Concrete installation/target provenance is likewise assigned to R05/R06. |
| `455630 -> 461720 -> 454D10 -> 455630` | Related VM creation binds/executes a child before publishing it. Treat this as a recursive source group during R02 B/C, not an acyclic leaf call. |
| `455630 -> 461840 -> 454D10 -> 455630` | Inherited VM creation also executes through binding. Reuse the owned factory/binding bodies and preserve native child/parent copy timing. |

The tail hooks +4A8/+4AC are distinct from +488 update, +48C draw, +490 release
and +494 event callbacks. A whole-listing scan of exact +4A8/+4AC displacements
also finds unrelated object fields; none is sufficient to establish installation
into this VM allocation. Copies, embedded VMs and runtime installation remain
open producer questions. They do not justify assigning an arbitrary callback.

The VM snapshots global time scale `004B2ED0` and can force it to 1 for flag
`80000000h`. Native explicit exits restore it where observed. The +4A8 nonzero
edge goes directly to `455B44`, bypassing the usual restore; an unconditional
RAII restore would change behavior. Flag `40000h` returns zero before taking the
snapshot. Preserve these edges, external state reloads and each callback result.

## Complete incoming call register

A raw E8/relative-target scan of the entire canonical `.text` finds 112 direct
calls. Of these, 108 lie in the analyzer listing and 29 tracked caller extents;
four are in untracked code gaps. All four gaps were independently decoded
through their actual returns. This closes the static direct-call register for
the selected entry; it does not rule out runtime-computed callers.

| Caller entry | Direct sites | Current source or later work |
| --- | ---: | --- |
| `00403020` | 4 | [UpdateStageSceneStorage](../src/StageSceneUpdate.cpp); reuse/integrate in R02 C |
| `00404620` | 1 | [UpdateStageSceneObjects](../src/StageSceneObjects.cpp); reuse/integrate in R02 C |
| `00406440` | 1 | Untracked: `00406440..00406446`: EAX VM forwarding entry; R02 C |
| `004099E0` | 1 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `0040A250` | 1 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `0041B1C0` | 1 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `0041B490` | 1 | Untracked: `0041B490..0041B4C5`: reload global `004CEAA4`, publish event 2, execute; later owner assignment in R05/R06 |
| `0041D560` | 6 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `0041E020` | 5 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `004214B0` | 8 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `004219C0` | 1 | Untracked: `004219C0..004219DE`: ESI VM/DI event, callback then event store/execution; R02 C |
| `00421A60` | 3 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `00421CD0` | 1 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `00425C20` | 2 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `004287C0` | 2 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `00429610` | 2 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `0042AB80` | 2 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `0042ADA0` | 2 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `0042C3F0` | 2 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `0042C770` | 1 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `00436BA0` | 1 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `0043F0A0` | 1 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `0043FDE0` | 14 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `00441530` | 28 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `00444380` | 12 | [HighlightMenuJoystickSelection](../src/MenuJoystickHighlight.cpp); reuse/integrate in R02 C |
| `00454D10` | 1 | [BindSceneAnimationScript](../src/SceneAnimationScriptBinding.cpp); reuse/integrate in R02 C |
| `00454DF0` | 1 | [BindSceneAnimationScriptAtPosition](../src/SceneAnimationScriptBinding.cpp); reuse/integrate in R02 C |
| `00454EE0` | 1 | Tracked, no mapped source; audit call contract in R02 C, assign full owner in R05/R06/R08 after registration/type review |
| `00454FA0` | 1 | [RebindSceneAnimationScript](../src/SceneAnimationScriptRebinding.cpp); R04 C actual ID-wrapper/interpreter integration, complete field-position frontier; see [actor services](ACTOR_SERVICES.md) |
| `00458960` | 1 | [ExecuteSceneAnimationBatch](SCENE_ANIMATION_BATCH.md): 46-byte exact owner, ECX VM-array base/EAX count, stride 4B4h and signed script-ID gate |
| `00460FE0` | 1 | [UpdateSceneAnimationPrimary](../src/SceneAnimationUpdate.cpp); reuse/integrate in R02 C |
| `004610D0` | 1 | [UpdateSceneAnimationSecondary](../src/SceneAnimationUpdate.cpp); reuse/integrate in R02 C |
| `004619E0` | 2 | [SignalAndExecuteAnimationEvent](../src/AnimationVmEvents.cpp); reuse/integrate in R02 C |

The untracked wrappers remain explicit inventory
leads, not automatic CSV insertions or source/exact claims. Their source batches
must record reviewed ownership before adding a unit. Reconstructing all larger
incoming gameplay bodies is not required to implement a correctly typed VM;
R02 C first integrates the already maintained consumers and small forwarding
contracts, while preserving unimplemented caller ownership as later work.

## Concrete next work packages

| Order | Package | Selected missing owners and dependency gate |
| --- | --- | --- |
| 1 | R01 A timer and shared storage | `00406340`, `0043ADB0`; reuse `SetStageTimer`, `AddStageTimerOffset`, existing RNG/math source. Establish the missing primary RNG and vector/constant aliases from architecture without duplicate allocations. Compare both complete owners with actual VM call constraints. |
| 2 | R01 B tween initialization | `00425790`, `00459530`, `004595C0`, `00459640`, `00459830`, `004599B0`. Preserve byte extension, fixed tween/timer offsets, duration/mode and reset ordering. |
| 3 | R01 C polar and generated storage | `004594B0`, `0045DF50`, then `0045D9A0`, `0045DCD0`, `0045DF30`. Reuse real CRT allocation/free, RNG and the sourced fan-draw provider; register the untracked draw callback before implementing it. |
| 4 | R02 A argument access | All four confirmed helpers `004551B0`, `004553F0`, `004554D0`, `00455580`; reuse the three additional RNG wrappers and real CRT conversion. Literal/reference fallback and destination alias behavior must remain native. |
| 5 | R02 B full interpreter | `00455630..004588EF`, complete dispatch, tables/fields and callback behavior. Include the recursive binding/factory interfaces; no partial-opcode completion gate. |
| 6 | R02 C actual consumers | Binding/update/event/factory sources first, then Stage/menu consumers and the small forwarding contracts above. Replace only the relevant interpreter fixtures and compare complete affected owners. |

R01 begins with these narrow missing services, not wholesale reconstruction of
input, archives, audio or D3D setup. Their existing mapped providers remain
reusable. Remaining R03/R05/R06/R09 questions are named above and in architecture;
a package cannot silently convert one into a fixture-backed closed dependency.

For R02 C, existing unit selectors include `bind-scene-animation-script`,
`bind-scene-animation-script-at-position`, `update-scene-animation-primary`,
`update-scene-animation-secondary`, `signal-and-execute-animation-event`,
`create-related-scene-animation-vm-id`, and
`create-inherited-scene-animation-vm-id`. Inspect each recipe before changing
its producer inputs. Driver entry points include `test-animation-events.py`,
`test-scene-animation-factory.py`, `test-scene-animation-lifecycle.py`, and
`test-stage-objects.py`. Newly reconstructed helpers have no recipe yet; create
their own complete manifests in their source package instead of inventing
already-existing `--unit` names.

## R00 completion audit

| Requirement | Current evidence and result |
| --- | --- |
| Complete VM/helper ownership and native call edges | Canonical-byte CFG/table accounting above; all 40 direct targets and helper-only providers assigned. Passed for R00 analysis. |
| Actual callers and context | Whole-text relative-call scan agrees with all mapped entry references and adds four decoded untracked bodies. Passed for the static direct-call scope. |
| ABI, shared globals and callbacks | Machine contracts, private slots, constants and alias/provenance obligations recorded here and in architecture. Dynamic target provenance remains explicitly assigned to R05/R06. Passed for register creation, not an implemented dependency gate. |
| Original startup/data roots | PE/CRT/game-entry chain, actual XI/XC table order, data/worker-vtable and registration/seed roots in architecture. Later source ownership assigned to R07/R09. Passed. |
| Bounded executable queue | R01 A/B/C then R02 A/B/C with concrete targets and gates above. Passed at the R00 checkpoint; current source queue is at the top. |
| Preservation and acceptance | No source/recipe/ledger changes or new exact claim. Target/tool checks, read-only attestation, private coverage audit, local link checks, lightweight CI and diff review verify this documentation batch. |

This batch ran no compiler or native game comparison. Existing cache absence is
intentional. Temporary analyzer exports, native listings and private audit
scripts are discarded after retaining these contracts and findings; operational
Java state, private inputs, analyzer project and Wine prefixes are preserved.
