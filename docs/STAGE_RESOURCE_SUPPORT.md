# Shared resource prerequisites for Stage acquisition

The later [actual resource integration](STAGE_RESOURCES.md) now exercises these
providers through Stage loading, activation/update/draw and teardown. The
prerequisite checkpoint and independent native contexts below remain preserved.

The existing resource/document sources still declared three physical native
providers without maintained bodies. They are now reconstructed before actual
Stage loading integration, with independent runtime/index and resource inputs.
Boundary review, origin attribution, source presence and exact acceptance remain
separate. Original nominal type/TU identity and authorship remain indeterminate.

| Owner | Native/candidate bytes | Exhaustive fields | Complete cold result |
| --- | ---: | ---: | --- |
| LeaveRuntimeCriticalSection 431800 | 37/37 | 1 | One byte differs |
| ArchiveTrace 44BCD0 | 1/1 | 0 | Exact |
| TraceAnimationLoad 4622E0 | 1/1 | 0 | Exact |

## Runtime unlock

The native helper accepts runtime in EDI and index in ESI. When the runtime's
8000h flag is set, it leaves the indexed Win32 critical section and only then
decrements the corresponding byte-depth cell. Other flag bits and the disabled
path are unchanged. There is no new index guard or lock operation when disabled.

The ordinary source declaration remains stdcall with its real runtime/index
inputs. Actual resource loading plus independent generic inputs naturally
retain the native private registers and RET. Full PE/MAP/PDB ownership and the
sole LeaveCriticalSection IAT field are replayed. Only +1Fh differs: native uses
SIB 3Eh (ESI base/EDI index), candidate 37h (EDI base/ESI index) for the same
unscaled depth address. This is a complete 37-byte frontier, not exact credit.
A scalar-first pointer-expression experiment produced the same code; the final
source retains the direct array expression. No fake ABI/register declaration,
padding or masked field is used.

Real-CRT examples use a separate runtime object and actual Win32 critical
sections zero/two/ten. Nested entry twice, disabled release, enabled releases
one at a time, recursion counts, byte-depth changes and retained other flags
all pass. This validates the owned source protocol, not original-game threading
or malformed-index behavior.

## Trace entries

Canonical bytes and read-only analyzer references establish two complete
one-byte RET owners. Their incoming archive/document/texture calls supply trace
arguments, but the entries read nothing and emit no output. Empty void bodies
reconstruct that observed behavior; they do not stand in for missing resource,
decoder or initialization work. Following CC padding is excluded and there are
no external interior entries. Origin remains unknown/indeterminate.

The existing document and texture callers use separate source spellings for the
same physical animation hook. ResourceTrace.cpp retains both conventional
facades, plus the archive hook. Actual public symbols and a complete one-byte
primary-TU PDB contribution remain unambiguous in the cold producer, including
compiler folding of empty bodies. Both physical target owners replay exactly
with zero fields; only those two physical entries enter the exact ledger.
Original product function placement and linker/TU identity remain open.

```bash
scripts/repo-python scripts/build-match-unit.py --unit leave-runtime-critical-section --unit archive-trace --unit animation-load-trace
scripts/repo-python scripts/compare-linked-function.py --unit leave-runtime-critical-section
scripts/repo-python scripts/compare-linked-function.py --unit archive-trace
scripts/repo-python scripts/compare-linked-function.py --unit animation-load-trace
scripts/repo-python scripts/test-runtime-critical.py
```

Actual Stage loading can now reuse these source providers along with the
resource archive/cipher, ANM acquisition/decoding and slot/lifetime owners. The
complete Stage acquisition gate, native exact/product closure and original/
reconstructed runtime comparison remain open.

## Entry register for the next integration

- Stage loader calls LoadResourceFile with archive mode zero. That path uses the
  archive directory/stream; it has no automatic disk fallback. Preserve the
  existing source-cache branch and relative fixups in the copied STD data.
- Uncached ANM acquisition sets busy to one and waits while runtime flags 180h
  are clear. A serialized source example can use the observed 100h caller state,
  then actual UpdateAnimationDocumentSlots/AdvanceAnimationDocument to finish
  decoding before activation. Cached acquisition returns its existing slot.
- A generated ANM chunk named `@R` selects actual CreateAnimationRenderTarget,
  which calls device CreateTexture directly. Actual decoding still queries
  level-zero dimensions and installs sprite/script records. This provides a
  concrete SDK-input path through real acquisition/decoding without game files.

The relevant Stage consumers are loader 4044F0/297, initializer 402A40/630,
destructor 402CC0/603 and creator 402F40/159. Reuse their maintained source and
actual activation/countdown providers; preserve their raw object-VM allocation
and ownership rules. These are next-work inputs, not completed acquisition
execution or exact results.

December 11 focused LeaveRuntimeCriticalSection diagnostic: the
actual ResourceFile caller and independent lock input retained a
37-byte candidate with the same SIB-byte difference at +31.
Equivalent pointer-first, local array-pointer and postfix decrement
forms also retained that one non-address difference. No source or
canonical recipe change and no exact credit.
