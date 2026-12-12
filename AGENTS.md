# TH12 reconstruction agent rules

## Current scope

Reconstruct the original Japanese TH12 1.00b executable. Read the current
[handoff](docs/RE_HANDOFF.md), inspect `git status --short --branch` and preserve
existing work. Use English for maintained documentation and commit messages.
Use the commit prefix the operator assigns to the current agent; ask if none
was given. Do not reuse an outgoing agent's prefix by default. REA skills and
MCP tools are allowed alongside the repository-local analysis scripts. Keep the existing
comparison scripts and acceptance rules as the authority for exact matches.

The operator authorized initial publication to the public `N0zoM1z0/th12`
repository, using TH10's README and GitHub metadata template, followed by
removal of machine-specific paths from Git history and a force push. This
supersedes the earlier local-only instruction for those publications. Subsequent
reconstruction work and local commits do not imply permission to push again;
keep later commits local unless the operator explicitly requests a push.

Prioritize exact reconstruction and useful knowledge. Inspect the relevant
owner, write natural C/C++, compile early, compare the complete affected extent,
and retain the finding. Keep changes small and use existing scripts. Ordinary
notes need diff review, not compiler runs or full CI. Do not delegate to other
agents unless the user requests it.

## Identity and tools

The canonical private target is ignored, read-only `resources/th12.exe`, SHA-256
`d8d644d2e64957a3031b1a1399d0502e1ddaa5252d2c4e492770ad6717827628`.
Before target-dependent work run `scripts/repo-python scripts/verify-target.py`.
A patched, translated, Steam or different-version EXE is a different target.

Use `scripts/repo-python` for Python commands; it selects locked Capstone 5.0.6.
The compiler candidate is VC9 RTM 15.00.21022.08, selected from TH12 PE/Rich
evidence. Per-unit flags, TU partition and original link order remain unknown.
Do not transplant TH10's VC7.1 profiles. Check tool declarations/identity with
`verify-toolchain.py --check`; run `--execute` on setup or compiler/Wine changes.

Use the local `scripts/ghidra.py` frontend or REA to analyze the verified target.
No MCP server, Factory routing ceremony or receipt refresh is required for ordinary
notes. Ghidra names, types and function extents are hypotheses. Query and
post-scripts must preserve the mapped target. Keep custom reviews read-only.

Share immutable tools only. Preserve TH12's own analyzer project, Java state,
compiler prefix `.tools/wineprefix-msvc900` and game prefix
`.tools/wineprefix-runtime`. Never inherit another game's prefix. Compiler and
Ghidra work is serialized at nice 10, one CPU, bounded Java heap. See
[shared tools](docs/SHARED_TOOLS.md) for recovery.

## Acceptance

Keep boundary review, origin attribution, source presence, exact codegen,
whole-product closure, runtime semantics and portability separate.

Only a complete, target-bound, cold zero-difference comparison may enter
`config/matches.csv`. Normal COFF requires every relocation; linked PE requires
PE/MAP/PDB-bound full ownership and exhaustive decoded linked fields. Keep
fixed local destinations, calling conventions and required callee bindings.
Masked diagnostics and matching sizes grant no exact credit. Never copy target
bytes into source, manufacture returns, add inert padding, force registers with
fake ABI declarations, or patch target code to obtain a match.

Review both boundaries and origin before accepting an exact unit. Inventory
refresh may seed unreviewed candidates but must never overwrite maintained
sources, exact units or reviewed classifications. Use explicit `--unit`
selectors for affected cold replay; do not replay an entire historical cohort
merely because functions share a header.

Reconstruct faithful Windows i386 owners first, close the native product next,
then compare original and reconstructed runtime behavior before portability.
The LTCG diagnostic anchor harness is not a runnable game.

## Verification and handoff

Source changes need complete affected native comparisons. Comparator changes
need relevant positive/negative controls and a bounded real smoke. Avoid broad
simulation, mutation or sanitizer campaigns unless a concrete mismatch needs
one. For ordinary changes run lightweight `scripts/repo-python scripts/ci.py`
and `git diff --check`; use `--full` for Oracle infrastructure changes.

Keep useful findings in `docs/KNOWLEDGE_BASE.md`, current priorities and commands
in `docs/RE_HANDOFF.md`. Generate progress from the ledgers with `progress.py`.
Do not duplicate counts manually or bind prose hashes to executable acceptance.

Keep scratch under `.analysis/`, outputs under `build/`, tools under `.tools/`,
and the private project under `ghidra-project/`. The operator explicitly requested
removing historical evidence and rebuildable caches, including successful and
failed comparison outputs. Preserve findings in maintained documentation and
source/recipe checkpoints in Git; old raw reports, private experiment scripts,
PE/MAP/PDB/COFF outputs and receipts need not remain on disk.

Generated comparison families may be deleted as complete families, including
their receipts. If retaining a family, keep all required members together.
Missing caches after cleanup are intentional: cold-build the selected `--unit`
before its next comparison. Do not rebuild the historical cohort merely to
repopulate caches, refresh receipts without a producer run, or treat absent
outputs as removal of a historical accepted-source ledger entry. Preserve the
operational Java configuration under `.analysis/factory-runtime/`, both Wine
prefixes, the analyzer project and private inputs. See
[artifact retention](docs/RE_ARTIFACTS.md). Never use `git clean -fdx`.
Never commit game binaries/data, toolchains, private manuals, databases,
decompiler output, credentials or private endpoints. Never push unless asked.
