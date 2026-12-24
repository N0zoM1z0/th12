# Private inputs and disposable artifacts

Keep source, recipes, tests, ledgers and durable findings in Git. The operator
requested discarding generated evidence and caches on transfer rather than
retaining historical executables or raw archives. A missing cache is expected;
it neither adds new proof nor removes a previous acceptance in `matches.csv`.

## Preserve

- `resources/th12.exe`: the ignored, read-only original Japanese 1.00b target.
- `game/` and `resources/private/`: independent game installation, runtime
  save/settings, private manuals and provenance.
- `.tools/`: immutable tool selections, TH12 owner configuration and **both**
  TH12 Wine prefixes. Do not touch shared payloads or another game's state.
- `ghidra-project/`: the TH12 analyzer database and its lock files.
- `.analysis/factory-runtime/`: operational Java selection, Ghidra preferences,
  runtime directories and locks. Only generated logs are disposable here.
- `.analysis/ghidra.lock` and the small optional diagnostic scripts under
  `.analysis/helpers/`. These scripts are not acceptance authority.

## Discard as complete families

Before deleting a cache, verify that no TH12 build, test, replay, or analysis
job is using it. Do not kill another checkout's processes. Check that the
paths are ignored and contain no tracked files; keep unfinished source work
and durable findings before removing its scratch evidence.

`build/` contains rebuildable comparison outputs, PE/MAP/PDB/COFF files,
support objects, test executables and receipts. Delete a generated family
with its receipts, not a subset of files. Private experiment sources, raw
review/disassembly/decompiler outputs, helper snapshots, disposable logs and
Python bytecode caches also need not survive. Keep findings and rejected
hypotheses in [topic documents](README.md), [the knowledge base](KNOWLEDGE_BASE.md)
and Git. Historical paths in those notes identify experiments, not guaranteed
files to open. There is no raw archive to restore.

At the 2026-12-12 transfer, after confirming no TH12 producer was writing the
cache roots, cleanup removed `build/`, historical `.analysis/` outputs, helper
snapshots, analysis logs and repository Python bytecode. That reclaimed about
1.05 GiB of allocated cache storage. A separate local Git repack saved about
127 MiB of logical storage; object IDs, refs and reflogs were verified unchanged.
Private inputs and operational state were preserved. For the last reconstruction
results and replay scope see [the handoff](RE_HANDOFF.md).

The 2026-12-13 transfer removed the accumulated `build/` families,
private experiment outputs and Python bytecode again, after the affected
replays and fixtures finished. It reclaimed about 439 MiB of allocated
storage. Source checkpoints and ledgers were retained; no Git repack or
history maintenance was part of this cleanup.

The 2026-12-21 transfer removed `build/`, private `.analysis/` experiment
families and repository Python bytecode after the item worker cold comparison,
affected transition replay and CRT fixture. This reclaimed about 626 MiB of
allocated storage. The private target, runtime game files, analyzer project,
operational Java state, tool selections, both Wine prefixes and optional
`.analysis/helpers/` were preserved. No Git repack, history cleanup or push
was performed.

The 2026-12-23 transfer removed `build/`, the private `.analysis/` experiment
files, a copied experiment Wine prefix under `.analysis/nativecrt/` and
repository Python bytecode, about 1.6 GiB in total. The preserved set is the
same as above; `.analysis/helpers/README.md` describes the retained helpers.
No Git repack or history maintenance was performed.

The 2026-12-24 transfer removed `build/` (including the fast-iteration object
cache), the private `.analysis/lab/` experiments and repository Python
bytecode, about 2.4 GiB. Two generally useful lab scripts moved to
`.analysis/helpers/` first. The preserved set is the same as above; no Git
repack or history maintenance was performed.

Do not expire reflogs, prune unreachable history, rewrite refs, or push as part
of cleanup.
Never use `git clean -fdx`.

## Recreate only what is needed

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/build-match-unit.py --unit destroy-session-list-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-list-owner
```

The example uses one previously accepted owner. Inspect the recipe and select
only actual affected units; a tracked `test-*.py` driver recreates its compiled
fixture. Do not rebuild historical cohorts to fill caches or refresh a receipt
without a producer run. Diagnostic address-anchor images are not runnable games.

Check the existing analyzer with `scripts/ghidra.py check` through
`scripts/repo-python`; initialize only a missing project. Import and inventory
export are for unreviewed bootstrap, not cache recovery. If needed, restore
private inputs with `bootstrap-game.py INSTALLATION` and immutable tool selections
with `bootstrap-local-tools.py --from-repository PATH` as described in the
[setup guide](../README.md).
