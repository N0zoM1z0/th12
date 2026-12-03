# TH12 reconstruction roadmap

Reconstruct complete dependency groups in a stable order so each batch supplies
the code, interfaces and ownership evidence needed by the next. The operator
requested a transfer cleanup on 2026-12-03; no reconstruction batch remains
running at this checkpoint. Latest work includes exact44F4/4534 creation,
worker entry/launch and secondary-session release, plus complete nonexact
outer-session startup and reference-refresh source across R07/R08; see
[the handoff](RE_HANDOFF.md) before selecting a new package. R04 C actor
construction/state/lifetime remains an open roadmap package, not the current
execution queue. The earlier R04 A/B scoped dependency gates passed after R03 C2;
that does not close their native codegen, complete product or runtime gates.

This is the execution order for future reconstruction. Current totals and
acceptance states come from [progress](PROGRESS.md) and the existing ledgers;
batch planning does not change those states. The tracked candidate review is
complete, while executable gaps, indeterminate provenance and whole-product
ownership remain open. `config/build.toml` is still a skeleton, and `build.py`
does not yet implement product compilation or linking.

## Batch selection and completion

Keep one active batch and finish one coherent work package before switching
subsystems. A package normally contains three to eight related small owners, or
one large dispatcher and its necessary direct helpers. Split a broad batch at
the package boundaries below; a batch is not a single large commit.

Select missing dependencies before consumers. Reuse accepted owners and existing
source instead of reconstructing them again. Recover actual incoming callers
when their context constrains LTCG, member lifetime or exception handling; this
is part of the same work package. Address adjacency alone does not establish a
dependency. If native references reveal a cycle, group the mutually dependent
owners into one package and record the revised order before editing source.

Each package has two distinct outcomes:

| Outcome | Required evidence | Effect on subsequent work |
| --- | --- | --- |
| Dependency gate passed | Complete owner source; supported ABI and field/callback ordering; every callee/global identified or explicitly assigned to a later package; complete native comparison with explained frontier differences; focused source checks where behavior needs them | Consumers may proceed only when their required behavior and interface are understood. An unresolved ABI or semantic dependency keeps that consumer blocked. |
| Exact acceptance passed | Complete target-bound cold zero-difference comparison, full relocation/linked-field coverage and reviewed ownership under the actual recipe | The owner may enter the existing exact ledger. Other producer contexts remain separate. |

A frontier can pass the dependency gate when its remaining differences are
understood code-generation questions. It stays nonexact, with its mismatch,
required caller/TU evidence and planned revisit recorded in the handoff and topic
notes. Declaration-only services and explicit test fixtures remain open product
dependencies. A fixture result never closes the service it replaces.

Every finished package leaves maintained source/mappings where warranted, a
replayable selected recipe, complete comparison findings, updated knowledge and
handoff, and a local commit with the operator-assigned prefix. Regenerate progress only when its
ledgers change. Preserve findings in Git and discard rebuildable private outputs
under [the artifact policy](RE_ARTIFACTS.md). Do not replay unrelated historical
cohorts. Publication follows the operator's explicit authorization, not this roadmap.

## Dependency order

The table defines the default serial execution order. Prerequisites identify
the required outputs, rather than implying every preceding batch is a native
callee. Batch R00 verifies the detailed edges as packages are selected.

