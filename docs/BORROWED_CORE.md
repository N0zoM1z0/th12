# Shared core recovered from the TH11 reference

TH12 retains the selected VC9 code-generation patterns for keyboard polling,
repeat state, angle normalization, score insertion and Pbg streams. Their
natural C++ implementations were adapted from the local TH11 working tree,
then cold-compiled with the TH12 lock and compared against complete TH12 owners.
The exact entries and byte totals are authoritative in `config/matches.csv`
and generated `PROGRESS.md`.

The inspected reference checkouts had HEADs
`5b86b5e11b1dcd75968a8f75631c39f584631415` (TH11) and
`4d280c2f6f1a0b2eefd6eabf502958b45d2f1211` (TH10). TH10 supplied related
file/input design context; its VC7.1 recipes and addresses were not transferred.
The maintained source in this repository is the input to each accepted proof.

`SetSecondaryHostFlag03C` now expresses the already-reviewed +3C field through
`SecondaryMasterView::flags` rather than rebuilding a pointer from a byte offset.
The view's compile-time offset assertion supplies the layout contract; the
normal VC9 COFF object still replays the complete 21-byte owner and its one
master-global relocation with zero differences.

## Recoveries

| TH12 owner | Source | Reviewed behavior |
| --- | --- | --- |
| `0x0040F690` | `ReplayInputRepeat.cpp` | 32 counters at +94, live key masks at +118, held mask at +130 |
| `0x0040F790` | `MenuPrimarySelection.cpp` | Current index +0, count +8, lower/upper clamping and zero-count path |
| `0x004124E0` | `SecondaryMasterAccessors.cpp` | Replace only bit 0 of the typed `SecondaryMasterView::flags` member at +3C |
| `0x00431B90` | `PauseRecordInsertion.cpp` | Descending ten-record insertion, 28-byte records, shot/stage/time/name/completion |
| `0x004358C0` | `SecondaryDialogueStateQuery.cpp` | State indirection at +8, optional state and flag bit 1 |
| `0x0043CDB0` | `ReplayPayloadChecksum.cpp` | Byte sum after the eight-byte header, paired and odd-byte loop paths |
| `0x0044BC50` | `PbgResourceEntry.cpp` | Conditional name release and zeroing |
| `0x0044BD20`, `0x0044BD70` | `PbgLowLevelFile.cpp` | Deleting/non-deleting lifetimes, valid-handle close and derived/base vtables |
| `0x0044BE90..0x0044BFB0` entries | `PbgLowLevelFileIO.cpp` | Close, Read, Write, Tell, Size, Seek and ReadWhole |
| `0x0044C0E0` | `PbgResFileDeleting.cpp` | Base-vtable transition and conditional object deletion |
| `0x0044C130` | `PbgResourceLookup.cpp` | Slash/.dat normalization and 16-byte resource-index search |
| `0x0044C920` | `ReplayCompressionTree.cpp` | Clear the 8 KiB window and 8193 three-DWORD nodes |
| `0x0044CC70`, `0x0044CCA0`, `0x0044CCF0`, `0x0044CD30`, `0x0044CD60`, `0x0044CD90`, `0x0044CDF0`, `0x0044CE00` | `PbgMemoryFile.cpp` | Unsupported Write, two lifetimes, resource open, reset, bounded Read, Tell and Size |
| `0x0044CE90` | `PbgProcessLauncher.cpp` | Startup fields, CreateProcessA, optional STILL_ACTIVE polling |
| `0x0044CF90`, `0x0044CFE0` | `PbgWinResourceMemoryFile.cpp` | Separate physical lifetime owners with the same buffer cleanup |
| `0x00462EC0` | `KeyboardInput.cpp` | Virtual-key/scan-code maps, acquisition failures, joystick merge and state publication |
| `0x00463DF0` | `FileSystem.cpp` | Readability probe with runtime-flag-controlled critical section |
| `0x00464640`, `0x004646E0` | `AngleMath.cpp` | Float-rounded angle correction with a shared correction budget |
| `0x00465440` | `InputState.cpp` | UI counters at +14, held mask +12C and edge masks |

