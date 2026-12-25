# TH12 reconstruction handoff

Transfer checkpoint: 2026-12-24. This is a technical handoff, not an active
task, commit-prefix assignment, or authorization to publish. Start with
[AGENTS.md](../AGENTS.md) and the live Git status. Historical details live in
[the topic index](README.md), [the knowledge base](KNOWLEDGE_BASE.md), and
[checkpoint history](RE_CHECKPOINTS.md). Earlier long handoffs are available
in Git, for example `f053772:docs/RE_HANDOFF.md`.

The last assignment asked for the largest and hardest owners first, small
related ones only as needed, frequent commits with plain messages (no agent
prefix or trailer), replay of affected units only, and modest CPU and memory
use. Follow the next operator's instructions where they differ. The machine is
shared with other reconstruction checkouts; leave their processes alone.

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

## Closed since the previous transfer

The session host update `0041E020`, both text surface renderers `0044E660` and
`0044E8E0`, the sprite text adapter `004606B0` and the formatters `00460760`
and `00460800` are exact ([text chain](SPRITE_TEXT.md#exact-comparison-2026-12-24)).

## Large owners to resume

Sizes are candidate/native. "Aligned" is the instruction count matched by the
private diff helper and grants no credit. None of these owners is exact. Only
the first row was measured on 2026-12-24; the others date from 2026-12-23, so
re-measure before relying on them.

| Owner and selected unit | Current result and next comparison |
| --- | --- |
| [Retained animation interpreter `0041FCC0`](SESSION_HOST_UPDATE.md#status-and-leads-2026-12-24) — `execute-session-retained-animation` | **4,304/4,468**, 1,217/1,264 instructions, frame `50h`/`48h`. Callee conventions now match. Open: the 8 extra frame bytes, one tail merge, register order. |
| [Actor dispatcher `004154D0`](ACTOR_DISPATCHER.md#separate-selections-and-the-camera-context-2026-12-23) — `execute-secondary-actor-instruction` | **17,748/17,740**, 4,687/4,630 instructions, frame `308h` as in the original. Open: register allocation around the 321/323 tween writes, the private conventions of `41C6A0` and the scene publishers in this link, the order of the pair slots at `54h..68h`, and the unmerged 436 arms. |
| [Animation VM `00455630`](ANIMATION_VM_EXECUTION.md#compare-the-two-rounded-lanes-without-an-x87-exchange) — `execute-animation-vm` | **13,028/12,992**, `CCh/D4h` frame. Preserve both rounded resolver reads and their order. The shared rewind and private quad ABI remain open. |
| [Script interpreter `00467170`](SCRIPT_INTERPRETER.md#restore-the-three-8-byte-slot-memberships) — `run-secondary-script` | **7,166/7,194**, 1,935/1,941 instructions, native `120h` frame. Open: order of the first twelve 4-byte slots, merged opcode 87/89 store tails, inlined-pop base/index order. |
| [Retained item worker `00425C20`](SECONDARY_ITEM_UPDATE.md#restore-the-vector-step-float-predicates-and-box-locals) — `update-secondary-item-pool` | **5,044/5,072**, native `8Ch` frame, 1,019/1,268 aligned. Open: register assignment, release tail merging, cancel-block placement. |
| [Actor state `00413840`](ACTOR_STATE_UPDATE.md#tween-result-type-and-private-motion-convention-2026-12-23) — `update-secondary-actor-state` | **4,764/4,773**, 1,259/1,261 instructions, native `5Ch` frame, 1,082 aligned ignoring stack slots. Open: slot order, register rotation around the inlined script selection, and the unthreaded second distortion test. |

## Fast measurements, 2026-12-25

Candidate/native sizes from the private fast builder. None is exact.

| Unit | Size | Note |
| --- | --- | --- |
| `execute-session-retained-animation` | 4,388/4,468 | Frame `50h`/`48h`; styled-text tails still merge; completion case 12 bytes short |
| `create-secondary-item` | 1,799/1,798 | Position still arrives in EAX; other link contexts swap EBX/EBP |
| `initialize-secondary-ribbon-effect` | 1,511/1,511 | 437/437 instructions; one `LEA EDI` sits one instruction early in the history copy |
| `run-secondary-ending-controller` | 1,704/1,700 | Frame `70h` as native; register order remains |
| `update-ending-script` | 1,604/1,664 | Effect replacement: the target indexes `effectIds` before reading the returned ID, keeping the four copies apart; the candidate reads first and merges the tails |
| `cull-stage-scene-object` | 1,484/1,503 | Native `1F4h` frame; delta copy and register order remain |
| `update-title-stage-selection` | 1,016/1,016 | Six hunks, index evaluation order |
| `area-laser-infinite` | 1,613/1,594 | 453/453 instructions; native copies operator temporaries through integer registers |
| `area-laser-line`, `area-laser-line-rectangle` | 1,593/1,537, 1,541/1,583 | |
| `tick-session-actor-record` | 1,630/1,586 | |
| `initialize-session-references` | 1,568/1,557 | |
| `update-reference-active-state` | 1,631/1,606 | |
| `laser-line-packed-commands`, `laser-curve-packed-commands` | 1,596/1,604, 1,684/1,712 | |
| `update-stage-scene-storage` | 1,789/1,742 | |
| `start-replay-session` | 1,438/1,487 | |

Tried on 2026-12-25 without gain, so do not repeat them:

- Plain COFF for the remaining math, laser initialization or script-binding
  sources in the actor dispatcher, animation VM, item worker, actor state and
  retained interpreter links. No size or alignment improvement worth keeping;
  the laser packed-command links did gain slightly from it.
- Animation VM float operand helpers. The native VM keeps the instruction in
  ESI and the candidate in EDI; per-case edits did not change that assignment.
- Stage selection: local pointer, reference and two-dimensional record forms
  all produce the same code.

Small open items next to the text chain:

- The centered formatter `004608F0` is 213/213 with 13 differing stack offsets:
  the target keeps one more unused 4-byte slot below its buffer.
- The text workspace's static constructor `0044D570` and its release forwarder
  `0044D5A0` are not in the function inventory.

The main title page `0043FDE0` is exact. Apply its findings first to the other
title pages ([notes](TITLE_SCENE_LIFETIME.md#exact-main-title-page-2026-12-23)): no
return inside a case, every switch arm written out, lookups that clear a stale id.
Title pages still open, candidate/native, measured 2026-12-25: difficulty
1,588/1,604; high score 1,468/1,484; replay save 1,480/1,484; shot
1,372/1,396; music 2,568/2,588; stage selection 1,016/1,016. Character 1,872/1,892,
history 2,672/2,656, replay list 1,360/1,408, scene dispatcher 1,176/1,184 and
replay selection drawing 1,215/1,180 are older figures. The options owners are
exact. Their shared source forms are in the knowledge base.

- Replay save: nine hunks. The target copies both names with a pointer
  difference (`[eax+edx]`), the candidate with two pointers. Local pointers,
  reference forms, `#pragma intrinsic` and extra temporaries earlier in the
  function do not change it.
- Difficulty: the target keeps zero in EDI in the Extra branch and reloads
  EBX before the fourth rank check. Workspace and clear-check helper shapes do
  not produce either.
- High score: the cursor-zero `return 1` is a `break`, which gives the native
  late `EBX`/`ESI` saves. The candidate still keeps 0 and 1 in EBX/EBP where the
  target pushes immediates and never saves EBP.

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

The official builder compiles one translation unit at a time. A large link
such as the interpreter's (143 units) took about 30 minutes on the loaded
machine, so iterate with `.analysis/helpers/fast.py` (cached objects) and use
the official build for the result you record.

Use the manifest to select affected callers; a shared header alone is not a
reason to replay a historical cohort. Use `compare-coff-function.py` for
normal COFF. Run `verify-toolchain.py --execute` after setup or compiler/Wine
changes. Keep Wine/analyzer work serialized at low priority and one CPU,
with bounded Java heap. Use `scripts/repo-python scripts/ghidra.py check` for
the existing project; initialize only if missing. See [shared tools](SHARED_TOOLS.md).

## Transfer and storage

The transfer removed `build/`, private experiment sources and Python bytecode
under the [artifact policy](RE_ARTIFACTS.md). Missing receipts are intentional;
cold-build only the next selected unit. The first `fast.py` build after this
also refills its object cache. Topic notes may cite historical paths that no
longer exist. Preserve the private target and game installation, analyzer
project, both TH12 Wine prefixes, operational Java state, tool selections and
`.analysis/helpers/`. Do not repack, prune, rewrite, or push as part of
transfer. If the operator has not assigned the incoming agent a commit
convention, ask; do not inherit the outgoing one.