| Batch | Scope and package order | Required outputs from earlier batches | Deliverable for later batches |
| --- | --- | --- | --- |
| R00 | Establish the first owner/dependency register and original startup/data roots | Current ledgers and reviewed source | A bounded executable work queue with concrete callees, globals, callbacks and unresolved providers |
| R01 | Close missing shared services needed by that queue: resource/file pipeline, scheduling, timing, input and native library interfaces | R00 owner contracts | Reusable storage, resource and frame services for both VM families and scene owners |
| R02 | Reconstruct animation VM execution, then its binding/update/event consumers | R01 resources, timers, math and callback contracts | Real animation execution behind existing factories, events, menus and Stage updates |
| R03 | Close rendering submission and background Stage packages | R01 resource/device services; R02 VM behavior | Resource-to-VM-to-draw ownership, camera/layer contracts and Stage load/update/destroy groups |
| R04 | Close generic secondary programs, call frames, scheduling and actor base ownership | R01 resource/clock services; R02 where actors own animation VMs | Script execution and actor lifetime contracts for game-specific services |
| R05 | Close session host/references initialization, callbacks, retained resources and notifications | R01 resources; R02 animation; R04 actor/reference contracts | Known session startup, notification and cleanup protocols for gameplay owners |
| R06 | Reconstruct game-specific systems in producer/consumer order | R03 Stage; R04 scripts/actors; R05 session contracts | Player/enemy/projectile/item/effect and collision/score flows tied to real owners |
| R07 | Close audio playback, replay/persistence and menu/configuration behavior | R01 input/files; R02 menu animation; R05/R06 session producers | User input, sound, recording/playback and persistence services required by complete scene flows |
| R08 | Close scene orchestration and the main frame/state transitions | R03 through R07 services | Complete title/gameplay/pause/continue/retry/ending/exit source paths |
| R09 | Converge production caller/TU contexts and close the faithful Windows i386 product | Complete required R01 through R08 source and bindings | A real native executable with owned data/initializers/resources and an executable build graph |
| R10 | Compare original and reconstructed native runtime behavior | R09 runnable product and pinned original inputs | A reproducible native semantic baseline across selected game scenarios |
| R11 | Portability | R10 baseline and retained native comparison path | Portable implementations checked against the native behavior |

R04 generic script work requires R01 independently of most drawing work; R07
audio and persistence packages can also be prepared from their lower services.
Keep the default order unless a documented dependency blocks the active package.
In that case, switch only to the package that supplies that dependency, or the
next ready package named in the handoff. Do not open unrelated small functions
to increase the exact count.

## R00 and R01 establish reusable contracts

R00 starts with the `ExecuteAnimationVm` dependency group, not a new whole-image
review. Trace `00455630` and its direct helpers/callers, then map each dependency
to an existing source owner, real Windows import, pinned library provider, or
missing reconstruction. Record concrete edges and global storage identities in
[architecture](ARCHITECTURE.md), linked to the authoritative ledger/recipes.
Use that same register to prepare the next batch when it becomes active; do not
create another all-function acceptance ledger.

Record startup roots from PE entry `0046E81D` and the relationship between shared
runtime storage, initializers, vtables and callbacks early. Defer startup source
integration to R09. These roots guide ownership and data declarations without
guessing a full original class or merging partially overlapping physical views.
Untracked executable gaps are reviewed when reached by a selected dependency;
R09 performs the exhaustive product-coverage closure.

R01 fills only the missing lower services exposed by this register. Existing
archive codecs, Pbg file services, input repeat, random helpers, clocks, chains
and renderer support are reuse candidates, not automatic rewrite targets.
Follow [resource](ANIMATION_RESOURCES.md), [archive](ARCHIVE_CODECS.md),
[Pbg](PBG_DIRECTORY.md), [input](DIRECTINPUT_SETUP.md) and
[clock](TEXT_CLOCK.md) records for their actual current contracts.

The dependency gate requires identified providers for the first VM package's
allocation, resource acquisition, timing, math and callback paths. Bind library
calls to the correct original identities, including documented shared math
tails where needed; library classification alone is not an exact binding proof.
Do not wait for every indeterminate authorship question to be solved before
writing independently supported owner source.

## R02 restores the common animation execution path

R02 is the first major source milestone after the necessary R01 gaps are closed.

| Package | Work | Exit condition |
| --- | --- | --- |
| R02 A | Reconstruct actual missing argument/dispatch helpers reached by the VM. Examine `004551B0`, `004553F0`, `004554D0`, `00455580` as leads and retain only native-reference-supported membership. | Complete helper owners, parameter/result contracts and actual VM caller bindings are recorded. |
| R02 B | Implement `ExecuteAnimationVm` at `00455630..004588EF` using its complete instruction dispatch, state/timer/event effects and required services. | The full 12,992-byte ownership hypothesis is compared, including the 112-entry table, all fixed local destinations and external fields. Partial opcode coverage cannot pass the dependency gate. |
| R02 C | Integrate real execution with script binding, factory/publication, primary/secondary update and event propagation. | Existing relevant drivers exercise the owned interpreter where they previously used its fixture; changed consumers receive complete native comparisons. |

The range and table above come from the [inventory review](ORIGIN_BOUNDARY_REVIEW.md).
Consumer evidence is in [factory](SCENE_ANIMATION_FACTORY.md),
[VM lifecycle](SCENE_ANIMATION_LIFECYCLE.md), [events](ANIMATION_EVENTS.md) and
the maintained `SceneAnimationScriptBinding.cpp`, `SceneAnimationUpdate.cpp`,
`AnimationVmEvents.cpp`, `StageSceneUpdate.cpp` and `StageSceneObjects.cpp`.

