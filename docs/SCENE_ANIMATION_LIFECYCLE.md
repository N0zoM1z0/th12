# Scene VM lifetime, update and Stage construction

This batch extends the reviewed creation graph with real Stage array
construction, VM destruction/removal, both list updates and their registered
callbacks, and two interpreter-facing creation owners. TH10's `AnmManager.cpp`
provided the list/pool structure; TH11's `StageLifecycle.cpp` and
`StageResource.hpp` supplied the member-array construction pattern. Each TH12
boundary, field and callback order was checked independently.

| Entry | Owner | Native bytes | Candidate bytes | Result |
| --- | --- | ---: | ---: | --- |
| 004026E0 | DestroySceneAnimationVm | 34 | 34 | exact |
| 00402970 | ConstructStageSceneStorage | 186 | 186 | exact |
| 00402F40 | CreateStageSceneStorage | 159 | 159 | exact |
| 00460C30 | SceneAnimationPrimaryUpdateCallback | 10 | 10 | exact in actual renderer-construction context |
| 00460C40 | SceneAnimationSecondaryUpdateCallback | 10 | 10 | exact |
| 00460FE0 | UpdateSceneAnimationPrimary | 227 | 241 | frontier |
| 004610D0 | UpdateSceneAnimationSecondary | 243 | 246 | frontier |
| 00461450 | RemoveSceneAnimationVm | 325 | 325 | exact |
| 00461720 | CreateRelatedSceneAnimationVmId | 282 | 284 | frontier |
| 00461840 | CreateInheritedSceneAnimationVmId | 216 | 216 | exact |

The two ten-byte callbacks at 00460C30/00460C40 were missing from the initial
function inventory. Their five-instruction bodies, adjacent CC padding and
absence of interior references were explicitly reviewed without database
mutation. Renderer-constructor address uses 0045E15D/0045E1A2 establish their
registration role. All ten native bodies have complete code/CFG review: every
instruction is reachable, every non-call branch stays in the owner and no
inline data is present. Source presence, exact comparison, origin attribution
and whole-product linkage remain separate. Original names, authorship, nominal
classes and production TU organization remain unknown.

## Member lifetime and genuine callback producers

The 34-byte VM destructor frees the optional block at +478, then clears that
pointer. It has an ordinary ECX receiver. Both owning deletion and vector
unwinding use this same destructor. The reviewed full allocation/stride remains
4B4; the physical view now names parent +3C, draw-layer next +1C, update callback
+488 and release callback +490 alongside the earlier event callback +494.

Stage construction at 00402970 owns 3724 bytes. Seven timer members clear flag 1
before the constructor body. Two genuine arrays hold eight VMs at +1CC and three
at +2794, with native compiler-generated constructor/destructor callbacks and
partial-array unwind handling. The body then clears all 3724 bytes and sets
Stage flag 2, including clearing the sprite=-1 values just installed by the VM
constructors. These real array uses provide the constructor-address escape that
was missing from the earlier allocation graph; no artificial callback was added.

Stage creation allocates 3724 bytes, attempts construction, calls initialization
even for a null allocation result, and deletes the object when initialization
returns nonzero. Initialization at 00402A40 and full Stage
destruction at 00402CC0 now have maintained source, alongside loading and the registered callbacks; see
[STAGE_LIFECYCLE.md](STAGE_LIFECYCLE.md). The physical StageSceneStorageView
preserves the earlier Stage script/resource projections and shared globals.

## Removal protocol

Removal updates all four possible registry head/tail cells before invoking
VM +490. The callback runs while the VM's two nodes remain linked, occupancy is
still set and the optional allocation remains live. Node unlinking then reloads
next/previous, so callback changes affect the links repaired by the owner.

A draw node whose previous pointer is null walks its following nodes, clears
each VM's parent +3C and sets destruction flag 10000000. Attached draw nodes skip
this marking pass. The draw node itself is unlinked afterward. Inline pool
membership uses the renderer's actual 4096-element address range. Pool removal
clears its occupancy byte and frees/clears +478; it does not reset the VM, ID,
callbacks, script or other state. Heap removal uses destruction and deallocation.
TH10's reset-on-pool-release policy is different and must not be copied.

