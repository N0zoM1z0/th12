# Stage activation and transition controls

Actual initialization registers disabled Stage chains and allocates raw object
VM storage. Three reviewed controls supply the missing activation/countdown
behavior before the loading/lifetime source gate can be accepted. Names below
are reconstruction labels; original names, class/TU identity and origin remain
indeterminate.

| Entry | Full native bytes | Candidate bytes | Native/candidate fields | Cold result |
| --- | ---: | ---: | ---: | --- |
| ActivateStageSceneStorage 4056E0 | 254 | 251 | 3/3 | Full-size rejection |
| BeginRetainedStageSceneTransition 4057E0 | 161 | 161 | 6/6 | Exact with /Ob2 |
| BeginPrimaryStageSceneTransition 405890 | 103 | 103 | 3/3 | Exact |

Canonical full-byte disassembly and target-attested read-only references retain
the existing reviewed boundaries. Activation's mapped analyzer body contains
242 bytes; its twelve internal skipped alignment/jump bytes remain part of the
full 254-byte owner. There are no outside interior entries. The other two
owners have contiguous bodies, no interior references and following padding
excluded. No analyzer project mutation or origin reclassification is required.

## Activation protocol

Activation captures the primary Stage once and enables bit two on update, draw
and overlay elements. It sets each object's complete flag byte to one, then
walks every nonnegative-kind primitive, using its signed script ID and actual
byte stride. A single flat VM index advances across all objects. Each selected
raw VM receives actual reset, parameter-byte stores at 49D/49C and actual file
binding/ANM execution. Only afterward is the index's low word written back to
the primitive. Existing primitive VM indices do not choose the destination.

The file/script inputs are captured before reset. Binding performs its own
observed reset; that call is retained. The Stage script cursor becomes script
base even when the signed object count is zero/negative. Activation does not
reset the Stage script clock, enable a guessed script flag or initialize other
Stage VM arrays. It requires valid chain/data/allocation inputs, as native does.

The complete 251-byte candidate retains conditional register saves and a
sixteen-byte local frame; native saves registers earlier and reserves twenty
bytes. The exact guard rejects its extent. No dummy local, padding or forced
register convention is added.

## Retained and primary countdowns

The retained control captures the secondary Stage before allocation, creates
actual transition `(2,30,0,0,0,11)`, sets its Stage timer to thirty and ORs flag two.
The native body inlines allocation, member construction, full clear and actual
initializer; the natural source calls the real factory. The initial /Ob1 context
kept that call and produced 122 bytes/four fields. The bounded /Ob2 actual-provider
context now naturally inlines it and produces the complete native 161-byte
owner. All six linked fields and every owned byte replay with zero differences.
No source body, ABI declaration or alignment padding was changed to obtain it.
Original production TU/profile convergence remains open.

The primary control captures the primary Stage, sets its timer to sixty and ORs
flag four. Actual SetStageTimer supplies lazy initialization and preserves the
observed previous/current/fraction/scale/flags protocol. The complete primary
PE/MAP/PDB contribution and all three fields cold-replay exactly. Both complete results enter the exact ledger.

The direct orchestration caller is reviewed native 4227C0/989: it invokes
activation at 42282C, then, when retained Stage is present, retained transition
at 422839 and primary transition at 42283E. That larger session/gameplay update
owner belongs to R08 and is not replaced by a stub here. Its later retained-hide
check and destruction remain part of that orchestration obligation.

## Actual source execution

The control checkpoint used 74 actual owned translation units; the current
driver extends it through [actual resource acquisition](STAGE_RESOURCES.md).
Both
locking modes cover three actual Stage callbacks, three primitive bindings
across two objects, ignored old VM indices, different primitive kinds, preserved
VM offset/layer, independent ANM markers and clocks, script-cursor reset and
empty/negative object counts. Actual update/draw dispatch runs the enabled Stage
callbacks; no owned activation/binding/execution provider is replaced.

Retained control creates the actual increasing-alpha fade, verifies priority
fourteen/eleven, executes drawing, releases it through actual update dispatch,
and runs all thirty overlay decrements until the retained Stage hides. Primary
control starts the real sixty-frame protocol, covers the initial update gate,
59/29 boundary behavior, actual decreasing-alpha fade creation/drawing/cleanup
and final Stage flags. Shared clock/chain protocols use actual Win32 locks and
the maintained providers. Synthetic SDK inputs and Wine math remain source
integration evidence, not original/reconstructed game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit activate-stage-scene-storage --unit begin-retained-stage-scene-transition --unit begin-primary-stage-scene-transition
scripts/repo-python scripts/compare-linked-function.py --unit activate-stage-scene-storage
scripts/repo-python scripts/compare-linked-function.py --unit begin-retained-stage-scene-transition
scripts/repo-python scripts/compare-linked-function.py --unit begin-primary-stage-scene-transition
scripts/repo-python scripts/test-stage-execution.py
```

Next complete actual Stage loading/acquisition/init/teardown with these controls
available. Keep scoped source gates, native exact, native product and original/
reconstructed runtime closure separate.


## Bounded inlining comparison

Native retained control contains actual allocation/member construction/full clear/
initializer operations. This concrete missing-inlining difference justified one
VC9 /Ob2 comparison over the direct retained-transition dependency graph, with
independent dynamic factory/timer inputs and an escaping retained-owner address.
All owned callees use actual source. The complete primary contribution is exact
at 161 bytes and six fields. Its accepted recipe is separate from the earlier
/Ob1 122-byte frontier; it does not prove original production TU partition or
that every caller should use /Ob2. The 74-provider execution examples already
exercise the unchanged source and real allocation/timer/transition protocols.

```bash
scripts/repo-python scripts/build-match-unit.py --unit begin-retained-stage-scene-transition-inline
scripts/repo-python scripts/compare-linked-function.py --unit begin-retained-stage-scene-transition-inline
```