Headers retain only the physical fields used by these TH12 bodies. Unselected
TH11 Open/Seek implementations and unrelated controller/animation layouts were
not imported. Header declarations for unreconstructed methods are interface
hypotheses, not additional source mappings.

## TH12 binding and boundary evidence

The read-only local Ghidra review attested all 617,173 mapped `.text` bytes,
exported complete body ranges, checked incoming interior references and
inspected each return and following CC padding. None of the selected spans has
an external interior reference. Resource lookup, compression-tree reset and
process launch each have an internal three-byte alignment gap; their accepted
COFF extents include it. The comparator covers the complete min/max span,
including those bytes.

Candidate discovery compared neighboring-game code patterns with relocation
fields omitted only to find leads. Acceptance instead used a fresh TH12-bound
compiler object, its own complete function extent and every declared COFF
relocation. Current source, quoted headers and tool files are bound by the
artifact receipts. Every accepted complete comparison has zero differences.
No target byte array or patched executable is used as reconstructed source.

The independently checked target bindings include:

| Meaning | TH12 address / observation |
| --- | --- |
| Keyboard enabled / DirectInput keyboard | `0x004CF3FC` / `0x004CE908` |
| Runtime input/file flags | `0x004CEE78`, keyboard flag 400h and file-lock flag 8000h |
| UI input state | `0x004D48B8`, keyboard publication followed by `0x00465440` |
| Joystick merge | `0x00462A80`; reviewed WinMM/DirectInput selection and acquisition calls |
| File critical section / depth | `0x004CF128` / `0x004CF21A` |
| Cookie / cookie check | `0x004AD138` / `0x0046C932` |
| Pbg File / IFile vtables | `0x004A22DC` / `0x004A2304` |
| MemFile / Win32-resource stream roots | `0x004A23D4` / `0x004A241C` |
| Memory-file cleanup | Both destructor pairs assign MemFile then IFile; separate deleting slots at `0x004A23F0` and `0x004A2438` select the physical owners |
| Named-resource read / size | `0x0044C230` / `0x0044C310`; reviewed archive lookup and disk fallback |
| Resource index / count | `0x004CF2B0` / `0x004B4538`, stride 10h |
| Archive suffix | `0x004A2324`, `.dat` followed by NUL (five bytes) |
| Compression tree / window | `0x004B4540` / `0x004CC550` |
| Pi / two pi / negative pi | `0x004A3CD8` / `0x004A3CD0` / `0x004A3D08`; doubles of float-rounded values |
| Score blank name / completion multiplier | `0x004A0EE4`, eight spaces plus NUL / `0x004A3CE8`, double 100 |

All declared `__imp__` bindings were cross-checked against the TH12 import-name
and IAT tables, rather than only treating their addresses as interchangeable.
The manifest also enforces consistent addresses for shared external symbols;
keyboard polling binds its maintained repeat-state callee at `0x00465440`.

Input polling/repeat, file synchronization and angle helpers retain authored-game
classification based on their reviewed TH12 use. Generic helpers, Pbg lifetimes,
score/menu storage and the replay primitives remain origin-indeterminate: the
behavior is recovered, while original authorship and production TUs are open.
This avoids converting source similarity into an authored-code claim.

Private working evidence is `.analysis/borrow/unique-review.txt`,
`destructor-review.txt`, `memory-accessors-review.txt`, `callees.txt`, `bindings.json`, the compiler logs and the
per-unit strict comparison reports. Canonical retained inputs are the source,
recipes and `build/match/` artifacts; cold replay recreates the latter.

## Stage-marker frontier

The complete 113-byte TH12 owner `0x004055D0..0x00405640` scans opcode 16,
advances beyond the matching instruction and resets its timer. The stage global
is `0x004B43C0`, cursor +4C, timer +38 and time-scale binding `0x004B2ED0`.
Its caller in `0x004154D0` supplies the marker in EDX.

A neighboring-game normal-COFF prototype with an unused first fastcall parameter
can reproduce the register placement, but does not establish the original
source-level ABI. TH12 therefore keeps a natural one-argument semantic source
and the explicit `seek-stage-script-marker` frontier. Its current object is
117 bytes against the 113-byte target; the strict comparator rejects the extent.
Recover the real LTCG context/private calling convention before accepting it.
