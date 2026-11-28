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

## Disposable and now removed

`build/` comparison outputs, PE/MAP/PDB/COFF files, support objects, source-test
executables and receipts are rebuildable caches. Historical `.analysis/` reports,
decompiler dumps, disassemblies, private experiment scripts, frozen summaries,
audits and copied version databases were removed. The former
`.analysis/handoff-cleanup/` evidence was also discarded. No backup archive or
per-file deletion ledger is retained. No `.build/` directory existed here.

The transfer cleanup also removes the actor instruction decompiler hypothesis,
dispatch JSON and stale source-presence snapshot from `.analysis/actor-virtual/`,
the latest actor animation producer and real-CRT test families, and Python
bytecode caches. Native dispatch contracts remain in
[instruction notes](ACTOR_INSTRUCTIONS.md); the complete direct-target register
was checked against native calls and rejoined to current source mappings in
[the callee register](ACTOR_INSTRUCTION_CALLEES.md). No private dump or decompiler
output is retained as maintained source. Operational Java/runtime configuration,
both Wine prefixes and analyzer database remain intact.

The latest callback transfer also removes the complete contact diagnostic family
(including the failed286/280 variant), its receipt, private frontier/diff scripts,
JSON and disassembly dumps, Python bytecode and disposable analyzer logs. The
uncommitted variant is restored to the validated source checkpoint; useful
findings remain in [callback contracts](ACTOR_INSTRUCTION_HOOKS.md). No codegen
acceptance, source mapping or Git checkpoint is removed by this cleanup.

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
