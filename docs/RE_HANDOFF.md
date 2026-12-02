# TH12 reconstruction handoff — 2026-12-02

The operator stopped new reconstruction for documentation/storage cleanup and
transfer to another agent. No reconstruction batch is running. Start with
[AGENTS.md](../AGENTS.md), this file, then the selected topic, source and ledger
rows. The last assigned commit prefix is `gpt-6.1-sol:` without a trailer.
Commits and pushes were explicitly requested for the completed run; a new run
must follow its operator's publication instructions.

## Authority and current state

[Generated progress](PROGRESS.md) supplies current totals. Boundary review,
origin attribution, source presence, exact codegen, native product closure,
runtime semantics and portability are separate gates. Tracked candidates have
boundary/origin reviews, but inventory gaps and indeterminate authorship remain.
`config/build.toml` is a skeleton: the reconstructed game is not runnable.
Never execute an address-anchor comparison image as a game.

| Fact | Authority |
| --- | --- |
| Native extents, source owners/status | `config/functions.csv` |
| Boundary / origin review | `config/function-boundaries.csv`, `config/function-origins.csv` |
| Source mappings | `config/implemented.csv`, `config/reccmp-functions.csv` |
| Previously accepted complete exact units | `config/matches.csv` |
| Source/probe/profile/binding recipes | `config/match-units.toml` |
| Native product status | `config/build.toml` |

Only a fresh target-bound complete zero-difference comparison can add exact
credit. Deleted caches neither supply new proof nor invalidate historical
accepted-source ledger entries. Detailed results and rejected controls remain
in [the knowledge base](KNOWLEDGE_BASE.md), [topic index](README.md) and
[earlier subsystem checkpoints](RE_CHECKPOINTS.md).

## Latest verified checkpoint

[43D4 resource-owner creation](SESSION_OWNER_43D4_CREATION.md) is complete cold
exact in one33-TU actual-provider producer:

| Owner | Native bytes | Exhaustive linked fields | Result |
| --- | --- | --- | --- |
| InitializeSessionOwner43d4 /40F940 |238 |11 |0 differences |
| CreateSessionOwner43d4 /40FB00 |95 |5 |0 differences |
| Update callback /40FBC0 |6 |0 |0 differences |
| Draw callback /40FBD0 |6 |0 |0 differences |

Both omitted callbacks have independent boundary/origin reviews. All39 seven-TU
real-CRT resource/failure/publication/actual-cleanup cases pass, including both
critical-section paths and replacement globals. Runtime /OPT:NOICF preserves
the distinct callback identities. Use ordinary AppendLog without setting
hasError; preserve singleton publication before initialization, callback/context
before flags, and chain publication after registration. Cleanup clears the
singleton unconditionally. Independent variable-priority calls retain the real
registration interface; constant-only contexts incorrectly elided its inputs.

The immediately preceding [outer startup dependencies](SESSION_START_DEPENDENCIES.md)
supply exact draw422BE0/43, loading Finish4306C0/93 and Cancel430840/92 with30
passing CRT cases. ReuseReplaySessionStage43C730/396 has complete source and31
passing CRT cases, but its selected32-TU candidate380/all32 versus native396/
all35 retains326 differing/missing bytes. Three stage reads were folded.
Preserve queue reset scope and extendIndex restoration before Push calls.

## Next source package

Resume the reviewed outer-startup dependency chain, one complete family at a
time. Read [the full1452-byte startup review](RUNTIME_SESSION_START_REVIEW.md).
The outer owner421CD0 itself remains unsourced.

1. Reconstruct44F4 factory4281C0/106 and initializer427FD0/250. Reuse the actual
   exact123-byte LaserData member constructor427EC0 and231-byte cleanup4280D0.
2. Reconstruct4534 factory44A230/90 and initializer449FA0/314, reusing the actual
   exact267-byte cleanup44A120.
3. Close reference initializer4385B0/1968, then the complete outer owner and its
   genuine worker-entry context. Preserve both wait loops, fresh VM after
   notification, captured session, exact factory order and no-rollback failures.

Worker wrapper422280/5, published at430532/430540, is an unreviewed inventory
gap. Review its boundary and origin independently before adding source/credit.
Already exact43D4 creation and draw/loading services need no unchanged replay.
R04 C actor construction/state/lifetime remains an open roadmap backlog, not a
second active goal. [The roadmap](RE_ROADMAP.md) describes broader dependency
order without closing earlier native/product/runtime gates.

## Retained codegen frontiers

