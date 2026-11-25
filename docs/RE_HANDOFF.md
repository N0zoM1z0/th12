# TH12 bootstrap handoff

The repository targets the original Japanese TH12 **1.00b**. The bootstrap
establishes target/runtime-input manifests, VC9 RTM selection, strict COFF and
linked-PE tooling, private game/manual copies and isolated TH12 analyzer/runtime
state. There are no maintained game owners or accepted exact units yet.

Read generated [PROGRESS.md](PROGRESS.md) for current counts and
[KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for target/compiler findings. Whole-product
build, dual-runtime validation and portability remain open.

## Resume

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/ghidra.py check
scripts/repo-python scripts/ghidra.py query .analysis/functions.txt list_functions 0 30 ""
scripts/repo-python scripts/ghidra.py architecture
```

Choose a substantial candidate from the private metrics, inspect complete body
ranges/references and establish boundary and origin. Maintain its first natural
source and compare early with explicit VC9 hypotheses. Add only independently
reviewed TH12 bindings to a unit recipe. No neighboring-game source is seeded.

The original-game copy lives in `game/`; the original Windows installation and
its saves are preserved. Compiler Wine state and original-game Wine state use
separate prefixes. See [TOOLS.md](TOOLS.md) for the remaining commands and
[RE_ARTIFACTS.md](RE_ARTIFACTS.md) for recovery.

## Bootstrap validation (2026-11-25)

Target and runtime-input identity checks pass; the translated EXE is rejected.
VC9 execution smoke passes normal C/C++ COFF, `/GL`, RC, PE32 linkage and complete
PE/MAP/PDB extent/decoder checks. All 35 synthetic Oracle controls pass. A real
VC9 COFF probe is enumerated and correctly reports a mismatch against unrelated
TH12 bytes with no acceptance authority. These diagnostics are private under
`.analysis/` and `build/bootstrap-oracle/`.

The original title screen runs under the independent runtime prefix; the
captured image is `resources/title-screen.png`. Ghidra import, complete mapped
text attestation, inventory/architecture export, function query and bounded
decompilation have been exercised. Private logs use `.analysis/ghidra-*.log`.
