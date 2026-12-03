# Private inputs and disposable artifacts

The operator explicitly requested removing historical evidence and rebuildable
outputs, rather than retaining raw reports or compiled snapshots for their own
sake. This policy supersedes the earlier conservative handoff retention policy.

## Preserve

- `resources/th12.exe`: ignored, read-only canonical Japanese1.00b target.
- `game/`: independent original EXE, DAT, BGM, custom tool and runtime save/settings.
- `resources/private/`: private manuals and installation provenance.
- `.tools/`: pinned tool selections, owner configuration and both TH12 Wine prefixes.
- `ghidra-project/`: TH12's private analyzer project/database.
- `.analysis/factory-runtime/`: operational Java/runtime state, including Java
  selection, preferences and configuration; generated log files are disposable.
- `.analysis/helpers/`: small private diagnostic/ledger helper scripts listed
  in the handoff (conveniences, not acceptance authority).
- Maintained source, probes, tests, scripts, documentation, ledgers and recipes
  in Git. These retain useful findings and source/recipe checkpoints.

The supplied installation is left untouched. Immutable shared tool payloads and
other games' runtime state must not be changed as part of repository cleanup.

## Disposable artifacts

`build/` comparison outputs, PE/MAP/PDB/COFF files, support objects, source-test
executables and receipts are rebuildable caches. Historical `.analysis/` reports,
decompiler dumps, disassemblies, private experiment scripts, frozen summaries,
audits and copied version databases were removed. The former
`.analysis/handoff-cleanup/` evidence was also discarded. No backup archive or
per-file deletion ledger is retained. No `.build/` directory existed here.

Transfer cleanup removes complete successful and failed comparison families
and receipts, private experiment sources and snapshots, raw reviews/
disassemblies and Python bytecode caches. Findings and rejected hypotheses stay
in maintained topic documents, the knowledge base and Git. No codegen acceptance
or source mapping is removed.

A generated comparison family may be deleted completely, together with its
receipt. If a family is retained, all required members and its receipt must
stay together. Never refresh a receipt by hand to hide stale or missing inputs.
Accepted-source ledger entries record previous verified comparisons; deleting
the cache does not create a new result or remove that historical acceptance.
The checkout no longer claims that all compiled families are present/current.

Topic documents retain their named historical results and paths as context.
Those paths are not promises that raw output files still exist. Preserve useful
knowledge in maintained prose and source recipes rather than recreating raw
archives. Do not rebuild the whole historical cohort merely to refill caches.

## 2026-12-02 transfer

The latest reconstruction checkpoint is the complete exact43D4 resource-owner
initializer/factory and its two callbacks. Source, recipes, independent boundary/
origin reviews, ledger acceptance and39 passing source-protocol cases remain in
Git. Its complete comparison/test families and temporary reports are removed
after terminal verification. [Generated progress](PROGRESS.md) supplies current
totals; [the handoff](RE_HANDOFF.md) names the remaining startup dependencies.
Earlier replay menu, ASCII and compression transfers are historical checkpoints,
not the current work queue or requests to rebuild old cohorts.

The handoff contains selected recovery commands; topical documents retain the
full native/codegen/runtime findings and rejected controls. Historical output
paths do not promise that raw files remain. No backup archive or per-file
deletion ledger is kept. Operational Java configuration/helpers, both Wine
prefixes, the analyzer project and private game inputs remain in place.

Git object packing is local storage maintenance. It preserves all objects,
refs and reflogs; it does not authorize history rewriting, expiry, pruning
private inputs or changing either Wine prefix. Storage measurements from prior
cleanup passes describe those passes, not the current checkout.

## 2026-12-03 transfer

The operator requested another documentation and storage cleanup before agent
handoff. The already-running selected `start-runtime-session` cold producer
completed before removal. Its strict extent rejection and full diagnostic
frontier are retained in [the startup review](RUNTIME_SESSION_START_REVIEW.md),
not as exact credit. No new source trial or source-protocol run was started.

The entire generated `build/` tree, loose `.analysis/` experiments and raw
reviews, repository Python bytecode and disposable analyzer logs were removed:
486 files / 31.28 MiB of logical file contents. No comparison family or receipt
was retained partially. The private target/game/manuals, tool payloads, both
Wine prefixes, analyzer project, operational Java state, `.analysis/helpers/`
and the empty Ghidra lock were preserved. Git history was not rewritten or
pruned. Generated progress and exact acceptance remain unchanged.

The next agent cold-builds only the selected affected unit when needed. Do not
repopulate old caches or interpret their absence as missing accepted source.

## Recreate only what is needed

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/build-match-unit.py --unit destroy-session-list-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-list-owner
```

Inspect the unit recipe and use explicit selectors for actual affected owners.
A corresponding tracked `test-*.py` driver recreates its source-test executable.
Use `ghidra.py check` on the existing project, or `ghidra.py initialize` to
recover a missing project without replacing maintained ledgers. `import` and
inventory export are for unreviewed bootstrap inventories, not cache recovery.
Private inputs can be restored with `bootstrap-game.py INSTALLATION`; immutable
tool selections with `bootstrap-local-tools.py --from-repository PATH`.
Never use `git clean -fdx`, which would also remove irreplaceable private inputs
and per-game state.