Compile a first complete natural C/C++ candidate early. Keep fixed native
destinations and numerical/event ordering. Add genuine caller contexts as
separate frontier recipes when necessary; do not enlarge every existing exact
producer graph merely because the interpreter now has source.

## R03 through R05 assemble reusable owners

R03 follows the [bounded dependency register](RENDERER_DEPENDENCIES.md): actual
chain execution, renderer state/buffer integration, drawing families, and
then background Stage resources, script/update, culling and layer publication.
Reuse the sourced renderer callbacks and device helpers. Resolve their remaining
geometry/private-ABI questions with actual callers. Stage background script and
the generic secondary script engine are distinct owners; do not merge their
instruction models. Exit with complete Stage acquisition/update/draw/destruction
ownership and explicit remaining product dependencies. Start from
[renderer construction](SCENE_RENDERER_CONSTRUCTION.md),
[drawing](SCENE_VM_DRAWING.md), [Stage lifecycle](STAGE_LIFECYCLE.md),
[Stage script](STAGE_SCRIPT.md), [mesh](STAGE_MESH_CONSTRUCTION.md) and
[culling](STAGE_CULLING.md).

The refined register separates device/resource work from conditional timing/
record paths. R03 C1 begins with flagged render-target release/recreation,
surface capture and baseline device state; Stage integration follows. Complete
frame/presentation closure waits for the R05/R07 timing/record contracts and
their missing lower services, then joins R08 orchestration. Do not satisfy those
conditional paths by leaving synthetic optional pointers null.

R04 proceeds through program installation/reference/stack services, call-frame
entry/thread scheduling, then actor construction/destruction/position/motion.
The generic interpreter already has full maintained source at `00467170` and
must be reused. Its frontier and actor-specific virtual instruction services
remain separate tasks. Exit with the supported script-to-actor contract and an
explicit list of game-specific services assigned to R06. Use
[programs](SCRIPT_PROGRAM.md), [calls](SCRIPT_CALLS.md),
[interpreter](SCRIPT_INTERPRETER.md), [construction](ACTOR_CONSTRUCTION.md) and
[lifetime](ACTOR_LIFETIME.md).

The active actor instruction work now follows the concrete
[dispatcher dependency order](ACTOR_INSTRUCTIONS.md): six actual argument bridges,
six supplied setup leaves and the complete primary-front animation creator,
master/selected-actor and animation/projection
services, then the remaining drop/session/projectile consumers before the full
17,740-byte dispatcher and real constructor/script/controller cycle. The exact
adapter and sourced globals do not close that instruction body. Preserve its
actual 356-opcode map and both difficulty tables rather than using decompiler
compact case IDs as opcode numbers.

R05 proceeds through references construction/startup and host callbacks, then
resource/retained-pool consumers and event notifications. The concrete event
caller package is `00420E70`, `00422CE0`, `0040E5E0`, followed by comparisons of
`00420F90`, `00422D70`, `00461D40` and `00461D80` in the genuine incoming context.
Direct cleanup services and the host state loader already have source; do not
restart them as missing bodies. Revisit their TU/EH frontiers only with new
caller evidence. Preserve captured allocations, late reloads and callback
publication order. Exit with session resource lifetime and notification
contracts that gameplay can use. See [host](SESSION_HOST_LIFETIMES.md),
[state](SESSION_HOST_STATE.md), [actor files](SESSION_ACTOR_FILES.md),
[pool](SESSION_RETAINED_POOL.md), [cleanup](SESSION_LOWER_CLEANUP.md) and
[events](SESSION_HOST_EVENTS.md).

## R06 through R08 close gameplay and scene flows

R06 first identifies actual registration roots and producers for each game
system, then implements spawn/construction, update/script services, draw
publication and destruction as one ownership chain. Use this default package
order: shared movement/position and object registries; player/shot production;
enemy/boss production and script services; projectile/laser production and
updates; collision, damage, cancellation and item creation; collection, score,
effects and HUD publication. Confirm those subsystem names and dependency edges
from the native callers before assigning addresses. Native cycles belong in
one package. A menu or gameplay-looking address alone is not a class identity.
The exit condition is identified source ownership for each gameplay transition,
including cleanup and the game-specific virtual services deferred from R04.

