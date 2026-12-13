# Text workspace surface transfers

The independent reviewed native owners 0044E060 (201 bytes), 0044E130
(217 bytes), and 0044E210 (657 bytes) operate on the supplied
TextSurfaceView rather than implicitly using the global text workspace.
They use the existing IDirect3DSurface9 GetDesc, LockRect, UnlockRect
slots (30h, 34h, 38h). The whole workspace RECT is locked; the source
and destination row pitches remain independent. A missing bitmap
returns false without any surface call. Readback uses READONLY and
does not check the LockRect result; write and blend return false on
any nonzero result. A format mismatch skips pixel changes but unlocks
and returns true. The copy paths read the live workspace height after
each row and copy the captured workspace pitch in bytes.

## Pixel blending

The blend worker addresses the destination by its row pitch and X
pixel offset, and the source from the beginning of the workspace.
Each of the three supported formats has an independent nested loop:

* A8R8G8B8 (21): blend the three color bytes by signed arithmetic
  (source - destination) * source alpha >> 8, leaving destination
  alpha unchanged.
* A1R5G5B5 (25): copy the 16-bit pixel only when source bit 15 is set.
* A4R4G4B4 (26): blend the high nibble of the first byte, store it,
  and only then blend the low nibble using that already-updated byte.
  The second byte blends its low nibble; alpha uses
  ((old byte >> 2) & 3Ch) + source alpha, saturated at 15. These
  unusual native operations are deliberately not replaced with
  conventional alpha compositing.

After each row advance by the corresponding pitch minus the actual
pixel bytes traversed. Zero or negative dimensions do not enter
the inner/outer loop as appropriate. A same-format unsupported
pixel type returns false without reaching UnlockRect; the readback
failure and unsupported-format paths retain the original quirks
rather than claiming a hardened API.

## Selected verification

The first VC9 LTCG graph produced read/write/blend extents
202/201, 205/217, 654/657, respectively. Direct lock-pitch access
and native source/row count captures give read 201/201, with the
sole native memcpy field at offset 148 and 142 differing bytes after
strict replay. Write retains 205/217 and its sole memcpy role;
strict extent rejects. The selected decrementing blend rows and
explicit integer channel captures give 658/657 with no external
linked fields, matching the native external field count. Its raw
positional diagnostic (not an exactness metric) improves 634 to
498 differences including excess bytes. Strict extent rejects.
None of these three owners earns exact credit.

The real VC9 CRT fixture uses an observing COM surface boundary,
different source/destination pitches, nonzero destination X/Y,
sentinel regions, all three pixel formats including the nonstandard
A4R4G4B4 alpha-zero case, lock failures, mismatch, missing bitmap,
unsupported format and zero width. It checks explicit expected
pixel bytes and call order. This is not an original-game runtime
equivalence or malformed-input safety claim.
