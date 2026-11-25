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
