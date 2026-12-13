# Independent raw scene primitive owners

The gaps between the reviewed textured strip and fan contain three complete
native owners: 0045C4D0--0045C559 (138 bytes), 0045C560--0045C6AF
(336 bytes), and 0045C6B0--0045C7FF (336 bytes). The latter pair is
contiguous, with RET8 immediately before the next entry. Full-text raw
relative scans found no exterior interior destinations. The fan's six
raw absolute coincidences cross decoded instruction boundaries and are
not pointer references. Original incoming callers, names and authorship
remain unverified.

The quad entry receives a renderer, VM and four supplied textured
vertices. Require both active/visible bits and nonzero alpha. When the
sprite texture changes, publish it to the renderer cache before flushing,
then reload the cached texture for SetTexture. A geometry change flushes
again before setting mode one. Apply the actual VM draw state, append the
quad using the maintained six-vertex triangle-list expansion, and return
zero. No visibility failure dereferences the renderer or vertices.

The two diffuse owners receive the renderer, the VM used by the actual
draw-state service (inherited EDI in native code), and a caller-owned
array of 20-byte pretransformed diffuse vertices. They differ only in
the strip/fan primitive type and relative call displacements. Flush a
pending passed batch, set FVF 44h if geometry differs from four, apply
the actual VM draw state and select diffuse texture-stage arguments.
Flush the live global batch, disable Z writes, and submit count minus two
primitives. The raw paths have no active/visible/alpha gate. Reload the
global renderer after drawing and invalidate geometry, cached bytes
+4B5641h/+4B5643h and blend (7). Unlike the separate transition rectangle,
do not clear its cached texture or adjacent cache word. Restore the four
texture-stage states on the live device, not a previously captured device.

All three complete primary VC9 LTCG PE/MAP/PDB contributions replay
with zero differences in the selected graph containing the real batch,
draw-state and append providers. The native field counts are five,
sixteen and sixteen respectively. No fabricated registration, padding
or assembly is used.

The focused real-CRT fixture uses observed COM method boundaries,
actual batch flush, VM draw-state and quad append sources. It covers
all three early gates, unchanged texture, texture replacement during
flush, expanded vertex order, both raw primitive types, distinct
passed/global batches, pending batches and replacement of the global
renderer/device during draw. It verifies the complete ordered
texture-stage transitions, Z-write change, raw vertex stride/count,
and preservation of unrelated texture/cache fields. All examples
pass; original-game runtime and production caller closure remain open.
