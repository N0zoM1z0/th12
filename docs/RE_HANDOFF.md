# TH12 reconstruction handoff

Transfer checkpoint: 2026-12-21. This is a technical handoff, not an active
task, commit-prefix assignment, or authorization to publish. Start with
[AGENTS.md](../AGENTS.md) and the live Git status. Historical details live in
[the topic index](README.md), [the knowledge base](KNOWLEDGE_BASE.md), and
[checkpoint history](RE_CHECKPOINTS.md). The previous long handoff is also
available in Git at `f053772:docs/RE_HANDOFF.md`.

## Status and authority

Reconstruct the original Japanese TH12 1.00b Windows i386 executable. The
ignored, read-only `resources/th12.exe` and pinned VC9 RTM toolchain are the
comparison inputs. [Generated progress](PROGRESS.md) supplies the current
counts; the inventory is still open, so there is no verified full-game
denominator. [`config/build.toml`](../config/build.toml) is an open skeleton,
not a runnable reconstruction. Never run diagnostic address-anchor images
as the game.

| Fact | Authority |
| --- | --- |
| Native extents and source roles | [`functions.csv`](../config/functions.csv) |
| Boundary and origin decisions | [`function-boundaries.csv`](../config/function-boundaries.csv), [`function-origins.csv`](../config/function-origins.csv) |
| Source mappings | [`implemented.csv`](../config/implemented.csv), [`reccmp-functions.csv`](../config/reccmp-functions.csv) |
| Accepted complete exact units | [`matches.csv`](../config/matches.csv) |
| Selected producer and binding recipes | [`match-units.toml`](../config/match-units.toml) |

Only a complete, target-bound cold comparison with zero differences earns
exact credit. An extent match, binding roster, isolated case match or CRT
fixture is not enough. Private register conventions may change between LTCG
producer graphs even when one provider body is already accepted elsewhere.

## Large owners to resume

These are selected observations, not promises of on-disk outputs. Sizes are
candidate/native. Pick one owner and a concrete mismatch, read its rejected
controls, and check complete affected contributions before selecting a change.