R07 groups audio device/decoder/buffer refill/playback/fade/shutdown, then replay
record/checksum/compression/file playback and persistence, followed by menu input
and configuration consumers. Reuse current keyboard/repeat and codec sources.
Tie replay input to the actual frame/input/random-state boundaries established
by R01/R06. Cover recording failure behavior and resource release rather than
treating successful file output as the whole contract. Use
[playback](MUSIC_PLAYBACK.md), [sound dispatch](SOUND_DISPATCH.md),
[replay lifetime](REPLAY_SESSION_LIFETIME.md), [menu input](MENU_INPUT.md) and
[menu animation](MENU_ANIMATION.md).

R08 reconstructs missing scene creation/startup/update/draw/state transitions,
then integrates the already sourced lifetime owners. Its source scenario list
is title to gameplay, pause/resume, continue/retry, Stage transition/retention,
record/playback selection, ending, return to title, and application shutdown.
Each transition must identify state/global ownership and registered callbacks.
Use [title](TITLE_SCENE_LIFETIME.md), [gameplay](GAMEPLAY_SCENE_LIFETIME.md),
[session](RUNTIME_SESSION_LIFETIME.md), [scene ownership](RUNTIME_SCENE_OWNERS.md)
and [shutdown](RUNTIME_SHUTDOWN.md). Fixture tests establish owned-source
protocols here; original/reconstructed game equivalence belongs to R10.

## R09 through R11 close and validate the product

R09 A revisits recorded code-generation frontiers with actual callers, data
definitions and TU relationships collected by earlier batches. Keep a concrete
question and next discriminating experiment for each frontier; matching sizes
or broad compiler-flag sweeps do not close it. Preserve accepted controlled
contexts while comparing additional production-context hypotheses separately.

R09 B reconstructs the CRT/game startup connection, complete global/data/vtable
and initializer ownership, Windows resources, imports, library selection and
object/link order. Account for all product-required code and executable gaps,
including previously excluded shared fragments and any reference-game bodies
retained only to constrain producer graphs. Implement real build execution in
`scripts/build.py` and populate the actual graph in `config/build.toml` only
from that evidence. Required services must have owned source or legitimate
native providers; product execution cannot depend on fixture services, original
code-byte transplantation or diagnostic address anchors.

R09 exits with a reproducible Windows i386 product and a precise statement of
remaining byte mismatches. Product linkage, function exactness and full-product
exactness remain separate claims. Keep closure/runtime flags false until their
corresponding evidence exists.

R10 compares original and reconstructed products using pinned private resources,
controlled input/replay, random state and frame progression. Exercise the R08
scenario list, resource failures, shutdown, and relevant rendering/audio paths.
Record the first divergence in state, event/registration order, resource
lifetime or output, then investigate the responsible owner. Separate source
fixture results from actual game observations, and keep original/candidate
settings and score state isolated. Retain the native baseline and scenario
commands before beginning R11 portability work.

## Open execution queue

The roadmap package **R04 C** remains open: actor construction, state/motion/
position and lifetime with genuine incoming contexts. Read [the handoff](RE_HANDOFF.md)
for the latest verified checkpoint and next selected source owner; this backlog
is not a separately active reconstruction goal. Reuse [installed SCPT execution](SCRIPT_EXECUTION.md),
[construction](ACTOR_CONSTRUCTION.md), [motion](ACTOR_MOTION.md),
[position](ACTOR_POSITION.md), [lifetime](ACTOR_LIFETIME.md) and the
[actor execution entry register](ACTOR_EXECUTION.md).
R04 B passes its bounded dependency gate through 35 actual providers, installed
instruction/frame/thread/scheduler execution in both lock modes and four complete
selected cold native contexts. Interpreter 7202/7194, frame 588/614, thread start
144/147 and scheduler 158/142 retain strict complete-size rejection. The corrected
interpreter manifest includes all 198 native fields; no new exact row follows.

The complete [state updater](ACTOR_STATE_UPDATE.md),
[creator](ACTOR_CONSTRUCTION.md), [all four global overrides and adapter](ACTOR_GLOBALS.md)
and [ending controller/effect prerequisites](SECONDARY_EFFECTS.md) are supplied.
State4727/native4773, creator 610/native 582 and controller 1752/native 1700 remain
complete native frontiers. The actual creator calls state before master-list
publication; no test shortcut or null hook closes the recursive cycle.