## Updates and layer chains

Both owners save the registry next node before callbacks or interpreter
execution. They increment renderer +B8 once for every visited entry, including
entries removed before execution. Native private receivers are EDI for the
renderer and ESI for the VM used by removal. The real registered wrappers take
one ECX context and preserve EDI around their call.

Primary update clears thirty draw-layer heads and preserves the incoming
processed count. Destruction flags remove immediately. A nonzero update-callback
result also removes immediately and skips interpretation. A nonzero interpreter
result removes the VM; otherwise the live layer selects a tail and the VM is
appended through +1C. The native primary owner has no layer-index guard.

Secondary update clears heads 30/31 and resets the processed count before
walking its own list. It invokes the same update callback but ignores its
return value. The interpreter still controls removal. Surviving layers other
than 30/31 are forced to 30. Both paths preserve saved-next iteration and reload
MainRuntime flag 8000 before unlocking critical section 9; no cached lock flag
or exception guard was added.

The thirty-two embedded layer-head VMs start at renderer +8856C8. Heads30/31
are +88E3E0/+88E894 and end immediately before the existing ID counter +88ED48.
They share g_RenderBatch's storage with the earlier list, queue and pool views.

## Related and inherited creation

Related creation increments document +130, allocates, copies the parent's layer
without the general factory's negative-layer test, sets `flags2` bit 0 and clears
the offset. It binds and executes before storing parent +3C. Flags 2/4 select
front/secondary registry publication; flag 1 has no coordinate effect here.
Publication precedes insertion after the parent's draw node, preserving that
node's old successor. Busy/missing binding still publishes and attaches the
cleared VM, whose draw-node owner remains null.

Inherited creation captures layer and offset before binding, then reloads the
source's rotation +24 and position +424 after interpretation. Those later values
populate child rotation +24 and extra offset +43C. This is not a complete VM copy:
parent remains null, no draw relationship is created, and position +424 remains
the bound VM's own value. Failed binding still receives the later copied fields
and a primary-back ID. Both owners preserve document-counter and lock ordering.

## Verification and retained scope

The producer groups follow the actual dependencies. Creation owners retain the
maintained menu, file-binding, pool/publication and related-creation graph, plus
the real Stage constructor-address provider. Stage construction/creation now
uses the actual Stage loader, initialization, destruction, chain, resource,
animation-document and log providers. Update/removal uses its actual registered
wrappers,
both loops, removal and the Stage/VM constructor provider. Unrelated menu and
sound sources are excluded from those latter groups. Each exact owner requires its own
complete current cold comparison. Size equality and diagnostic ABI similarities
do not grant credit. The native absolute/control manifest is audited from every
decoded operand, independently of native PE relocation metadata.

Cold comparison accepts VM destruction 34, Stage construction 186, VM removal 325
and the secondary update callback 10. The real Stage callback producer also
closes allocation's complete 200-byte owner. Earlier construction 107 and Reset 315
retain zero differences. Their native field bindings, including the Stage
constructor's generated EH handler and both vector callbacks, are complete.
The original twenty-unit comparison is retained under
`.analysis/scene-vm-lifecycle/`. The subsequent Stage lifecycle batch replays all
nineteen owners affected by StageSceneStorage.hpp; the independent normal-COFF
VM constructor does not include that header. No unrelated
historical menu, sound or stage-tween unit was rebuilt for the shared VM header.
The superseded combined producer and first removal spelling are preserved in
the private history directory. Only zero-difference owners enter the exact
ledger; the measured frontiers in the table remain uncredited.

Stage creation now passes its complete 159-byte comparison with the real full
destructor body. The natural linked graph recovers the native stack receiver
without changing the public C++ declaration; see [STAGE_LIFECYCLE.md](STAGE_LIFECYCLE.md).
The earlier unrooted primary wrapper folded into a five-byte jump. The complete
renderer constructor now supplies its real address use at 45E15D. A separate
cold primary-TU recipe with that actual source recovers all ten native bytes
and its one callee field with zero differences; see
[SCENE_RENDERER_CONSTRUCTION.md](SCENE_RENDERER_CONSTRUCTION.md). The existing
secondary callback context remains separately accepted. Native update frames
align to 8; a private normal-COFF trial with 32 tail slots grew to
250/270 bytes and gave secondary a 128-byte frame instead of native 8. That trial
is not retained as source or credited. No inert padding or unused callback was
added to evade these guards.

