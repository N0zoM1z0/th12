# TH12 handoff — 2026-11-26

The operator resumed reconstruction after the cleanup checkpoint. Continue the
original Japanese 1.00b reconstruction from the current ledgers and retained
evidence. Read [AGENTS.md](../AGENTS.md) first.

## Operator constraints

- Keep commits local; **do not push** unless explicitly requested later.
- Use commit prefix `gpt-6.1-sol:` and English maintained documentation.
- No REA calls. Use repository-local Ghidra/Python/compiler tools.
- Do not delegate to sub-agents unless requested by the operator.
- Preserve original installation, private game/manual inputs, both TH12 Wine
  prefixes and the TH12 analyzer project. Share immutable tool payloads only.

## Authoritative state

[Generated progress](PROGRESS.md) supplies current counts. Source mappings,
reviewed boundaries, origin attribution and complete exact codegen are separate
claims; most reviewed origins are still indeterminate. The badge now measures
exact functions over provisional tracked candidates, avoiding the former 100%
headline for only five classified-authored functions. It is not whole-game
completion or byte coverage.

`config/functions.csv` maps maintained source and nonexact frontiers;
`config/matches.csv` records accepted exact owners;
`config/match-units.toml` defines actual per-unit source/profile/binding recipes.
The native product remains a **skeleton** in `config/build.toml`: production TU
partition, link order, resources and runtime closure are open. Diagnostic
address-anchor PEs must never be executed. Source/CRT fixture tests do not prove
original/reconstructed game equivalence or portability.

Use [the documentation index](README.md) for subsystem records and
[the knowledge base](KNOWLEDGE_BASE.md) for durable findings. Topic documents
retain historical batch results with their named contexts; current ledgers,
recipes and recent frozen reports take precedence over older experiments.

## Latest reconstruction checkpoint

- [Host events and flag-bit operations](SESSION_HOST_EVENTS.md):420F90 now has
  complete960-byte source and reviewed boundary through42134F, including seven
  jump-table entries. The old13-byte entry is not a complete owner. CFG accounts
  for263 reachable instructions, five alignment bytes and28 table bytes, with
  no external interior references. Seven event cases retain digit/separator
  ownership, sticky nonzero bit1, fresh file/ASCII/renderer loads and captured
  host/returned-ID stores. Events0/1 set6CB8 before effect4E and overwrite6CB4
  without releasing its prior ID. New461D40/461D80 sources set/clear mask2 on VM
  and related nodes without clearing missing IDs. Their full64/64 candidates
  differ only at operand bytes1/8; dispatcher828/960 has32 bound external and
  eight different local fields. None receives exact credit. Actual event/factory
  context restores settings EAX/EBX and the ESI/EAX notification call, but its
  body stays86/90 with register-save placement differences. Its body is unchanged.
  The real-CRT driver with actual factory/pool/script binding/publication,
  sprite/lookup/release/flag/settings/event sources passes all seven events,
  threshold and callback-mutation checks. Only interpreter/Win32 are fixtures.
  Evidence is `.analysis/session-host-events/`. Other original event callers,
  VM interpretation, compiler context and native product closure remain open.
- [Lower session cleanup](SESSION_LOWER_CLEANUP.md): all five remaining direct
  cleanup services now have maintained source, plus settings helper422D70/90.
  Complete list4280D0/231, three-chain44A120/267 and file40FA30/193 match cold
  with691 bytes/all73 fields. VM owners43DC30 and406930 remain281/273 and490/482
  with an extra EH-state store and remaining scheduling/ABI differences.
  Settings remains86/90 with its real switch
  dependency still open. All23/45/2 candidate fields are separately source-bound,
  granting no exact credit. File cleanup marks file10 animations before chains;
  406930 has three removals, correcting earlier notes. Its special selection case
  reloads ID40 after settings notification. Binding504 is captured before global
  clear; raw data500 is read after child deletion; actual embedded VMs retain
  unconditional post-free clears. Settings storage reaches98h, beyond the old88h
  prefix. Native420F90's13-byte span is only a switch entry, so its boundary is
  now marked for review. Original constructors/startups and callback bodies
  remain open. The dedicated CRT driver uses actual chains, marker, bindings and
  VM cleanup; the actual parent driver also executes all five bodies. Evidence
  is `.analysis/session-lower-cleanup/`. Current integrated session, dispatcher
  and outer owners are1140/1135,138/141 and439/431 with all116/16/35 candidate
  fields bound and no exact credit. The bounded primary-only /EHsc experiment
  loses4524's native EH frame209/273;43C4 becomes482/482 but its manager field
  shifts130 to133 and full comparison rejects it. Compact findings preserve
  that failed hypothesis; the disposable producer is removed. Continue26 and
  sound-stop77 keep zero differences; overlay remains83/88. Both real-CRT
  drivers, complete affected comparisons, lightweight CI, generated progress
  and diff checks pass. Every configured receipt is current, none missing or
  stale. Current families/receipts and compact findings are retained; source-test
  binaries are pruned.