The full4154D0/17740 body now has a first maintained source candidate. Its full CFG, bounded opcode/difficulty
maps and [74-target direct-service register](ACTOR_INSTRUCTION_CALLEES.md) are
reviewed. Six argument bridges, six setup leaves and the actor animation factory
now have complete source with their own exact/frontier states in
[instruction contracts](ACTOR_INSTRUCTIONS.md). Actor-ID lookups, host/selected
helpers, presentation/UI, record-area and laser prerequisite sources are now
supplied with their individual exact/frontier states in the handoff. The
drop/filtered-cleanup package supplies412100/52 and414DC0/369. The subsequent
session/distortion owners also have source through their real lower services. Score40E730/41
and End40E5E0/321 now have source; score is exact in its actual End caller context.
The text pixel helpers44DC20/44D8B0 and GDI44E660/44E8E0 now have source, with
full native frontiers and actual GDI/D3D source execution. Sprite adapter4606B0 also has complete source with its own frame/register
frontier and real-provider examples. Right-aligned formatter460800 also has
complete source and actual-vararg/GDI/D3D checks, retaining a227/native225
frontier. Start40E060 now also has complete source through that chain, full
1264/native1400 comparison including all owned table bytes, and actual-provider
ANM/GDI/D3D checks. The reference-angle package is the actual record-emission
cycle40A250/2064 ->40AA60/2932 ->40B5E0/136 ->40A250. Its request409400/33,
newly inventoried record selector40D430/59 and polar40D640/30 prerequisites are
now cold complete exact; see [emission contracts](SESSION_ACTOR_EMISSION.md).
All three recursive owners now have complete source, full2060/2064,3320/2932
and132/136 comparison frontiers, and actual-provider recursive ANM/source checks.
The dispatcher cold comparison now retains14,120/native17,740,602 candidate
fields (597 bound; five anonymous constant fields left raw), and full16,964
differing/missing positions. It is nonexact and has no actual runtime execution
claim. Continue its actual table callbacks.4014F0/207 ASCII queue and4015C0/80
formatter are now cold complete exact, with actual real-CRT source protocols
passing. The437A80/637 prerequisite now has complete623/native637 source, all seven
fields and actual-provider geometry/transition examples, with an open codegen
frontier. All eight actual callbacks41AA70/41ABA0/41B4D0/41B5F0/41B740/
41BB40/41BD20/41BF50 now have complete first source and full native comparisons;
Track41BF50/193 is now cold complete exact; the other seven remain frontiers.
Thin state-member pointers recover the native ECX receiver and
observed table payload. Query/score and combined contact/damage/graze examples
pass real providers; the latter cover both locks. Independent real lookup
inputs and a natural first-match early return now close Track193, with a
same-context complete exact79 lookup. Next refine remaining callback vector/
local lifetime and caller contexts, close concrete laser virtual/data
dependencies, then execute the actual actor constructor/script/controller cycle. See
[callback contracts](ACTOR_INSTRUCTION_HOOKS.md) and [the dispatcher](ACTOR_DISPATCHER.md).
Exact codegen, native pool initialization and original/reconstructed runtime
remain separate. Use current ledger source mappings rather than historical
missing-provider counts. Preserve native
17,740-byte ownership; 16758 reachable code bytes are not a contiguous prefix.

The initial nine missing state services, damage/shot/area graph, item/drop
services and retained-effect families are now supplied. Their native frontiers
remain in [the current execution register](ACTOR_EXECUTION.md),
[cross-system contracts](ACTOR_CROSS_SYSTEM.md), [damage](SECONDARY_DAMAGE.md)
and [effects](SECONDARY_EFFECTS.md). Do not repeat completed lower reconstruction.
The actual cycle 414AF0 ->44A890 ->44AF00 ->412990 ->413840 still requires the full
concrete instruction dispatcher before runtime execution. Keep original input
lifetime, actual virtual services and VM+E0 versus sentinel+1E0 cells distinct.

The following paragraphs retain completed prerequisite gates and named producer
findings. Their older next-context observations are historical evidence; current
package selection comes from the queue above and [the handoff](RE_HANDOFF.md).

R04 A passes its bounded dependency gate through 27 actual providers, recursive archive/ANM/
SCPT acquisition, installed-data reference/stack examples and eight complete
selected cold contexts. Context initialization/selection/file-load preserve their
independent canonical exacts; installer/extension and lower acquisition retain
explicit native frontiers. Independent renderer input restores BeginLoad's real
receiver contract but does not close those mismatches. Warm construction/value-
init/loop/signed-size diagnostics also stay nonexact; do not repeat input/syntax
variants without new caller/TU evidence.

