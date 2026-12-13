# Four-color scene transition rectangle (00452140)

The complete independently reviewed 517-byte owner follows the solid
rectangle at 00451F30. It consumes the rectangle in private EDI and four
stack colors, in triangle-strip order (top-left, top-right, bottom-left,
bottom-right). The existing 20-byte pretransformed diffuse vertex is
reused without changing its nominal layout. Flush the current batch
before reading the rectangle, set Z=0 and RHW=1 on each vertex, and submit
two triangle-strip primitives. The four colors are independent words.

The actual device state protocol selects diffuse color and alpha,
uses inverse source alpha destination blending and FVF 44h, and then
sets the four native texture-stage restoration states. All device loads
are live. After drawing, reload the renderer and clear its texture and
cache word, set blend 7 and invalidate the three cached bytes. Do not
replace these stores with a broader renderer reset or restore a previously
captured device. The original caller installation remains unverified.

The selected cold VC9 LTCG graph uses the real batch-flush and solid
rectangle providers. The complete 517-byte primary PE/MAP/PDB owner
matches all 14 native linked fields (including the runtime device addend)
and every byte with zero differences. No artificial alignment, ASM, or
padding was introduced.

The existing scene-transition real-CRT fixture now includes independent
four-color submissions, ordered 11-call state sequences, live device and
renderer replacement during draw/restore, and a pending batch whose
flush changes the renderer before the gradient. It also retains all
previous solid rectangle/registered callback checks. These are bounded
COM-boundary observations, not original-game runtime equivalence.
