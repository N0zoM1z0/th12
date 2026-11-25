# TH12 shared-core handoff

The original Japanese TH12 **1.00b** now has independently
accepted VC9 normal-COFF and linked `/GL` owners. Read generated [PROGRESS.md](PROGRESS.md) for
counts and [BORROWED_CORE.md](BORROWED_CORE.md) for scope, target bindings,
boundary evidence and source-reference provenance. The linked group is covered
in [LINKED_SHARED_CORE.md](LINKED_SHARED_CORE.md).

Keyboard polling and repeat state, angle helpers, disk readability, replay and
menu primitives, score insertion and Pbg file/memory streams are maintained.
The linked lane adds runtime/random/log/window and chain helpers, compression
tree operations, and the archive/resource loading path.
Generic-support origins remain indeterminate. Whole-product build, dual-runtime
validation and portability remain open.

## Resume

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py --check
scripts/repo-python scripts/ghidra.py check
scripts/repo-python scripts/ghidra.py query .analysis/functions.txt list_functions 0 30 ""
# Example affected exact replay; select only the units being changed.
scripts/repo-python scripts/replay-exact-units.py \
  --unit poll-keyboard-input --unit input-repeat-state
```

## Current frontier

`seek-stage-script-marker`, `0x004055D0..0x00405640`, is complete semantic source
and a reviewed boundary, but remains nonexact. Its native marker is in EDX;
normal-COFF one-argument C++ produces 117 bytes instead of 113. Recover the
original LTCG context without adding an artificial unused argument. The caller
is the large secondary script dispatcher at `0x004154D0`, including the call at
`0x00419597`.

Other concrete reuse leads remain in private `.analysis/borrow/coff-leads.json`.
Ambiguous callbacks, viewport tests and singleton deletes were not promoted
merely because their byte shapes match. Inspect callers and physical owners
before importing them. The existing graph metrics live in
`.analysis/architecture/`. The linked survey found further substantial animation,
stage-tween, archive/resource, audio and rendering candidates; the retained lead
list is `.analysis/borrow-linked/leads.json`. A lead is not an accepted owner.

Prioritize the animation document/chunk/texture group next. Preliminary TH12
`0045F880` decompilation exposes an extra D3DX surface-copy error path relative
to the inspected TH11 source; confirm its disassembly and adapt that producer
before borrowing the whole texture context. See the knowledge base and private
`.analysis/borrow-linked/animation-file-texture.txt`.

New exact owners were compiled cold and strictly compared over complete extents
with every TH12 relocation or linked field replayed. Linked acceptance also
checks complete PE/MAP/PDB-bound primary-TU ownership. The private compiler logs and per-unit
reports are under `.analysis/borrow/`; canonical objects/receipts are in
`build/match/` and `build/match-linked/`. No Oracle implementation was changed for this batch.

## Setup state

Original inputs and manuals remain private; original Windows files and saves
are untouched. Ghidra import, complete mapped-text attestation, inventory/graph
export, queries and bounded decompilation have been exercised. Compiler and
runtime Wine prefixes remain separate, and the original title-screen image is
`resources/title-screen.png`. See [TOOLS.md](TOOLS.md) for commands and
[RE_ARTIFACTS.md](RE_ARTIFACTS.md) for recovery.

Use commit prefix `gpt-6.1-sol:` and the repository's local tools; the operator
requested no REA calls.