Reuse those maintained owners and the existing full generic interpreter.
Preserve call-frame metadata, argument evaluation effects and thread publication/
scheduling order while adding actor consumers.

[R03 C2](STAGE_EXECUTION.md) now passes its bounded dependency gate through a
96-provider real-CRT graph in both lock modes: actual archive/Pbg I/O, cipher/
decompression, ANM acquisition/decode/slots, Stage copy/cache/fixups/init,
activation/update/billboard drawing and teardown, together with the earlier
actual mesh/transition/draw paths. Complete selected resource comparisons retain
an exact 159-byte creator and explicit initializer/loader/destructor frontiers.
Independent registration input and a return-consuming warm diagnostic do not
close the priority/save differences. Actual ECL extension is the next useful
acquisition caller context; preserve historical accepted producers.

The sixteen-owner transition graph and both Stage countdown controls have
maintained source and real-CRT protocols; their remaining native frontiers stay
in [transitions](SCENE_TRANSITIONS.md) and [controls](STAGE_CONTROL.md).
[C1 surface capture](RUNTIME_SURFACE_CAPTURE.md) passes its actual resource/
pipeline/capture/release source gate; baseline state and both render-target
lifetime owners are cold exact. Full presentation/recovery still depends on
R05/R07 timing/record contracts before R08 orchestration. Source gates do not
close original TU/global data, native exact, product or runtime requirements.

[R03 B2](DRAWING_EXECUTION.md) passes all dispatcher-family, direct polyline and
world-buffer source examples, with one additional exact billboard wrapper.
[R03 B1](DRAWING_EXECUTION.md) closes strip exact codegen and integrates actual
strip/fan plus six dispatcher primitive modes. [R03 A2](RENDERER_EXECUTION.md) passes actual
renderer lifecycle/buffer, two-update/28-draw chain and R02 execution examples.
Its full constructor/destructor contexts remain nonexact and preserve the
independent accepted producers. [R03 A1](CHAIN_EXECUTION.md) passes its
source gate with both maintained chain executors, one complete exact draw owner
and passing real-CRT protocols. [R02 C](ANIMATION_CONSUMERS.md) passes actual execution
behind events, update/removal, factories/binding and host/settings notifications.
[R02 B](ANIMATION_VM_EXECUTION.md) supplies the complete interpreter and passes
its source gate with real-CRT examples and seven actual helper-context replays.
Its full 13,744/12,992-byte codegen frontier remains open.
[R02 A](ANIMATION_VM_ARGUMENTS.md) supplies all four argument/destination
helpers with three exact owners and one retained float-reader frontier.
[R01 C](GENERATED_ANIMATION.md) supplies the polar/generated-storage/callback
group with two exact polar owners and three retained frontiers.
[R01 A](ANIMATION_VM_TIMERS.md) closed both timer helpers with exact comparisons;
[R01 B](ANIMATION_VM_TWEEN_SETUP.md) supplies all six initializers with three
exact owners and three retained frontiers. The actual VM producer in R02 B
supplied the retained caller-context findings. Keep the remaining helper
frontiers for R09 TU/type convergence, with R03 rendering callers also informing
R01 C creation/update/draw. These packages supply the prerequisites for R03.
No broad archive/input/device rewrite is scheduled ahead of lower rendering.

The scoped register contains the concrete target lists, native ABIs, existing
providers, recursive binding edges, untracked caller/callback leads and assigned
later ownership obligations. R00 completion is an analysis result. R01 A/B/C and R02 A/B/C source gates pass;
R01 B/C and R02 A/B/C exact frontiers remain
explicit later convergence work.
The older host-event-first priority remains superseded; its leads are in R05.

For each active package, the handoff must name the batch/package, selected target
owners, required providers, dependency-gate result, exact/frontier results, and
one next package. An unresolved prerequisite gets its own explicit work item.
Record a failed hypothesis and the next useful experiment before leaving a
frontier. Do not resume whichever isolated function happens to look easiest.

Use the existing [working loop](RE_WORKFLOW.md) and explicit `--unit` selectors.
Native source changes require affected complete comparisons; a roadmap-only
change requires document/diff review and lightweight checkout checks. Compiler
and Ghidra execution remain serialized. Publication follows the current operator
instructions; local commits alone never authorize a push.
