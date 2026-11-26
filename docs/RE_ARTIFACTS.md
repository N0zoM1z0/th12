# Private artifacts

The user supplied the installation at
`/path/to/original-th12-installation`.
It is accessed from WSL through `/path/to/game-installations/`.
The original installation is left untouched.

- `resources/th12.exe`: read-only Japanese 1.00b canonical target.
- `game/`: independent original EXE, DAT, BGM and custom configuration tool;
  runtime-generated scores/settings belong here. No existing save is imported.
- `resources/private/manuals/`: bundled Japanese/Chinese documentation, private.
- `resources/private/installation.json`: local transfer provenance.
- `.tools/`: existing payload selectors, per-game prefixes, runtime owner config.
- `ghidra-project/`: TH12-only analyzer state.
- `.analysis/`: logs, query/decompiler output, graph metrics and version database.
- `build/`: disposable compiler/linker artifacts and current comparison contexts.

The executable and runtime data hashes are tracked in `config/target.toml` and
`config/game-files.toml`; their contents are not tracked. Recover inputs with
`bootstrap-game.py INSTALLATION`, tools with `bootstrap-local-tools.py
--from-repository PATH`, then use `ghidra.py initialize` to rebuild a missing project while preserving
maintained ledgers. Use `import` only for an unreviewed initial inventory. Existing
conflicting inputs are preserved and reported rather than overwritten.

Keep current targets, tools, prefixes, project and unresolved comparison inputs.
After retaining useful findings, remove superseded experiments; no duplicate
archive or per-file deletion ledger is needed. Never force-add ignored binaries,
data, manuals, toolchains, databases or generated decompiler text.

## Handoff retention, 2026-11-26

Superseded `build/history/`, unconfigured probe/link-probe outputs, reproducible
source-test executables and an orphan linked context were removed. The Ghidra
cache was cleared after the read-only project attestation finished; it can be
recreated on the next analyzer invocation. No backup archive was added.

Kept: every configured normal-COFF object family, linked PE/MAP/PDB family and
receipt; `.analysis/` text reports, field inventories and frozen comparison
summaries; source/recipe history in Git; private target/game/manual inputs;
tool payload selections; both TH12 Wine prefixes; and `ghidra-project/`.
Former compiled-snapshot paths in Git history are historical, not guaranteed
files in this checkout. Topic notes have been corrected accordingly.

Recreate a selected compiler family with `build-match-unit.py --unit NAME`.
Run a corresponding `test-*.py` source driver to recreate its test binary.
Use `ghidra.py check` to attest an existing project; do not re-import inventory
to recover a missing cache. The earlier audit remains under `.analysis/handoff/`. The latest receipt audit,
cleanup measurements and document-link check are under `.analysis/handoff-cleanup/`.

Keep a current receipt with all of its required artifacts and source inputs.
Do not delete members of an active/current family individually or refresh a
receipt to hide stale inputs. Do not run `git clean -fdx`; it would also remove
private game files, prefixes and analysis state.

## Latest handoff cleanup

The host-event reconstruction was completed and committed before final cleanup.
Its cold comparisons and passing real-CRT log stay in `.analysis/session-host-events/`.
The current handoff replaces the former long chronological status list; historical
experiments and failed hypotheses remain in topic documents, the knowledge base
and Git. Setup/resume instructions now use `ghidra.py initialize` to create a
missing project without rewriting reviewed ledgers.

Removed: support objects absent from their current verified receipt, reproducible
`build/tests/` outputs, the unconfigured bootstrap object, old unconfigured COFF
scratch under `.analysis/`, three superseded ledger generators and rebuildable
Python/Ghidra cache/temp files. Nonempty source-test logs were retained before
removing their build directories. No backup archive was created.

Preserved: every configured family member and receipt, all maintained source/
recipes and compact findings, canonical target, game/save data, private manuals,
shared tool selections, both TH12 Wine prefixes, analyzer database and Java
configuration/data/home. The Wine prefixes and configured comparison families
account for most remaining storage and are not disposable cleanup candidates.

Measurements are in `.analysis/handoff-cleanup/storage.json`; the post-cleanup
all-unit provenance audit is `.analysis/handoff-cleanup/artifact-audit.json`.
A missing test executable is expected: rerun its tracked `test-*.py` driver.
Rebuild only a selected stale/missing comparison producer with an explicit
`build-match-unit.py --unit NAME`, and never refresh its receipt by hand.