- [Retained-pool lifetime](SESSION_RETAINED_POOL.md): actual cleanup425A00
  replaces another lower session boundary, with complete record/parent
  construction, startup, factory and global release. All seven complete owners
  match with845 bytes/all53 fields. The missed constructor425890/57 is recovered
  through explicit read-only span review. Allocation666FE4h,2664 records of9D8
  and paired VMs0/4B4 agree exactly with retention's666FC0-byte clear. Timers
  are988/99C; startup is update22/draw27. The parent clears4B44F0 before reverse
  records and secondary/primary VM frees. Parent construction is inline in its
  native factory. RecordCtor first44/40 now matches40/40 in a separate actual
  host/VM-address-use context; its body/declarations are unchanged. Preserve
  both that accepted context and the old nonaccepted one. Both real-CRT drivers
  pass, including all5328 buffer frees and retention on a complete pool owner.
  Evidence is `.analysis/session-retained-pool/`. Five lower cleanup services,
  callback bodies, original nominal/TU identity and native product closure
  remain open.
  Applying the same genuine host address use also closes actor-file recordCtor
  4094B0/59 with its one field, without changing its source. Its old61-byte
  producer remains a nonaccepted diagnostic. Actor-file startup stays253/248
  in the new context; the bounded experiment does not resolve that frontier.
  Actual session/dispatcher/outer cold owners stay1139/1135,138/141 and439/431
  with all116/16/35 candidate fields source-bound and no exact credit. Existing
  continue26 and sound-stop77 retain zero differences; overlay remains83/88.
  Both CRT drivers, lightweight CI, generated progress and diff checks pass.
  Every configured receipt is current, none missing or stale. Current families
  and compact findings are preserved; reproducible test executables are pruned.
- [Session actor-file ownership](SESSION_ACTOR_FILES.md): actual cleanup4096D0
  replaces another lower session boundary, with construction/startup/reset/
  factory/global release and real2001-record member lifetimes. Factory proves
  4DEBE0h, record stride9F8 and VM offset8; generated storage480 belongs to that
  VM. Thirteen timer partitions put flag710 first, correcting an initial tween
  layout that wrote728. Startup loads slot6 `bullet.anm`, sets final-record
  word532 to5 and registers update21/draw31. Both constructor and reset perform
  native raw clears; cleanup clears the global before reverse array destruction.
  Parent constructor54 was missing from initial inventory and is now independently
  reviewed with complete cold matching. It, record destructor34, reset62, parent
  destructor287 and release28 match with465 bytes/all39 fields. Record ctor61/59,
  startup253/248 and factory152/199 remain complete frontiers. The factory
  outlines construction where native inlines it; original TU/inline context is
  a concrete next lead. Both dedicated and actual-session CRT drivers pass,
  including all2001 reverse frees, pointer/global publication and chain mutation.
  Current evidence is `.analysis/session-actor-files/`. Original nominal types,
  callback bodies, six lower cleanup services and native product closure remain
  open; older independent exact contexts retain their controlled boundaries.
  Affected integrated owners remain1139/1135,138/141 and439/431 after cold
  rebuilds with the real actor-file destructor, with all116/16/35 candidate
  fields source-bound. They receive no exact credit.
  Independent continue26 and sound-stop77 stay exact after their affected cold
  rebuild; overlay stays83/88. Both real-CRT drivers, lightweight CI, progress
  and diff checks pass. Every configured receipt is current, with none missing
  or stale. Current families and compact findings are retained; superseded
  CRT outputs are pruned, with no obsolete support objects remaining.
- [Host state loading](SESSION_HOST_STATE.md): complete loader41D3B0/334 now
  has source, including slot27 acquisition, cache4CE8A0 consumption, shared
  filename workspace and actual resource-loader binding. Both failure paths
  retain native partial state; success resets timer6CC0, indices6D38/6D40 and
  snapshots score4B0C44 at6CDC. Trace421980 is an observed single RET with a
  variadic format/path caller. The source driver checks late table/index/score
  reads, cache publication during loading, failures and both timer states.
  Current evidence is `.analysis/session-host-state/`. Larger earlier exact
  contexts keep their controlled lower boundaries; original TU/profile and
  whole native product closure remain open.
  With actual startup/acquisition/resource/log bodies, the full primary loader
  is333/334 with all21 candidate fields source-bound and no exact credit.
  EAX acquisition/EDI log receivers differ from native ECX; register preservation,
  index and timer/score scheduling remain open. Independent trace1 is exact in
  normal COFF with zero relocations and full zero-difference replay. The final
  source driver passes with real VC9 i386 CRT.
  Lightweight CI and diff checks pass; every configured artifact receipt is
  current, with none missing or stale. Current comparison families and compact
  findings are retained; superseded support/CRT outputs were pruned.
