# Session host state loading

The complete `41D3B0` owner loads host state after slot5 startup acquisition.
Its 334-byte extent contains 93 reachable instructions and one unreachable
three-byte LEA alignment instruction. Both callers (`41D250`, `421CD0`), stack receiver/RET4,
neighboring boundaries and zero external interior entries were reviewed against
the verified Japanese 1.00b target using read-only local Ghidra and pinned
Capstone. Nominal original types, authorship, compiler flags, TU partition and
native product linkage remain unknown.

## Resource and cache timing

The loader first acquires animation slot27 using entry12 of the pointer table
at `4B452C`. The returned file is stored at host `6CE4`, including NULL on
failure. Failure logs the same error as host startup and returns -1 without
resetting the existing data pointer, timer, indices or score snapshot.

After acquisition, nonnull cache `4CE8A0` is copied to host data `6D34`. The
loader evaluates the filename selected by
`6 + 2*[4B0C90] + [4B0C94]`, calls trace `421980` with format `49FCF0` and that
filename, then clears the cache. The table and indices are read after acquisition.
Their original nominal identities and valid index ranges remain open.

Without cached data, the shared filename workspace `4D4F38` is cleared and the
selected filename concatenated into it. Actual `LoadResourceFile` receives that
workspace, a null size output and archive mode0. Its result overwrites data
`6D34`. Failure retains the acquired animation file and leaves the final state
reset undone; it does not add cleanup absent from the native owner. A cache
published during this load is not consumed by the already-selected branch.

Success resets timer `6CC0` to frame -1, preserving an already-initialized
timer's scale pointer. A fresh timer gains flag1 and the animation time-scale
pointer. Words `6D38` and `6D40` become -1, then current score `4B0C44` is
copied to `6CDC`. An independent physical view names these fields inside the
lifetime owner's opaque ranges; it introduces no replacement storage or
constructor.

## Trace and compiler context

Trace `421980` is one complete RET, with CC neighbors and no interior entries.
Its sole known caller supplies format/path and removes both stack arguments.
An ordinary empty variadic C++ body represents the observed behavior. The loader
context compiles this body as a separate normal-COFF support TU, retaining the
native call. This is a compiler-context hypothesis, not recovered original flags.

The current cold context uses the meaningful acquisition renderer member and
correct plain AppendLog provider. Native calls464220/211 and preserves hasError
on both failure paths; the distinct464300/207 error logger is not an alias.
Source and all fixed bindings are corrected together. The complete primary is
now334/334 with all21 fields role-bound, but36 full differing positions remain.
Strict exhaustive field-position comparison rejects it; matching size grants no
exact credit. See [callee identity](ANIMATION_ACQUISITION_OWNER.md).

Remaining native scheduling is explicit: cached data stores before selection
loads (secondary then primary), the uncached path loads the selected filename
before clearing the workspace, and score loads after timer reset and before the
two index stores. Current code hoists primary/secondary reads, clears workspace
before the selected-pointer read and loads score during timer reset. These are
real scheduling/source-context frontiers; do not hide them with masks, volatile
spills or a relaxed field manifest. Earlier333/334/full303 and acquisition/log
ABI differences describe the superseded incorrectly bound checkpoint.

The independent normal-COFF trace owner is exact: one byte, zero relocations,
current cold receipt and complete zero-difference comparison. Original origin
remains indeterminate. Existing host lifetime contexts retain their
independently controlled state-loader boundary; larger historical exact-owner
contexts are not silently enlarged by this source addition.

## Verification

The real VC9 i386 CRT driver executes the actual loader and trace with explicit
acquisition, resource-load and plain-log fixtures. It checks acquisition failure,
cache consumption, load failure and success, late table/index/score publication,
a cache published during loading, workspace reuse, preserved failure state and
fresh/already-initialized timers. The input is a physical storage fixture for
an existing owner; it does not substitute for the original constructor.
The final driver, lightweight CI, generated-progress and diff checks pass.
Generated comparison families, raw reports and source-test binaries are
disposable under [artifact retention](RE_ARTIFACTS.md); retained findings and
source/recipe checkpoints remain in Git. The diagnostic
anchor PE is never executed. These source examples and per-owner comparisons
do not prove whole-game runtime equivalence or native product closure.
