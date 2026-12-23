# TH12 reconstruction handoff

Transfer checkpoint: 2026-12-23. This is a technical handoff, not an active
task, commit-prefix assignment, or authorization to publish. Start with
[AGENTS.md](../AGENTS.md) and the live Git status. Historical details live in
[the topic index](README.md), [the knowledge base](KNOWLEDGE_BASE.md), and
[checkpoint history](RE_CHECKPOINTS.md). The previous long handoff is also
available in Git at `f053772:docs/RE_HANDOFF.md`.

The last assignment asked for the largest and hardest owners first, small
related ones only as needed, frequent commits with plain messages (no agent
prefix or trailer), replay of affected units only, and modest CPU and memory
use. Follow the next operator's instructions where they differ.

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

Sizes are candidate/native, measured on 2026-12-23 at the transfer. "Aligned"
is the instruction count matched by the private diff helper and grants no
credit. None of these owners is exact.

| Owner and selected unit | Current result and next comparison |
| --- | --- |
| [Actor dispatcher `004154D0`](ACTOR_DISPATCHER.md#separate-selections-and-the-camera-context-2026-12-23) — `execute-secondary-actor-instruction` | **17,748/17,740**, 4,687/4,630 instructions, frame `308h` as in the original. Open: register allocation around the 321/323 tween writes, the private conventions of `41C6A0` and the scene publishers in this link, the order of the pair slots at `54h..68h`, and the unmerged 436 arms. |
| [Animation VM `00455630`](ANIMATION_VM_EXECUTION.md#compare-the-two-rounded-lanes-without-an-x87-exchange) — `execute-animation-vm` | **13,028/12,992**, `CCh/D4h` frame. Preserve both rounded resolver reads and their order. The shared rewind and private quad ABI remain open. |
| [Script interpreter `00467170`](SCRIPT_INTERPRETER.md#restore-the-three-8-byte-slot-memberships) — `run-secondary-script` | **7,166/7,194**, 1,935/1,941 instructions, native `120h` frame. Open: order of the first twelve 4-byte slots, merged opcode 87/89 store tails, inlined-pop base/index order. |
| [Retained item worker `00425C20`](SECONDARY_ITEM_UPDATE.md#restore-the-vector-step-float-predicates-and-box-locals) — `update-secondary-item-pool` | **5,044/5,072**, native `8Ch` frame, 1,019/1,268 aligned. Open: register assignment, release tail merging, cancel-block placement. |
| [Actor state `00413840`](ACTOR_STATE_UPDATE.md#alignment-tween-output-register-and-branch-layout-2026-12-23) — `update-secondary-actor-state` | **4,828/4,773**, 1,267/1,261 instructions, 889 aligned, `64h/5Ch` frame. Start with the [non-POD tween return](STAGE_TWEENS.md#the-return-type-read-in-place-by-native-callers): it gave 4,780 bytes, the native frame and 927 aligned, but breaks an exact stepper. |
| [Session host update `0041E020`](SESSION_HOST_UPDATE.md) — `update-session-host` | **3,992/3,976**, 901 aligned. Open: `10h/8h` frame (first factory result slot), digit-display and master-pointer registers. |

The main title page `0043FDE0` is now exact. Apply its findings first to the other
title pages ([notes](TITLE_SCENE_LIFETIME.md#exact-main-title-page-2026-12-23)): no
return inside a case, every switch arm written out, lookups that clear a stale id.
The counts below predate the `SelectMenuItem` member change; re-measure them.

Title pages still open, candidate/native: character 1,872/1,892; difficulty
1,592/1,604; high score 1,476/1,484; replay save 1,456/1,484; replay list
1,360/1,408; history 2,672/2,656; music 2,456/2,588; shot 1,280/1,396; stage
selection 1,028/1,016; scene dispatcher 1,176/1,184; replay selection drawing
1,215/1,180. The options owners are exact. Their shared source forms are in the
knowledge base.

The three [pause and replay menu owners](REPLAY_PAUSE_STATES.md#source-order-selection-references-and-the-selection-signature)
are exact. Their method applies to the other owners: register rotation and
`[base+index]` order late in a function depend on the
[temporaries created earlier](KNOWLEDGE_BASE.md#register-allocation-carries-across-switch-cases-2026-12-23).

Other substantial fronts: [runtime startup](RUNTIME_MAIN_LOOP.md),
[retained host and child interpreter](SESSION_HOST_UPDATE.md) and
[laser updates](LASER_FAMILY_INITIALIZATION.md). The [roadmap](RE_ROADMAP.md)
is useful for dependency order, not proof that any phase is complete.

Before rewriting a large owner, check the
[link-graph effects](KNOWLEDGE_BASE.md#link-graph-composition-alignment-and-accessor-shapes-2026-12-23):
anchored callees, unrelated support sources and probe callers all change
private conventions. Ignored local helpers for this are described in
`.analysis/helpers/README.md` when that directory is present.

## Resume and replay only affected owners

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
```

Example scoped comparison for the actor state updater. Its strict comparison
is expected to reject the extent; the CRT fixture and the accepted callback
that shares its context probe must pass.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-actor-state
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-actor-state
scripts/repo-python scripts/test-secondary-actor-state.py
scripts/repo-python scripts/replay-exact-units.py --unit session-owner-4534-update-callback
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
prefixes, operational Java state, tool selections and `.analysis/helpers/`.
Do not repack, prune, rewrite, or push as part of transfer. If the operator has
not assigned the incoming agent a commit convention, ask; do not inherit the
outgoing one.
