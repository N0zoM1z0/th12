# Shared VC9 linked owners

TH12 also preserves substantial TH11 `/GL` code shapes. The maintained natural
C++ and declared producer graphs recover private register conventions without
naked assembly or artificial parameters. Canonical acceptance uses the full
primary-source PDB contribution, PE/MAP/PDB identity, source/tool/producer receipts,
exhaustive decoded link fields and complete zero-difference target replay.
`config/matches.csv` and generated `PROGRESS.md` identify the accepted subset;
source-present frontiers are kept separate.

## Reviewed source groups

| TH12 entry | Source | Recovered behavior |
| --- | --- | --- |
| `0x0044C960` | `ReplayCompressionSearch.cpp` | 8 KiB ring, up to 18 compared bytes, best-match output, replace full match or insert leaf |
| `0x0044CB00` | `ReplayCompressionTreeOps.cpp` | Remove a tree node through child splice or predecessor replacement |
| `0x0044CB50` | `ReplayCompressionTreeOps.cpp` | Reparent the replacement child and unlink the old node |
| `0x0044CBA0` | `ReplayCompressionTreeOps.cpp` | Transfer parent/children and repair both child-parent links |
| `0x0044CC30` | `ReplayCompressionTreeOps.cpp` | Rightmost node of the left subtree |
| `0x0044FE00` | `MainWindow.cpp` | Close, activation, resizing, cursor visibility, menu suppression and default Win32 dispatch |
| `0x00462380`, `0x00462420` | `ChainRegistration.cpp` | One-shot initialization callback, priority insertion into update/draw lists, critical section 0 |
| `0x00462890` | `ChainRemove.cpp` | Find in either chain, unlink, clear callbacks and conditionally delete owned storage |
| `0x00462DB0` | `JoystickButtons.cpp` | Clear/publicize 128 button bytes; WinMM mask or DirectInput Poll/Acquire/GetDeviceState |
| `0x00463E80` | `WholeFile.cpp` | Whole-file write with explicit creation and partial-write failure paths |
| `0x00463FB0`, `0x00464070`, `0x00464130` | `SharedFile.cpp` | Shared write/read open and write-count verification |
| `0x00464190`, `0x004641E0` | `SharedFileReadHelpers.cpp` | Allocate/read from shared handle and close/unlock reader |
| `0x00464220` | `LogBuffer.cpp` | Format through an 8 KiB stack buffer and append only when the stored log has room |
| `0x00464300` | `ErrorLog.cpp` | 512-byte formatting scratch, shared log append and error flag at +2004 |
| `0x004643D0`, `0x00464440` | `Random.cpp` | 16-bit recurrence and two-step 32-bit packing, call counters and critical section 10 |

These are physical source views, not recovered original class/TU names. Their
origins remain explicitly indeterminate while their byte exactness can be
accepted independently. Unimplemented declarations do not create extra owners.

## Native conventions and state

Compression match search has two meaningful source arguments:
`int __stdcall FindReplayCompressionMatch(int position, int *matchPosition)`.
LTCG assigns position to EDX and leaves the output pointer on the stack (RET4);
incoming ECX is not a third formal. Splice/replace use ordinary two-argument
`__stdcall` source signatures but private ESI/EDX and EAX/EDX linked inputs.
The complete compressor0044C3F0 is now maintained source with a nonexact
793/native795-byte primary. See [compression notes](REPLAY_COMPRESSION.md).
Existing helper acceptance and original TU/authorship remain separate.

The random functions keep their real receiver in ESI. An ordinary
`RandomStateView *` parameter and the two-input `random-context.cpp` call graph
let VC9 select this convention naturally. The 16-bit recurrence computes
`x = (seed ^ 9630h) - 6553h` modulo 16 bits and stores a two-bit rotation of x.
The 32-bit return packs the two pre-rotation words; it does not concatenate the
two rotated stored seeds. The calls counter advances once or twice respectively.

The runtime view is rooted at `0x004CE8E8`. Flags +590 alias the already reviewed
`g_InputRuntimeFlags` at `0x004CEE78`. Critical sections start at +810 with a
24-byte stride, and byte depths start at +930. Slot 2 exactly aliases the prior
file critical section/depth; slots 0, 3 and 10 serve chain, log and random paths.
This is one partial physical view, not a new independent data allocation.

