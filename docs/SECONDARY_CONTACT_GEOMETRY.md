# Secondary reference rotated contact geometry

## Segment-only and centered rectangle owners (00437D00 / 00437F30)

The reviewed 555-byte segment-only owner uses the global 4B4514 reference
and the same rotation protocol as 00437A80: round XY differences, negate
the angle, round sine and cosine, and rotate the point. Test the rectangle
in its local coordinates. The expanded reference extents are multiplied
by 16; the inner extents are unscaled. The segment rectangle spans
[0,length] and [-width/2,width/2]. Ordered outside tests return zero;
outer-only overlap returns two; inner overlap returns one, independent of
contact grace, state and retained host animations. No transition is called.

The 674-byte owner instead uses the explicit reference in native ECX and
position in EAX, with three stacked scalars. The local rectangle spans
[-length/2,length/2] and [-width/2,width/2]. An inner overlap applies the
retained host, state 2/4/3, flag 2 and positive grace-time gates before
calling the actual contact transition at 00438370. Outer-only overlap
returns two before these gates. Unordered comparisons are not treated as
ordered separation.

Both complete owners have natural C++ source in SecondaryRotatedContactGeometry.cpp.
The first selected cold PE/MAP/PDB graph gives 534/555 and 641/674
bytes, with all five and six native external field roles respectively.
Private receiver and position inputs are already recovered; aligned
frames, x87 spills, and branch layout differ. Strict extent comparison
rejects both; neither is exact.

The focused real-CRT fixture tests edge inclusivity, near and far bands,
both signs of the rectangle, rotated coordinates, unordered values, the
distinct explicit owner, and the transition gate. The actual transition
is an observation boundary in this fixture, not a replacement production
implementation. The maintained transition and its dependencies are
included in the selected linked comparison graph.

## In-place vector reuse and aligned angle storage

The native rotation overwrites the original XY pair and the two bounds
are reused between the outer and inner comparisons. Express those
operations as in-place CameraVector XY assignments, leaving the unused Z
members untouched. Evaluate the half-width and half-length comparisons in
their observed order rather than precomputing both doubles. The unaligned
vector control gives 538/555 and 663/674. Aligning just the local point or
a returned two-component delta did not reproduce the native stack
realignment and reduced the candidate sizes substantially.

The selected control preserves the rounded negative angle in an aligned
single-precision local, read by both float-overload trigonometric calls.
It restores the native EBP prologue and ESP alignment, with a 3Ch rather
than 34h local frame. Both complete cold contributions now have **557/555**
and **682/674** bytes, all five and six external fields respectively.
Address-normalized positional diagnostics improve from 535 to 445 and
639 to 572 differing/missing positions. These counts are diagnostic only;
both complete strict comparisons reject the extent. The double-overload
control loses the native float-result staging and gives 525/555 and
650/674; retain the float overload. The focused real-CRT geometry/gate
fixture passes again. Remaining differences are frame allocation, local
homes and x87 scheduling, not missing geometric paths.
