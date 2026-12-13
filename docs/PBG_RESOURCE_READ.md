# Named PBG resource read and size wrappers

The complete reviewed fastcall owners at 0044C230 (218 bytes) and 0044C310
(202 bytes) fill the two previously unresolved services used by the
44CD30 memory-file opener. Both call the maintained 44C130 lookup with the
original pathname. A matching 16-byte record is the archive-state
projection (entries, count, pathname, stream); use the name after the
first slash, or the whole pathname if there is no slash. The read path
passes a null output buffer to the existing archive decoder and the size
path invokes the existing unpacked-size lookup. A matched archive whose
member is missing does not fall back to a disk open.

When no archive record matches, construct the temporary 12-byte file
owner with the native Pbg::File vtable, invalid handle and zero access.
Open with the shared read-mode string. The read wrapper uses the handle
size (zero on an invalid handle) as the whole-file read limit; the size
wrapper returns the queried size or zero. The actual file destructor
closes a live handle. These are native path and ownership protocols,
not a hardened resource loader.

## Scoped compiler verification

The initial selected graph gave 218/218 and 205/202 bytes. The read
wrapper had one shifted linkage field because the compiler specialized
the real Open member's receiver and mode convention. Keep the real
Open, lookup and whole-file IO providers at their ordinary normal-COFF
interfaces, and the file-destructor TU at /Ob2 for native inline
cleanup. In the final complete cold PE/MAP/PDB graph the 218-byte read
wrapper is **exact**, all 11 fields including the owning static EH
handler and every byte zero-difference. The size wrapper is 197/202
with all ten field roles (including its static handler); strict extent
rejects. Moving the result initialization earlier did not improve the
size owner. No exact credit for that owner or for unreviewed EH data.

The real-CRT fixture uses a synthetic LZSS literal and overlapping
backreference stream with the actual archive lookup, cipher and decoder,
the actual memory-file opener, and a real temporary disk file with the
maintained file open/IO/destructor providers. It checks both prefixed and
unprefixed archive names, case-insensitive member lookup, missing members
without disk fallback, decompressed bytes, seek/read failure, memory-file
cursor movement and short final reads, reset, disk file contents, size and
handle closure (deletion succeeds), and missing disk files. The fixture
provides synthetic vtable and archive directory inputs; it does not
claim original-game data equivalence.
The existing native equal-packed-
and-unpacked-length path may return a freed allocation when no output
buffer is provided; this reconstruction preserves that provider and
does not exercise or claim to repair its ownership issue.
