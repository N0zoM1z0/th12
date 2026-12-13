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
