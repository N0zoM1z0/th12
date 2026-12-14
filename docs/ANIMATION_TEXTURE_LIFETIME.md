# Independent animation texture row cleanup

The previously unlisted native entry 004605E0--0046060B uses the established
20-byte AnimationDocumentTextureView. If the COM texture is nonnull, it
calls its Release slot and clears the texture pointer. It then reads the
live heap-source pointer, frees a nonnull source through the actual CRT
free service, and clears that pointer. The row itself, source size, bytes
per pixel and flags are preserved. The complete body ends in RET with
adjacent INT3. Mapped executable E8/E9 and whole-image absolute scans
found no entry/interior reference candidates. Its nominal declaration,
original standalone caller and authorship remain unknown. The already
recovered inline cleanup in DestroyAnimationDocument is not replaced by
a speculative external call.

The pinned VC9 cold linked graph reproduces the full **44/44-byte** primary
PDB contribution with one external free field at offset 29 and zero
differences. The actual private ESI receiver is selected by the ordinary
argument-producing probe. No manual register declaration or padding.

The independent real VC9 CRT fixture exercises six combinations of
null/non-null texture and source, idempotence, live source replacement
during the controlled COM Release callback, and preservation of the
remaining row and surrounding guards. Both heap allocation and free
use the real CRT. This is bounded source behavior evidence, not original
game execution or a real Direct3D resource test.

```sh
scripts/repo-python scripts/build-match-unit.py --unit release-animation-document-texture
scripts/repo-python scripts/compare-linked-function.py --unit release-animation-document-texture
scripts/repo-python scripts/test-animation-texture-lifetime.py
```