`scripts/test-scene-animation-lifecycle.py` builds the maintained sources with
real VC9 i386 code, CRT and Win32 critical sections. Its explicit fixture
supplies the animation interpreter. Stage-specific
examples have moved to `scripts/test-stage-lifecycle.py`, which executes the
maintained Stage lifecycle and real chain/document/log cleanup.
Real member callback entries implement the observed ECX receiver without an
unused register argument. Examples cover callback-before-unlink/occupancy-clear,
callback-mutated links, pool and heap removal, child marking, primary/secondary
callback-return differences, saved-next iteration, layer chains/clamping,
processed counters and lock-flag reload. Creation examples cover all related
publication routes, binding failures and interpreter mutation of inherited
state. The Stage driver covers complete construction bytes, real 8+3 member arrays,
member destruction and creation success/failure cleanup.

The existing scene-factory and integrated menu examples are also rebuilt for the
VM header change. Original animation resources, full Stage script interpretation and culling,
full interpreter execution and dual-runtime original-game equivalence remain open.
The diagnostic address-anchor images are never executed. Private reviews,
operand/CFG audits, comparison reports and test logs live under
`.analysis/scene-vm-lifecycle/`. Superseded compiled snapshots were pruned during
handoff cleanup; see [artifact retention](RE_ARTIFACTS.md). All commits remain
local.

## Actual creation and interpreter graph

An independent dynamic file/script/layer/position/flags probe retains
all four publication routes, the actual title slot creation caller,
the related and inherited creation services and their real interpreter
caller. The reduced selected graph includes the actual VM constructor,
reset, pool, publication and script binding implementations. It avoids
the previous constant-argument specialization of the general factory.

CreateInheritedSceneAnimationVmId at 461840/216 now matches strictly:
copying the layer before setting the creation flag and constructing
the local returned ID from the published value restores the native
copy and lock-release sequence. Intermediate linked trials included
209, 211, 213, 215, 218, 222 and 227 bytes; the retained natural
expression and statement order produce 216. A fresh selected primary
cold comparison binds all eleven fields and every byte with zero
differences. The real-CRT scene-animation-lifecycle fixture passes,
including inherited source mutation during binding and busy-file
creation. The same fresh graph has a 284/native282 related-creation
primary and 363/native369 general-factory support contribution, with
all fourteen/eighteen external occurrences respectively mapped.
Neither receives exact credit. Transitive interpreter boundaries
remain open; this graph is not a runnable original-game replacement.


## Interpreter-owned related creation follow-up

The related-child body is now maintained as the named C++ owner
`CreateRelatedSceneAnimationVmInternal` in `SceneAnimationRelations.cpp`.
The public `CreateRelatedSceneAnimationVmId` entry remains a thin wrapper
for the independent factory/test caller; the animation interpreter calls
the body directly. This keeps the actual five interpreter call sites on the
real implementation instead of routing them through a compatibility wrapper.

The native instruction order at `00461754`-`00461791` loads the parent's
layer before setting VM `flags2` bit 0. The source now uses that same order,
then clears the offset, binds the script, stores the parent, publishes the
ID and inserts the child draw node. The real-CRT scene lifecycle and animation
VM execution examples pass after this ownership split.

The helper remains a measured frontier, not exact: its cold standalone
factory context is 284/native282 bytes, while the actual interpreter graph
produces a 280-byte helper contribution. The five native call sites at
`00455BAC`, `00455BE4`, `00455C7B`, `00455CB9` and `00455CF7` pass the file
through EDI and the flags through EAX, with hidden result/script/parent on
the stack and `RET 12`. In the actual interpreter graph, VC9 instead uses
EAX for file and passes flags on the stack, making the helper `RET 16`.
No assembly bridge or padding is used; exact ABI recovery remains open.