| Owner and selected unit | Current result and next comparison |
| --- | --- |
| [Actor dispatcher `004154D0`](ACTOR_DISPATCHER.md#natural-pair-tween-locals-and-the-relative-creation-name) — `execute-secondary-actor-instruction` | **17,600/17,740**, 4,631/4,630 instructions, `2F8h/308h` frame. Preserve 263/272's live owner/VM operand refresh. Open: the 16-byte frame difference, merged 321/323 selections, the 272 shared release and 522/518 arm gaps; the [real actor creator](ACTOR_CONSTRUCTION.md#restore-the-creators-in-body-timer-assignment) has 14 register differences in this graph. |
| [Animation VM `00455630`](ANIMATION_VM_EXECUTION.md#compare-the-two-rounded-lanes-without-an-x87-exchange) — `execute-animation-vm` | **13,028/12,992**, 435 fields, 112 entries. Preserve both rounded resolver reads and their order. CCh/D4h frame, shared rewind and private quad ABI remain open. [Generated creator](GENERATED_ANIMATION.md#retain-one-position-snapshot-across-generated-creation) is 803/805 in this graph. |
| [Script interpreter `00467170`](SCRIPT_INTERPRETER.md#restore-the-three-8-byte-slot-memberships) — `run-secondary-script` | **7,166/7,194**, 1,935/1,941 instructions, native `120h` frame and 8-byte slot membership. Open: order of the first twelve 4-byte slots, the merged opcode 87/89 store tails and inlined-pop base/index order. |
| [Retained item worker `00425C20`](SECONDARY_ITEM_UPDATE.md#restore-the-vector-step-float-predicates-and-box-locals) — `update-secondary-item-pool` | **5,044/5,072**, native `8Ch` frame, 1,020/1,268 instructions aligned with the real callee owners and variable-argument callers linked. Vector step, float height predicates, box vectors and the `>= 0` speed tests are restored. Remaining: register assignment, release tail merging and cancel-block placement. |
| [Title main page `0043FDE0`](TITLE_SCENE_LIFETIME.md#alias-visible-globals-and-the-shared-factory-temporary) — `update-title-main-page` | **5,076/5,092**, 1,527 of 1,535 instructions, 1,384 aligned. The factory temporaries now share the native slot. Open: callee-saved pushes before the state switch, the delayed difficulty register and block layout. [General file creator](SCENE_ANIMATION_FACTORY.md#recover-the-factory-bind-order-and-the-unseeded-result) is 369/369 with 18 roles but still fails strict layout. |
| [Session host update `0041E020`](SESSION_HOST_UPDATE.md) — `update-session-host` | **3,992/3,976**, 901 aligned instructions. Native aligned frame and `EDI` receiver. Open: frame `10h` against `8h` (first factory result slot), digit-display and master-pointer registers. |
| [Actor state `00413840`](ACTOR_STATE_UPDATE.md#publish-the-distortion-slot-through-the-actual-file-creator) — `update-secondary-actor-state` | **4,654/4,773**, 139/141 roles. Preserve slot publication before positioning. Two late distortion reads and the `60h/5Ch` frame are the next gaps. Check [damage](SECONDARY_DAMAGE.md#share-the-sustained-shot-timer-predicate), position and motion providers in the actual state graph, not only standalone. |

The smaller title pages share source forms (member selection access, the
inline row clamp, one input predicate and local factory results; see the
knowledge base). Current candidate/native sizes: options owner exact; scene
dispatcher 1,176/1,184; character page 1,872/1,892; high score page
1,476/1,484; replay save page 1,456/1,484; replay list page 1,360/1,408.
None of these pages has exact credit.

The [pause and replay menu owners](REPLAY_PAUSE_STATES.md#source-order-selection-references-and-the-selection-signature)
are close: modes 1-11 `004329A0` 3,428/3,428 with one differing byte, modes
12-19 `00433BB0` 3,288/3,284 and modes 20-26 `00434900` 3,256/3,240. Resume at
the stage score update in the last two.

Other substantial fronts: [runtime startup](RUNTIME_MAIN_LOOP.md),
[retained host and child interpreter](SESSION_HOST_UPDATE.md),
[title options](TITLE_SCENE_LIFETIME.md#join-the-final-visible-tens-lookup), and
[laser updates](LASER_FAMILY_INITIALIZATION.md). The [roadmap](RE_ROADMAP.md)
is useful for dependency order, not proof that any phase is complete.

## Resume and replay only affected owners

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
```

Example scoped comparison for the current item worker and its directly
changed, accepted transition. The worker's strict comparison is expected to
reject its extent; the transition's independent cold replay must pass.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-item-pool
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-item-pool
scripts/repo-python scripts/test-secondary-item-update.py
scripts/repo-python scripts/replay-exact-units.py --unit try-secondary-item-ending-transition
```

Use the manifest to select affected callers; a shared header alone is not a
reason to replay a historical cohort. Use `compare-coff-function.py` for
normal COFF. Run `verify-toolchain.py --execute` after setup or compiler/Wine
changes. Keep Wine/analyzer work serialized at low priority and one CPU,
with bounded Java heap. Use `scripts/repo-python scripts/ghidra.py check` for
the existing project; initialize only if missing. See [shared tools](SHARED_TOOLS.md).

## Transfer and storage

The transfer removed complete generated build families, private experiment
outputs and Python bytecode under the [artifact policy](RE_ARTIFACTS.md).
Missing receipts are intentional; cold-build only the next selected unit.
Topic notes may cite historical paths that no longer exist. Preserve the
private target and game installation, analyzer project, both TH12 Wine
prefixes, operational Java state and tool selections. Do not repack, prune,
rewrite, or push as part of transfer. If the operator has not assigned the
incoming agent a commit prefix, ask; do not inherit the outgoing prefix.
