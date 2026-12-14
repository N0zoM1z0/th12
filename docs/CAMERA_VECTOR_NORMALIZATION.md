# Independent camera-vector normalization and Z access

The previously unlisted entries at 00406190 (four bytes) and 004065C0
(38 bytes) have complete RET / RET4 extents bounded by INT3. The first
reads the third float from the three-float vector in EAX. The second
calls the native D3DXVec3Normalize with independent output and input
pointers, then scales each output component by the stacked float. The
D3DX result pointer is not used. Mapped executable E8/E9 and whole-image
absolute scans found no established entry or interior reference
candidates; original nominal declarations and standalone callers remain
unverified. No speculative attachment to other owners is introduced.

Both complete primary PDB extents pass the selected cold VC9 linked-PE
comparison with zero byte differences. Z access has no linked fields.
Normalization retains the real D3DXVec3Normalize@8 linked role at offset
3 and the native ESI output, EAX input and stacked factor. The source
uses natural C++ and the existing SDK service contract.

The separate VC9 real-CRT fixture forwards normalization to the actual
D3DX9_40 runtime export. It checks independent and aliased output for
30 vector/scale combinations, including zero vectors, negative and
signed-zero scale, source preservation, guard words, and Z payload
preservation (including a quiet NaN). It is a bounded source test, not
original-game runtime equivalence.

```sh
scripts/repo-python scripts/build-match-unit.py --unit normalize-and-scale-camera-vector --unit get-camera-vector-z
scripts/repo-python scripts/compare-linked-function.py --unit normalize-and-scale-camera-vector
scripts/repo-python scripts/compare-linked-function.py --unit get-camera-vector-z
scripts/repo-python scripts/test-camera-vector-normalization.py
```