- [Session host/references lifetimes](SESSION_HOST_LIFETIMES.md): actual host
  destructor41DC50 and references436270 replace two more session boundaries.
  Host construction242, startup339, precleanup468, factory150 and both global
  releases28/28 now have source; four full cold owners match with448 bytes and
  all30 fields (constructor, factory, releases). Startup339 has two EAX/ECX
  operand differences; precleanup468 has16 candidate fields versus15 native;
  host destructor775/742 and references417/415 remain complete frontiers.
  Factory proves6D50h, with VM arrays8/8/2/4 and one VM678C; generated storage
  6C04 belongs to that VM. Actual C++ destruction gives standalone then arrays
  4/2/8/8 in reverse order. Field6CE4 is corrected from a provisional counter to
  a retained animation-file pointer. Two resource9 decisions straddle child
  deletion; file/data caches4CE8A0/4CE8A8 and singleton publication before member
  frees are retained. References use a lifetime prefix only; original C59Ch
  constructor266/startup1557 remain open. Both the actual session driver and
  dedicated real-CRT driver pass late ID/global/pointer publication, startup
  failure/success, priorities, selective retention and23 VM frees. Current
  reports are `.analysis/session-host-lifetimes/`. Original caller/TU/ABI
  context, loader41D3B0/334, callback bodies and seven lower session services
  remain open; the native product remains a skeleton.
  Final session/dispatcher/outer candidates remain1139/1135,138/141 and439/431
  with all116/16/35 fields source-bound; none receives exact credit.
  Independent continue26, sound-stop77 and retention129 remain exact after
  affected cold rebuilds. Lightweight CI passes; every configured artifact
  receipt is current, with none missing or stale. Passing CRT logs and complete
  frozen comparisons are retained alongside the read-only receipt audit.
- [Session child lifetimes](SESSION_CHILD_LIFETIMES.md): three lower boundaries
  now have actual source: distortion cleanup40D9C0, replay owner cleanup431ED0
  and retention preparation41DBC0, together with their construction/startup/
  factory paths and eight-ID child41CD90. Seven complete cold owners match with
  1106 bytes and all57 fields: distortion startup229/factory94; replay owner
  constructor104/startup264/cleanup216/factory70; retention129. Distortion215
  and child101 remain complete nonexact sources (ID load/clear scheduling and
  registers; first manager-load placement also differs for distortion).
  Factories prove C0 and2E0 allocations; startup421CD0 calls both. Actual chain,
  replay, animation lookup/release and document bodies are used. Dynamic priority
  input preserves registration ABI; the established /EHs replay-owner candidate
  restores its nested replay stack receiver. In the integrated session graph,
  replay owner itself still becomes stack-passed instead of native EAX, while
  distortion's EAX receiver is recovered. Session remains1139/1135 with all116
  fields source-bound. The expanded actual-session CRT driver passes factories,
  priorities, 25-slot late publication, uncleared slot words, eight-ID retention,
  late flags and captured renderer/host/data replacement. Current evidence is
  `.analysis/session-child-lifetimes/`. Nine lower session services, callback
  bodies, original caller/TU context and native product closure remain open.
  Integrated callers remain1139/1135,138/141 and439/431 with all116/16/35
  fields source-bound and no exact credit. Expanded CRT checks and lightweight
  CI pass; every configured artifact receipt is current, none missing or stale.
  Superseded support/fixture artifacts were pruned while preserving all current
  comparison families and compact findings.
- [Runtime session lifetime](RUNTIME_SESSION_LIFETIME.md): the complete
  422290/1135 cleanup now has maintained C++ source with all 116 native linked
  fields, closing source presence for all five top-level dispatcher owners.
  Actual sound queue integration changes outer shutdown to 439/431 with all
  35 candidate fields source-bound; its private receiver becomes stack-passed.
  The complete cold session candidate is 1138 bytes and remains nonexact; ordinary
  declarations preserve honest boundaries for twelve lower cleanup/retention
  services, including private EAX/EBX receivers. Overlay411B80/88,
  sound-stop423020/77 and continue4230A0/26 have separate complete recipes.
  The latter two match cold with zero differences and all three linked fields;
  overlay remains 83/88 with the factory private-ABI frontier.
  Mode/variant reloads, retention's exact large clear, replay auxiliary/draw
  resume, ignored replay-save status, fresh COM buffer after GetStatus and late
  color selection are retained. Shared cell4CE55C is corrected to a scalar
  status word. The new CRT driver uses actual session/helpers and maintained
  child owners with explicit lower-service fixtures. Current evidence and the
  affected cold-family results are under `.analysis/runtime-session-lifetime/`.
  Actual session source participates in its own/helper and dispatcher/outer
  producers. Other exact-owner recipes retain independently controlled lower
  boundaries. An integrated ending graph grew parent405 to413 by changing its
  private EBX receiver to stack (child178 stayed exact); keep that diagnostic
  separate from the controlled exact-owner result and product closure. The
  controlled cold replay restores parent405/child178 with zero differences.
  All 17 affected earlier exact owners retain zero differences; title/replay
  destructor operand frontiers are unchanged. Both CRT drivers, lightweight
  CI and diff checks pass. Final artifact audit finds every configured family
  current, with none missing or stale; superseded support objects and fixture
  binaries were pruned after retaining compact findings.
- [Gameplay task and ASCII lifetime](GAMEPLAY_SCENE_LIFETIME.md): six complete
  owners now match cold with 1269 bytes and all 101 linked fields: ASCII
  construction 401000/115, destruction 401220/475, size query 402320/6,
  gameplay document release 42E950/91, destruction 42EC00/465 and factory
  42EDE0/117. RTTI identifies AsciiInf : TaskInf. Separate embedded VMs at
  ASCII14/4C8 and gameplay30 explain the final member frees; worker10 explains
  gameplay's second Stop. Actual Stage array construction preserves the native
  VM-constructor callback ABI under LTCG. Gameplay now has actual C++ deletion
  in the five-owner dispatcher, with secondary-session cleanup422290 now sourced in the checkpoint above. Startup42EB10/238 and recording writer43D2E0/639
  remain honest lower boundaries. Recording save status is ignored; cleanup
  captures the workspace after save and clears its global after releasing that
  captured allocation. Source/CRT drivers cover nested cleanup and replacement
  timing. Current evidence is under `.analysis/gameplay-scene-lifetime/`.
