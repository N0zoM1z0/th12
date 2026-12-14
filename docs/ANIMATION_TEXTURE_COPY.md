# Animation texture rectangle transfer

The previously unlisted complete owner at 00460B10--00460C2C has three
RET16 exits and adjacent INT3. The native entry accepts renderer in EDX,
destination texture index in EAX, source texture index in ECX, then
destination/source file indices and destination/source rectangle pointers
on the stack. The complete physical role uses the existing renderer file
slots, document texture table, and 20-byte texture row. Mapped executable
relative-entry/interior scan and whole-image entry/aligned-interior
absolute scan found no standalone reference candidates. Original nominal
signature, standalone caller and authorship are unverified.

The source first tests both texture pointers; a missing texture returns
before flushing. It calls the actual FlushRenderBatch, reloads the
destination texture and requests level zero, then reloads the source
texture and requests its level zero. A nonzero destination result returns
without releasing an unacquired surface. A nonzero source result releases
only the destination. Otherwise D3DXLoadSurfaceFromSurface uses the
supplied rectangles, null palettes, default filter (-1) and zero color
key; both surfaces are released destination first on success or failure.

The selected complete cold VC9 /GL graph has **243/285 bytes** and retains
both native external linked roles. The private entry register/stack
assignment and first 77 bytes through both null checks agree before the
first call; FlushRenderBatch's field is at the native offset 78.
The D3DX field is at candidate offset 205 versus native 218. The compiler
reuses each loaded COM object rather than the native split pointer reads,
and merges the two equal cleanup arms after D3DX. Removing /EHsc or
selecting /Ob2 in separate retained-provider diagnostics did not change
the extent. Strict complete-extent replay rejects; no Exact credit.

The real VC9 CRT fixture uses the actual FlushRenderBatch implementation
and controlled D3D9/D3DX service boundaries. It exercises missing textures,
nonzero positive destination failure, source failure, successful and
failed copy, the exact rectangle and filter arguments, release order,
batch reset, and replacement of the destination during flush and source
during the first surface acquisition. It is source behavior evidence,
not an original-game or real-D3D runtime test.

```sh
scripts/repo-python scripts/build-match-unit.py --unit copy-animation-texture-rect
scripts/repo-python scripts/compare-linked-function.py --unit copy-animation-texture-rect
scripts/repo-python scripts/test-animation-texture-copy.py
```