The shared file handle is `0x004AE590`; individual joystick buttons are published
at `0x004D4EB0`. The compression node table/window remain `0x004B4540` and
`0x004CC550`, with root index at `0x004CC548`. The window procedure uses runtime
+114 for windowed mode, +B14/+B18 for activation state and +B40 for resize flags.

Target import-name/IAT rows were checked against every declared Win32 import.
The shared symbol bindings agree across earlier COFF owners and these linked
recipes. Bound error/open/write strings were read from the TH12 target and
checked against the maintained C++ literal spelling. Link-field addends retain
interior field offsets; the entire runtime object is not mapped to each member.

## Boundaries and evidence

The local read-only Ghidra queries attest the complete mapped text before
reporting each span, body range, caller, callee, interior reference and neighbor.
The selected spans have no external interior reference. A following instruction
can be the immediately adjacent owner's start, as at the compression search/delete
boundary; a boundary does not require CC padding. The predecessor helper's
six-byte internal alignment gap is included in its complete 49-byte owner.

Historical reviews and canonical reports under `.analysis/borrow-linked/`
were pruned. Generated PE/MAP/PDB families and their receipts under
`build/match-linked/` are disposable caches, not guaranteed live evidence.
Cold-build a selected recipe before its next comparison; see
[artifact retention](RE_ARTIFACTS.md).

The borrowed encoder, screenshot worker and chain dispatch sources under
`probes/` are non-runnable producer-context hypotheses. They preserve useful
call graphs for the selected owners, but receive no game source mapping or
exactness credit. The linker data-anchor harness is never executed. Production
TU partition, complete resources/data, native game linkage and runtime closure
remain later work.

## Resource and archive pipeline

The next coherent group covers `LoadResourceFile` at `0x00463C10`,
`ReadArchivedFile` at `0x0044B7B0` and `FindArchiveEntry` at `0x0044B920`.
Their reviewed complete extents are 466, 300 and 53 bytes respectively. Canonical
ledger status, rather than this source-presence table, determines acceptance.

The main loader preserves the archive-versus-disk split, optional size output,
path-basename behavior and critical-section-2 cleanup. The archive reader uses
16-byte directory entries, obtains packed size from the following entry's
offset, retains the stream's Seek slot +18 and Read slot +8, selects one of eight
cipher rules by the filename-byte sum and distinguishes packed/unpacked lengths.
The lookup compares names case-insensitively with `_stricmp`.

Ordinary C++ parameters and the resource/read call graphs let VC9 assign the
lookup receiver to EAX, lookup name to EBX, and the archive-reader filename to
ECX. These recovered linked conventions remain distinct from the public source
signatures. `src/ByteCipher.cpp`, `src/ArchiveDecompress.cpp` and
`src/RuntimeCritical.cpp` now supply maintained physical owners; consult
the ledgers for their exact status. Remaining `probes/` callers establish
compile context only and receive no source mapping or exactness credit.
Complete canonical data/native linkage and runtime closure remain open.

The source graph and target layout were reviewed historically in the now-pruned
`.analysis/borrow-linked/resource-review.txt`; target error/trace literals were
checked against their C++ spelling along with the runtime aliases and IAT rows.
The canonical comparison retains every declared resolved field and all owned
bytes, including error cleanup and return paths.


## December 11: four-step random owner (00464580)

The separate 45-byte entry calls the real RandomNext16 four times on
the same state, returning the first two resulting seeds as the low and
high halfwords of one 32-bit value. The third and fourth calls still
advance the seed and call count. This differs from RandomNext32, which
uses two updates within its own critical-section protocol. No original
incoming reference or nominal owner is asserted. A two-word temporary
with two discarded call results emitted a 41-byte body with EAX input.
The natural four-word/two-dword union captures all four actual results
and returns its low dword; VC9 elides the dead upper-word stores, but
retains the native eight-byte local and ECX receiver. Both bounded
contexts produce identical native code. Fresh selected cold comparison
replays all45 bytes and four linked fields with zero differences.

The same focused fixture checks RandomFourSteps against four independent
seed transitions, returned word order, call-count wraparound, the unused
state word and balanced critical-section depth, with runtime locking both
enabled and disabled. All real-CRT examples pass.
