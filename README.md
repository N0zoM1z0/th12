# 東方星蓮船 ～ Undefined Fantastic Object

Agent workflow: follow the highest-priority requirements in [AGENTS.md](AGENTS.md).
Use affected exact checks and searchable Markdown knowledge; ordinary notes do
not require full CI or replay.

<p align="center">
  <img
    src="resources/title-screen.png"
    width="640"
    alt="Original Japanese TH12 1.00b title screen">
</p>

<p align="center">
  <img src="resources/progress.svg" alt="TH12 reconstruction progress">
</p>

This project reconstructs the original Japanese TH12 version 1.00b executable,
following the [TH10 reconstruction workflow](https://github.com/N0zoM1z0/th10).
It tracks target identity, candidate boundaries, origin, source presence,
codegen exactness, native-product closure, runtime semantics, and portability as
separate facts.

## Exact target

Supply your own legal copy at the ignored path `resources/th12.exe`.

| Property | Required value |
| --- | --- |
| Version | Japanese 1.00b, original retail executable |
| File size | 737,280 bytes |
| SHA-256 | `d8d644d2e64957a3031b1a1399d0502e1ddaa5252d2c4e492770ad6717827628` |
| MD5 | `212f187591f4f1fa99eb2845d1b3cf20` |
| Image base / entry | `0x00400000` / `0x0046E81D` |
| Compiler candidate | VC++ 2008 RTM, `15.00.21022.08` |

The [pinned thcrap version database](https://github.com/thpatch/thcrap-tsa/blob/f08b582ce57bce800955dd371fc9a68dbad5b324/base_tsa/versions.js)
identifies this exact SHA as TH12 v1.00b `(original)`. The bundled `th12c.exe`
is a separate Chinese-patched executable. Full identity, PE sections, mapped
text hash and Rich records live in [config/target.toml](config/target.toml).

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/progress.py --check
```

Original executables, game data, Ghidra projects, decompiler output, and
downloaded tools are private and never committed.

## Current status

[PROGRESS.md](docs/PROGRESS.md) is generated from the ledgers and is the count
authority. Boundary and origin review is complete for the tracked candidates;
the inventory remains provisional and many reviewed origins remain indeterminate.
Exact function counts are not whole-game completion
or byte coverage. The native game product is still open:
`config/build.toml` is explicitly a skeleton, and diagnostic anchor executables
are never runnable game replacements. Runtime semantics and portability remain
open.

A new agent reads [AGENTS.md](AGENTS.md), then [the current handoff](docs/RE_HANDOFF.md)
for owner priorities, then the selected owner's source and ledger rows.
[KNOWLEDGE_BASE.md](docs/KNOWLEDGE_BASE.md) holds durable TH12 findings, and the
[documentation index](docs/README.md) groups subsystem evidence and frontiers.

Historical `.analysis/` reports and generated `build/` comparison caches were
intentionally discarded at the operator's request. Findings remain in maintained
source, recipes, ledgers and documentation. Cold-build a selected unit before
its next comparison; do not repopulate every historical cache. See
[artifact policy](docs/RE_ARTIFACTS.md).

## Local setup

Python 3.11+, Git and the existing shared tool installations are required. This
bootstrap reuses hash-pinned tool payloads from an already provisioned VC9
repository; it creates new TH12 runtime state and never copies a Wine prefix.

```bash
python3 scripts/bootstrap-local-tools.py \
  --from-repository /path/to/th11
scripts/repo-python scripts/bootstrap-game.py \
  /path/to/original-th12-installation
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --execute
scripts/repo-python scripts/ghidra.py initialize  # create project without rewriting ledgers
scripts/repo-python scripts/progress.py
scripts/repo-python scripts/ci.py
```

The installation copy contains original `th12.exe`, `th12.dat`, `thbgm.dat` and
`custom.exe` in ignored `game/`. Bundled manuals are private under
`resources/private/manuals/`. Existing scores and translated data are not
copied. `bootstrap-game.py --check` verifies the pinned runtime inputs.

## Working loop

Read [AGENTS.md](AGENTS.md), [the handoff](docs/RE_HANDOFF.md) and the active
[roadmap batch](docs/RE_ROADMAP.md). Review a complete TH12 boundary and origin,
maintain natural C/C++, record an explicit unit recipe,
then cold-build and strictly compare only the affected units:

```bash
scripts/repo-python scripts/ghidra.py check
scripts/repo-python scripts/ghidra.py query .analysis/functions.txt list_functions 0 20 ""
scripts/repo-python scripts/ghidra.py decompile .analysis/owner.txt 0x00401000
scripts/repo-python scripts/build-match-unit.py --unit destroy-session-list-owner
scripts/repo-python scripts/compare-linked-function.py --unit destroy-session-list-owner
```

The example selects a complete accepted owner from `config/matches.csv`; inspect
its actual recipe before changing source or compiler settings. `ghidra.py import`
and inventory export are for unreviewed bootstrap inventories, not for resuming
this maintained checkout. `scripts/build.py` reports the open
whole-build graph rather than linking a placeholder executable.

## Required phase order

1. Reconcile authored boundaries and recover exact historical-toolchain units.
2. Close and exercise the faithful Windows i386 product, including data owners,
   initializers, resources, libraries, and runtime scenarios.
3. Perform semantic reconstruction using both the original target and the
   reconstructed native i386 product as runtime Oracles.
4. Start portability only after the native semantic baseline is trustworthy.

## Project map

- [Progress](docs/PROGRESS.md): generated candidate, review, source and exact totals.
- [Roadmap](docs/RE_ROADMAP.md): dependency order, work packages and batch gates.
- [Oracles](docs/ORACLES.md): what each comparison can establish.
- [Tools](docs/TOOLS.md) and [shared runtime](docs/SHARED_TOOLS.md): commands and setup.
- [Workflow](docs/RE_WORKFLOW.md): acceptance and phase order.
- [Architecture](docs/ARCHITECTURE.md): observed binary structure and open owners.
- [Knowledge](docs/KNOWLEDGE_BASE.md): durable TH12 findings.
- [Private artifacts](docs/RE_ARTIFACTS.md): inputs, isolation and recovery.

Original binaries/data, tool payloads, private documents, databases and generated
decompiler text are ignored. Public CI checks declarations and syntax without
these inputs; `scripts/ci.py --full` also runs the synthetic Oracle controls.

## License

This project uses the [MIT license](LICENSE).