- [Replay session and input lifetime](REPLAY_SESSION_LIFETIME.md): channel cleanup
  43CCD0/93 and cursor construction 43CD40/51/destruction 43CD80/37 now match
  cold with all linked fields. Cursor owners fill reviewed inventory gaps.
  Complete replay destruction 43B450/429 now uses actual C++ ownership in both
  title and dispatcher; all 38 fields agree but four operand bytes remain
  different (payload/buffer load-push registers), so it receives no exact credit.
  Eight affected existing exact owners retain zero differences. The `/EHs` replay/caller-context candidate,
  with actual worker support kept `/EHsc`, retains native EH and stack receiver; original
  flags and TU partition remain unknown. POD channel heads, surviving null-data
  nodes, saved-next traversal, eight buffer clears, update/auxiliary/draw order,
  conditional global clearing and automatic cursor-array unlinking are retained.
  Three real-CRT source drivers pass. Current evidence is under
  `.analysis/replay-session-lifetime/`.
- [Title scene lifetime](TITLE_SCENE_LIFETIME.md): constructor 43F250/201,
  allocation-size virtual method 43EED0/6 and global release 43F720/28 now match
  cold with all seven linked fields. The title primary TU stays `/Ob1`; its
  worker-constructor support TU uses the documented `/Ob2` candidate to recover
  native inlining. The complete destructor 43F4F0/440 has two remaining operand
  differences (EAX versus EDX exit-ID load/push); no exact credit. Native RTTI
  identifies `TitleInf`/`TaskInf` and `ThreadInf`, without establishing complete
  original declarations or authorship. The five-owner/outer producers now use
  actual title teardown; the remaining top-level body is now sourced in the checkpoint above. All five
  affected earlier exact owners retain zero differences; both caller frontiers
  are unchanged. Three source/CRT drivers pass, including actual VM notification
  and second-worker-stop timing. Current evidence is under
  `.analysis/title-scene-lifetime/`.
- [Ending and runtime scene ownership](RUNTIME_SCENE_OWNERS.md): five complete
  owners now match cold with 656 bytes and all 46 linked fields: ending parent
  410EA0/405, animation child 410A50/178, worker constructor 464BD0/21, virtual
  destructor 464C20/16 and scalar deleting destructor 464BF0/36. The constructor
  fills an independently reviewed prior inventory gap; its reachability is
  unknown. The worker is now a real C++ virtual lifetime with unchanged physical
  offsets. Its existing Stop remains exact after the header change. The
  five-owner dispatcher at 42F830 is complete source, but remains 139/141
  (native additionally saves/restores ECX). The title body is now complete as
  described above, with the final top-level cleanup now sourced in the checkpoint above. All
  new/affected native owners have current cold reports, and
  three actual source/CRT drivers pass. Current evidence is under
  `.analysis/runtime-scene-owners/`.