These are complete source checkpoints, not accepted exact units. Do not repeat
unchanged contexts or old syntax/profile trials without new evidence.

| Owner / topic | Selected complete comparison |
| --- | --- |
| StartReplaySession43AE80 / [startup](REPLAY_STARTUP.md) |60-TU1414/native1487,83/native85 fields,1402 differences; stage reads/private allocation input |
| ReuseReplaySessionStage43C730 / [dependencies](SESSION_START_DEPENDENCIES.md) |32-TU380/native396,32/native35 fields,326 differences |
| Queue422E80, rotation421A60 / [startup dependencies](REPLAY_STARTUP_DEPENDENCIES.md) |147/native153/full134;229/native219/full202 |
| First handler4329A0 / [actual files](REPLAY_MENU_FILES.md) |53-TU3384/native3428,164/native171 fields,2969 differences |
| Middle433BB0 / [modes12..19](REPLAY_PAUSE_MIDDLE.md) |3248/native3284,165 fields,2649 differences |
| Final434900 / [modes20..26](REPLAY_PAUSE_FINAL.md) |3192/native3240,162 fields,2900 differences |
| Score/name433A30 / [score](REPLAY_MENU_SCORE.md) |380/native380,17 fields,2 register bytes |
| Slot reader43C350 / [reader](REPLAY_MENU_SLOT_READ.md) |441/native441,18 fields,6 register bytes |
| Save writer43BC10 / [save](REPLAY_MENU_SLOT_SAVE.md) |1855/native1856,93 fields,1390 differences |

The canonical72-TU [actual-band dispatcher](REPLAY_MENU_ALL_BANDS.md) retains
exact432040/171/all17 and432700/10/all1; all three handler bands have source.
CreateReplaySession43B600/199/all11 is exact in its actual startup graph.
Native queue422E80 uses ESI receiver/EDI value with plain RET; initializer423250
uses ESI receiver with plain RET. Source member syntax does not establish native
LTCG register inputs. Never invent ABI inputs, inert locals or padding to match.
Other earlier frontiers remain in their topic documents and ledgers.

## Resume and selected verification

Use `scripts/repo-python` (locked Capstone5.0.6) and VC9 RTM15.00.21022.08.
Compiler/Ghidra work is serialized at nice10 on one allowed CPU with bounded
Java heap. Preserve TH12's own compiler/runtime Wine prefixes. No REA or agents
unless the operator changes those instructions.

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/progress.py --check
scripts/repo-python scripts/ci.py
```

For a changed owner, inspect its recipe and topic, cold-build its selected unit,
then compare the complete affected extents. The latest family shares one producer:

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-session-owner-43d4
scripts/repo-python scripts/compare-linked-function.py --unit initialize-session-owner-43d4
scripts/repo-python scripts/compare-linked-function.py --unit create-session-owner-43d4
scripts/repo-python scripts/compare-linked-function.py --unit session-owner-43d4-update-callback
scripts/repo-python scripts/compare-linked-function.py --unit session-owner-43d4-draw-callback
scripts/repo-python scripts/test-session-owner-43d4.py
```

These are recovery commands, not a request to rebuild an unchanged checkpoint.
Never replay the historical cohort merely because a header is shared, edit inputs
while a producer runs, or refresh receipts without a producer run. Use toolchain
--execute after setup/Wine/compiler changes. Ordinary notes need diff review and
lightweight CI; Oracle infrastructure changes additionally require full CI.

## Transfer storage and private helpers

Generated build/test families, receipts, temporary native reviews/experiments,
Python bytecode and disposable analyzer logs are removed after terminal checks.
Missing caches are intentional; cold-build only the next selected affected unit.
Preserve private target/game/manuals, immutable tools, both Wine prefixes,
`ghidra-project/`, operational `.analysis/factory-runtime/` configuration and
`.analysis/helpers/`. [Artifact policy](RE_ARTIFACTS.md) defines recovery boundaries.
Never use `git clean -fdx` or reinitialize the existing analyzer project.
Use `ghidra.py check`; initialize only a missing project. Import/export is bootstrap.

Ignored `.analysis/helpers/` contains small diagnostic/ledger conveniences such as
`tdis.py`, `xref.py`, `lnkdis.py UNIT`, `frontier.py UNIT` and COFF views.
They are not acceptance authority. Linkage helpers infer native targets at
candidate offsets and are unsafe when layouts differ; inspect native instructions
before saving fields. `accept.py` must follow a complete cold zero comparison and
boundary/origin review. Private experiment files are unnecessary for recovery.
