# TH12 knowledge base

## Original 1.00b identity

The supplied Japanese `th12.exe` is 737,280 bytes, SHA-256
`d8d644d2e64957a3031b1a1399d0502e1ddaa5252d2c4e492770ad6717827628`.
The fixed thcrap database classifies this exact digest as original v1.00b. The
bundled Chinese `th12c.exe` has SHA-256
`15aeca37d7d4ec8089c5227b0871caba0b0d908b1c1d23365e6713ea7f0bd403`.
Both have the same size, so filename/size alone is insufficient.

## Historical compiler candidate

Direct PE parsing gives linker 9.0. Rich build 21022 dominates, with product IDs
131/132 and 138 present alongside linker/resource/library records. This supports
VC9 RTM, including normal C/C++ and LTCG compiler inputs, independently of TH10.
The existing pinned compiler candidate reports 15.00.21022.08. Original flags,
TU grouping, `/GL` ownership and link order remain unknown.

## Mapping and runtime dependencies

PE32 i386 image base is `0x00400000`; entry is `0x0046E81D`. The four sections
are `.text`, `.rdata`, `.data`, `.rsrc`, and relocations are stripped. `.text`
has 617,173 virtual bytes ending at inclusive `0x00497AD4`; use that size for
mapped-memory attestation rather than the 617,472-byte padded raw section.

Observed imports include DINPUT8, DSOUND, d3d9, **d3dx9_40**, WINMM, KERNEL32,
USER32, GDI32 and ole32. A runtime baseline needs the original DAT/BGM and the
appropriate D3DX9 implementation as well as the EXE. Existing Wine supplies the
runtime candidate; no system DirectX installation is required by this bootstrap.

## Infrastructure transfer

Workflow and acceptance rules follow TH10. The VC9-capable frontends and
comparators come from the local TH11 implementation, with TH12 names, target
binding and isolated runtime state. No game function source, address mapping or
accepted match is transferred. A copied linked-Oracle graph test depended on a
TH11 source file; the TH12 test uses a temporary synthetic source instead.

The local query operation `list_functions` takes `OFFSET LIMIT FILTER`; pass an
explicit empty string to list without filtering. The frontend requires a
completion marker and rejects script exceptions even when Ghidra exits zero.

## Shared core and register-assignment limit

The first shared-core recovery is documented in [BORROWED_CORE.md](BORROWED_CORE.md).
TH11's selected normal-COFF source transfers efficiently after independent TH12
boundary, IAT/global/callee and complete byte review. Preserve its separate
repeat-state layouts: UI counters +14 versus replay counters +94. For the
Pbg streams, Seek returns AL-only; Read returns the actual byte count and Write
checks whether the full requested length was written. ReadWhole retains the
native unsuccessful-seek path without adding a compensating free.

The two MemFile-like destructor pairs are distinct physical owners. Their
bodies share MemFile-to-IFile vtable transitions; the live MemFile and
Win32-resource vtables choose different scalar-deleting entries. Identical
cleanup code alone is insufficient to assign the class owner.

The stage-marker helper is a useful limit on source borrowing. Its native
EDX parameter can be mimicked by an unused first fastcall formal, but that does
not recover the original source ABI. The maintained one-argument semantic
source stays nonexact until the original LTCG context is understood.

## Linked shared-core findings

[LINKED_SHARED_CORE.md](LINKED_SHARED_CORE.md) records the `/GL` source groups and
TH12 bindings. The random functions' ESI receiver emerges from an ordinary
source parameter and a real call graph; there is no need for an artificial
fastcall argument. The 32-bit random result packs pre-rotation words while
updating the stored seed after each step.

`MainRuntimeView` at `0x004CE8E8` supplies a common physical explanation for the
previous file globals: flags +590, critical sections +810 (24-byte stride) and
depth bytes +930. Slot 2 agrees with the earlier file lock; chain/log/random use
slots 0/3/10. Keep these as aliases of existing target storage when later closing
the product data graph.

The replay match-search and delete owners are adjacent at `0x0044CB00` without
padding. The predecessor has six internal alignment bytes. Boundary review
therefore follows complete control flow and neighboring owners, rather than
requiring an arbitrary padding pattern.

## Resource pipeline and next animation lead

The reviewed resource pipeline connects `LoadResourceFile` (`00463C10`),
`ReadArchivedFile` (`0044B7B0`) and case-insensitive directory lookup
(`0044B920`). Archive entries are 16 bytes; packed length comes from the next
entry's offset. The filename-byte sum selects one of eight 12-byte cipher rules
at `004AE530`. `ScatterXorBlocks` (`004639D0`) and the decompressor (`0044C710`)
remain separately open owners even when the caller is exact.

The next animation context needs target-specific work. Attested decompilation and a bounded raw-instruction review of TH12
`CreateAnimationFileTexture` at `0045F880` show a
`D3DXLoadSurfaceFromSurface` failure branch that reports
`D3DXLoadSurfaceFromSurface error\n` through `004622E0`; that branch is absent
from the inspected TH11 natural source. It also shows a direct D3DX texture
creation call in the resized-copy path. The full owner is 503 bytes. The call at `0045F9E9` goes through the D3DX thunk
`0046C71C`; EAX is tested and the failure path pushes the selected format plus
the literal before calling `004622E0` at `0045FA03`. Confirm the remaining
arguments and cleanup before adapting the producer graph. The private observation is
`.analysis/borrow-linked/animation-file-texture.txt`. Do not count the old file
texture implementation as a TH12 recovery merely because neighboring chunk
owners have matching code shapes.