- [Complete outer runtime shutdown source](RUNTIME_SHUTDOWN.md#outer-cleanup-at-0042f650):
  42F650/431 is now sourced with all 35 native linked fields. The cold complete
  primary contribution is 431 bytes, but the canonical guard rejects its first
  REL32 at offset 1 versus native 4: three register saves follow rather than
  precede the sound-drain loop. A separate full-extent source-bound diagnostic
  finds differences only in the first 12 bytes; no exact credit is granted.
  The complete source/CRT driver passes ordered cleanup, live replacements and
  null-resource cases with actual worker, pause/chain and VM bodies. The
  five-owner dispatcher and ending bodies are now actual source in this producer,
  with the final top-level cleanup now sourced in the checkpoint above. Its first-field rejection is
  unchanged. Current outer diagnostics are under `.analysis/outer-runtime-shutdown/`
  and the latest complete owner inventory is in the scene-ownership reports.
- [Runtime shutdown dependencies](RUNTIME_SHUTDOWN.md): worker stop 464C40/101
  and pause record cleanup 41CA70/95 now match cold with all 14 linked fields
  and zero differences. The actual chain removal/source driver passes timeout,
  failed-wait, replacement, late-lock-flag and depth-wrap cases. Outer cleanup
  42F650/431 now has reviewed boundaries (148 reachable instructions) and its
  caller explicitly supplies EBX=MainRuntime. The outer source is now complete
  as described above; all five top-level cleanup bodies are now sourced, with lower service bodies still open. Current
  lower-dependency evidence is under `.analysis/runtime-shutdown/`.
- [Renderer world-buffer upload and release](SCENE_RENDERER_WORLD_BUFFER.md):
  complete initializer 45EB30/487 with 25 fields and independent helper
  431910/37 with one field now match cold with zero differences. Actual world
  drawing consumes the uploaded 80-byte XYZ/UV quad. The extended world driver
  passes buffer/device/global replacement, early-template/late-upload and
  release cases. The standalone release helper has no known entry reference;
  the outer cleanup candidate inlines its protocol at 42F6A9..42F6C7. That larger
  owner now has complete nonexact source and reviewed boundaries as described
  above. Current world-buffer reports are
  under `.analysis/renderer-quad-buffer/`.
- [Registered renderer draw callbacks](SCENE_RENDERER_CALLBACKS.md): all 28
  complete owners are now exact, covering 859 bytes and 72 linked fields.
  All layer forwards, camera/fog/depth boundaries and the full layer-31 tail
  through 460FD4 are retained. The actual camera/layer/batch source driver passes
  with replacement and error-return fixtures. All three affected renderer
  contexts were cold-rebuilt with actual drawing bodies: constructor and primary
  callback retain zero differences; destructor remains 227/229. Current reports
  and field inventories are under `.analysis/renderer-callbacks/`.
- [Renderer destruction](SCENE_RENDERER_CONSTRUCTION.md#renderer-destructor-at-45ea40):
  complete source and native review at 45EA40/229, all 67 instructions reachable
  and nine linked fields. Actual primary/secondary VM draining precedes automatic
  member destruction. The cold owner remains 227/229, rejected on full size;
  VM load scheduling and second-loop alignment differ. The lifetime driver passes
  with actual publication/removal, pool/heap/member cleanup and callback next
  mutation. Affected constructor and primary callback were cold-rebuilt and
  remain exact. Current evidence is under `.analysis/renderer-teardown/`.
- [Scene renderer construction](SCENE_RENDERER_CONSTRUCTION.md): complete
  45DFA0/2676 owner now matches cold with all 126 linked fields and zero
  differences. Full 0x88ED54 allocation reconciles pool, standalone VM, layer
  heads, buffers and tint. Actual constructor address use also closes primary
  update callback 460C30/10 with one field and zero differences in a separate
  primary-TU recipe. The real-CRT construction/chain driver passes. Wider
  resource/chain shutdown remains open. Initial review is in
  `.analysis/renderer-constructor/`; current actual-graph reports are noted above.
- [Alternate Stage mesh row](STAGE_MESH_CONSTRUCTION.md#alternate-row-creation-at-431580):
  new complete source and independent boundary/origin review at 431580/173.
  Script 52/layer 1D, with point count also written for small rows. Genuine
  dynamic factory/lookup inputs improve the cold candidate to 171/173 with all
  five fields; private factory ABI placement remains nonexact. The source
  driver passes. No known caller was found, so no production path is invented.
  Current reports are under `.analysis/stage-mesh-alternate/`; prior drawing
  contexts below were not changed by this isolated source/header/recipe.
- [Projected drawing](PROJECTED_VM_DRAWING.md): actual billboard geometry and
  projected transform preparation. The latter is only a world-matrix preparer,
  named `PrepareProjectedAnimationVmTransform`; it does not emit quad corners.
- [Scene primitives](SCENE_PRIMITIVES.md): eight rectangle, gradient,
  expanded-half-alpha, circle, outline, polyline and polar owners. All eight
  remain nonexact. The expanded-solid wrapper is 148/148 bytes with ten
  register-placement differences; equal size is insufficient.
- [Fogged drawing](FOGGED_VM_DRAWING.md): two complete reviewed sources and
  seven affected cold comparisons. Billboard is 794/791 bytes and projected
  is 548/534, both nonexact. Existing fan 246/246 stays exact.

The fog notes correct an earlier substantive error: every product FISTP is
bracketed by saved control word, temporary RC=chop (OR 0C00), conversion and
restoration. These are truncating casts, not incoming-current-mode rounding.
Billboard truncates fog channels to int before mixing and fades alpha;
projected retains channel fractions and alpha. See the focused document for
camera selection, tint, callback timing, rejection and RHW differences.

Selected current frontiers:

| Owner | Candidate / native bytes | Important evidence |
| --- | --- | --- |
| Scene dispatcher | 1396 / 1264 | Actual world/primitive/fog graph; aligned locals 0x64 vs native 0x24 |
| Strip | 309 / 294 | Source word alpha mask/later return vs native byte test/early return |
| World state | 624 / 648 | EBX preservation/device-field merge frontier |
| Projected wrapper | 48 / 48 | Seven differences at 1/2/3/9/10/12/14 |
| Billboard geometry | 926 / 976 | Native paired trigonometry and source/TU codegen remain open |
| Stage layer | 724 / 728 | Actual dispatcher and drawing dependencies |
| Main runtime shutdown | 439 / 431 | Actual queue graph changes private receiver to stack; all 35 fields inventoried |
| Runtime scene owners | 138 / 141 | Actual session/queue graph changes private receiver allocation; all 16 fields inventoried |
| Title destructor | 440 / 440 | Two register operand differences for exit-ID load/push |

Accepted world drawing 1123, transform preparation 338, fan 246 and fog enable
54 have complete zero-difference comparisons in their documented contexts.
The latest fog driver passes with real VC9 i386 CRT, actual geometry/transform/
square-root source and explicit D3DX/submission fixtures, including all four
incoming RC modes and control restoration. These do not establish unmasked
exceptions, out-of-range conversions or original D3DX numerics.

Current private evidence is under `.analysis/fogged-vm-draw/`,
`.analysis/immediate-primitives/`, `.analysis/projected-vm-draw/` and the earlier
per-subsystem folders. Frozen summaries record full PDB ownership, extents and
all candidate linked fields. Do not rerun old private `prepare.py` scripts
blindly: some mutate ledgers and were written for an earlier snapshot.

## Handoff verification and storage

The original target, game data/BGM/custom executable and tool identities were
checked. Read-only Ghidra attestation verified the complete mapped text.
The fog source driver and focused public checks passed. A receipt audit found
12 older animation drawing recipes stale after shared-header changes; those
selected recipes were cold-rebuilt and fully compared: all four affected
exact owners retain zero differences; eight frontiers retain complete-size
rejection. The final receipt audit reports every configured family current,
with none missing or stale. See `.analysis/handoff/` for the audit, complete
comparisons and frozen candidate-field summaries.
A current receipt means artifact/source/tool provenance agrees, not that a
nonexact owner suddenly matches.

Superseded compiled histories, unconfigured probes, source-test binaries,
an orphan linked context and the rebuildable Ghidra cache were pruned.
Configured current artifact families/receipts and compact analysis reports are
kept. No game files, tool payloads, prefixes, project, manuals or source were
removed. See [artifact retention](RE_ARTIFACTS.md) for recovery and policy.
Do not expect removed `build/history/` paths from Git history to exist, and do
not use `git clean -fdx`.

## Resume commands

```bash
git status --short --branch
git log -3 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
# Read-only existing-project check; recreates analyzer caches if necessary.
scripts/repo-python scripts/ghidra.py check
```

For a selected owner, inspect its recipe before running a cold build and full
comparison. Linked comparison has no `--json` switch; its output is already
structured. Frontier size rejections are expected nonexact results.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-fogged-billboard-animation-vm
scripts/repo-python scripts/compare-linked-function.py --unit draw-fogged-billboard-animation-vm
# Owned-source executable, with real CRT and explicit lower-service fixtures:
scripts/repo-python scripts/test-fogged-vm-drawing.py
# Alternate row: full comparison currently rejects 171/173 on complete size.
scripts/repo-python scripts/build-match-unit.py --unit create-alternate-stage-mesh-row
scripts/repo-python scripts/compare-linked-function.py --unit create-alternate-stage-mesh-row
scripts/repo-python scripts/test-stage-mesh-construction.py
# Complete constructor and primary callback are both currently exact.
scripts/repo-python scripts/build-match-unit.py --unit construct-scene-renderer --unit scene-animation-primary-update-callback
scripts/repo-python scripts/compare-linked-function.py --unit construct-scene-renderer
scripts/repo-python scripts/compare-linked-function.py --unit scene-animation-primary-update-callback
scripts/repo-python scripts/test-scene-renderer-construction.py
# Native destructor source is complete; full comparison rejects 227/229.
scripts/repo-python scripts/build-match-unit.py --unit destroy-scene-renderer
scripts/repo-python scripts/compare-linked-function.py --unit destroy-scene-renderer
# The 28 callback units share one current cold producer; select its first unit.
scripts/repo-python scripts/build-match-unit.py --unit scene-renderer-draw-layer-0-callback
scripts/repo-python scripts/compare-linked-function.py --unit scene-renderer-draw-layer-0-callback
scripts/repo-python scripts/test-scene-renderer-callbacks.py
# Both resource owners share one producer and are currently exact.
scripts/repo-python scripts/build-match-unit.py --unit initialize-scene-renderer-world-buffer --unit release-scene-renderer-world-buffer
scripts/repo-python scripts/compare-linked-function.py --unit initialize-scene-renderer-world-buffer
scripts/repo-python scripts/compare-linked-function.py --unit release-scene-renderer-world-buffer
scripts/repo-python scripts/test-world-vm-drawing.py
# Both shutdown dependencies are exact.
scripts/repo-python scripts/build-match-unit.py --unit stop-runtime-worker --unit release-pause-record-timing
scripts/repo-python scripts/compare-linked-function.py --unit stop-runtime-worker
scripts/repo-python scripts/compare-linked-function.py --unit release-pause-record-timing
scripts/repo-python scripts/test-runtime-shutdown.py
# Complete outer source remains nonexact; canonical comparison rejects it.
scripts/repo-python scripts/build-match-unit.py --unit shutdown-main-runtime
scripts/repo-python scripts/compare-linked-function.py --unit shutdown-main-runtime
scripts/repo-python scripts/test-main-runtime-shutdown.py
# Five exact ending/worker lifetimes; dispatcher remains nonexact.
scripts/repo-python scripts/build-match-unit.py --unit destroy-ending-scene-animations --unit release-runtime-scene-owners --unit construct-runtime-worker
scripts/repo-python scripts/compare-linked-function.py --unit destroy-ending-scene
scripts/repo-python scripts/compare-linked-function.py --unit destroy-ending-scene-animations
scripts/repo-python scripts/compare-linked-function.py --unit construct-runtime-worker
scripts/repo-python scripts/compare-linked-function.py --unit destroy-runtime-worker
scripts/repo-python scripts/compare-linked-function.py --unit delete-runtime-worker
scripts/repo-python scripts/compare-linked-function.py --unit release-runtime-scene-owners
scripts/repo-python scripts/test-runtime-scene-owners.py
# Exact title construction/size/release; destructor retains two differences.
scripts/repo-python scripts/build-match-unit.py --unit construct-title-scene
scripts/repo-python scripts/compare-linked-function.py --unit construct-title-scene
scripts/repo-python scripts/compare-linked-function.py --unit title-scene-allocation-size
scripts/repo-python scripts/compare-linked-function.py --unit release-title-scene
scripts/repo-python scripts/compare-linked-function.py --unit destroy-title-scene
scripts/repo-python scripts/test-title-scene-lifetime.py
# Replay owner and input/cursor lifetime; complete comparison determines credit.
scripts/repo-python scripts/build-match-unit.py --unit destroy-replay-session --unit clear-replay-input-channel
scripts/repo-python scripts/compare-linked-function.py --unit destroy-replay-session
scripts/repo-python scripts/compare-linked-function.py --unit clear-replay-input-channel
scripts/repo-python scripts/compare-linked-function.py --unit construct-replay-frame-cursor
scripts/repo-python scripts/compare-linked-function.py --unit destroy-replay-frame-cursor
scripts/repo-python scripts/test-replay-session-lifetime.py
# Six exact gameplay/ASCII owners in two cold producer contexts.
scripts/repo-python scripts/build-match-unit.py --unit destroy-gameplay-scene --unit destroy-ascii-scene
scripts/repo-python scripts/compare-linked-function.py --unit construct-ascii-scene
scripts/repo-python scripts/compare-linked-function.py --unit destroy-ascii-scene
scripts/repo-python scripts/compare-linked-function.py --unit ascii-scene-allocation-size
scripts/repo-python scripts/compare-linked-function.py --unit release-gameplay-documents
scripts/repo-python scripts/compare-linked-function.py --unit destroy-gameplay-scene
scripts/repo-python scripts/compare-linked-function.py --unit create-gameplay-scene
scripts/repo-python scripts/test-gameplay-scene-lifetime.py
# Session body is nonexact; helpers have independent full comparisons.
scripts/repo-python scripts/build-match-unit.py --unit destroy-runtime-session --unit stop-session-sound-effects
scripts/repo-python scripts/compare-linked-function.py --unit destroy-runtime-session
scripts/repo-python scripts/compare-linked-function.py --unit register-session-continue
scripts/repo-python scripts/compare-linked-function.py --unit show-session-transition-overlay
scripts/repo-python scripts/compare-linked-function.py --unit stop-session-sound-effects
scripts/repo-python scripts/test-runtime-session-lifetime.py
# New complete child owners: seven exact, two honest codegen frontiers.
scripts/repo-python scripts/build-match-unit.py --unit destroy-session-distortion-gate --unit destroy-session-replay-owner --unit prepare-session-retention
scripts/repo-python scripts/compare-linked-function.py --unit initialize-session-distortion-gate
scripts/repo-python scripts/compare-linked-function.py --unit create-session-distortion-gate
scripts/repo-python scripts/compare-linked-function.py --unit construct-session-replay-owner
scripts/repo-python scripts/compare-linked-function.py --unit initialize-session-replay-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-replay-owner
scripts/repo-python scripts/compare-linked-function.py --unit create-session-replay-owner
scripts/repo-python scripts/compare-linked-function.py --unit prepare-session-retention
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-distortion-gate
scripts/repo-python scripts/compare-linked-function.py --unit release-session-retention-animations
# Complete host/references owners: four exact, four complete codegen frontiers.
scripts/repo-python scripts/build-match-unit.py --unit destroy-session-host --unit destroy-session-references
scripts/repo-python scripts/compare-linked-function.py --unit construct-session-host
scripts/repo-python scripts/compare-linked-function.py --unit initialize-session-host
scripts/repo-python scripts/compare-linked-function.py --unit prepare-session-host-destruction
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-host
scripts/repo-python scripts/compare-linked-function.py --unit create-session-host
scripts/repo-python scripts/compare-linked-function.py --unit release-session-host
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-references
scripts/repo-python scripts/compare-linked-function.py --unit release-session-references
scripts/repo-python scripts/test-session-host-lifetimes.py
# Complete loader remains nonexact; independent one-byte trace is exact.
scripts/repo-python scripts/build-match-unit.py --unit load-session-host-state --unit trace-session-host-state
scripts/repo-python scripts/compare-linked-function.py --unit load-session-host-state
scripts/repo-python scripts/compare-coff-function.py --unit trace-session-host-state
scripts/repo-python scripts/test-session-host-state.py
# Five exact actor-file owners; constructor/startup/factory frontiers stay open.
scripts/repo-python scripts/build-match-unit.py --unit destroy-session-actor-files
scripts/repo-python scripts/compare-linked-function.py --unit construct-session-actor-files
scripts/repo-python scripts/compare-linked-function.py --unit construct-session-actor-file-record
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-actor-file-record
scripts/repo-python scripts/compare-linked-function.py --unit initialize-session-actor-files
scripts/repo-python scripts/compare-linked-function.py --unit reset-session-actor-files
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-actor-files
scripts/repo-python scripts/compare-linked-function.py --unit create-session-actor-files
scripts/repo-python scripts/compare-linked-function.py --unit release-session-actor-files
scripts/repo-python scripts/test-session-actor-files.py
# Seven exact retained-pool owners; the accepted record constructor uses host context.
scripts/repo-python scripts/build-match-unit.py --unit destroy-session-retained-pool --unit destroy-session-retained-pool-record --unit construct-session-retained-pool-record-host-context
scripts/repo-python scripts/compare-linked-function.py --unit construct-session-retained-pool
scripts/repo-python scripts/compare-linked-function.py --unit construct-session-retained-pool-record-host-context
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-retained-pool-record
scripts/repo-python scripts/compare-linked-function.py --unit initialize-session-retained-pool
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-retained-pool
scripts/repo-python scripts/compare-linked-function.py --unit create-session-retained-pool
scripts/repo-python scripts/compare-linked-function.py --unit release-session-retained-pool
scripts/repo-python scripts/test-session-retained-pool.py
# Earlier actor-file record construction also closes in genuine host context.
scripts/repo-python scripts/build-match-unit.py --unit construct-session-actor-file-record-host-context
scripts/repo-python scripts/compare-linked-function.py --unit construct-session-actor-file-record-host-context
# This startup variant stays nonexact253/248.
scripts/repo-python scripts/compare-linked-function.py --unit initialize-session-actor-files-host-context

# Final direct session cleanups: three exact, three full codegen frontiers.
scripts/repo-python scripts/build-match-unit.py --unit destroy-session-list-owner --unit adjust-session-setting-value
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-list-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-vm-owner-4524
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-three-chain-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-file-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-vm-owner-43c4
scripts/repo-python scripts/compare-linked-function.py --unit adjust-session-setting-value
scripts/repo-python scripts/test-session-lower-cleanup.py
# Complete seven-event switch, two flag helpers and actual settings provider.
scripts/repo-python scripts/build-match-unit.py --unit dispatch-session-host-event --unit set-secondary-animation-flag-bit-1 --unit adjust-session-setting-value
scripts/repo-python scripts/compare-linked-function.py --unit dispatch-session-host-event
scripts/repo-python scripts/compare-linked-function.py --unit set-secondary-animation-flag-bit-1
scripts/repo-python scripts/compare-linked-function.py --unit clear-secondary-animation-flag-bit-1
scripts/repo-python scripts/compare-linked-function.py --unit adjust-session-setting-value
scripts/repo-python scripts/test-session-host-events.py
```

Do not cold-replay the whole historical cohort merely because functions share
a header. Select actual affected units and retained exact consumers. Never
normalize a fixed receiver field offset as an image pointer, crop an owner,
insert padding/copied bytes, add dummy ABI inputs or refresh stale receipts
without recompiling their producers.

## Leads for the next requested reconstruction task

1. Original caller/TU/profile context for current drawing near matches, using
   the focused documents rather than size tuning or fake register arguments.
2. Original mesh factory receiver/signature and TU context. The alternate row
   at 431580 is now sourced; its remaining difference is factory parameter
   placement. Its production reachability is unknown. Constructor/row and
   callback-use evidence remains in [mesh construction](STAGE_MESH_CONSTRUCTION.md).
3. Main runtime shutdown42F650 and session422290 have complete nonexact source;
   recover actual original caller/TU/ABI context, preserving the independent
   exact-owner contexts. Session currently1140/1135; distortion215 and eight-ID
   child101 retain full codegen frontiers. The replay owner216 is exact in its
   controlled context but becomes stack-passed in the larger session graph.
   All five lower services4280D0/231,43DC30/273,44A120/267,40FA30/193
   and406930/482 now have source; three are exact. Resolve the two VM EH-state
   frontiers from original declaration/TU evidence. The420F90 switch is now
   sourced behind settings adjustment422D70/90. The full
   960-byte owner is reviewed; reconstruct genuine incoming callers420E70/276,
   422CE0/76 and40E5E0/321 to recover original constraints and register-save
   context, preserving the complete switch rather than its old13-byte entry.
   Pool425A00 and its paired-VM records
   now have complete exact sources in documented contexts. Host precleanup468,
   destructor742 and references415 now have complete source; resolve their
   register/slot/EH frontiers from genuine TU/caller evidence. Loader41D3B0/334
   now has complete source; its genuine compiler context and the original
   references constructor/startup remain open. Actor-file ownership now has exact
   constructor/reset/destructors/release; its factory outlines the constructor
   where native inlines it. Recover genuine inline/TU context rather than tuning
   size. Callbacks40E040/40E050
   and432700/432710 are genuine fastcall entries with unreconstructed bodies. All five top-level
   dispatcher owners now have source. Gameplay startup238 and recording save639 remain lower boundaries;
   preserve recording output and ignored failure status when reconstructing them. Its ECX save/restore also remains open. Replay destruction has
   complete 429/429 source with four operand differences; retain its native
   stack receiver and all 38 fields. A separately compiled normal-COFF cursor
   destructor TU is an untested alternative to the current `/EHs` candidate
   for investigating original EH/TU context. Ending parent/child and
   worker constructor/destructors are now exact. Title construction/size/release
   are exact, while its destructor retains two operand differences. Worker startup and native
   product ownership remain open, as does the renderer destructor's original
   receiver/TU context. Worker
   stop 464C40/101 and pause cleanup 41CA70/95 are now exact. The
   world-buffer initializer/release helper and 28 draw callbacks through 460FD4,
   construction at 45DFA0/2676 and primary callback 460C30/10 are exact;
   destructor source at 45EA40 is 227/229. Complete renderer/VM ownership and
   native product linkage are still required.
4. Culling private EAX camera context at 403F10/1503 and natural original
   receiver/caller relationships. See [Stage culling](STAGE_CULLING.md).

No original installation update, remote publication or new runtime claim is
implied by this handoff.
