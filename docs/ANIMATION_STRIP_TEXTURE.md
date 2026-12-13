# Interleaved animation strip texture writers

The independently reviewed 264-byte functions at 0045C150 and 0045C260
consume an animation drawing VM in ECX, a caller-owned vertex array in
EDI, and its count in EAX. A count below three returns -1 before reading
the owner or writing any vertex. The native reference inventory has no
proved incoming call or address use; do not claim an original caller.

Both functions derive a longitudinal start from corner 2 V plus the
relevant texture offset, and a single-precision step from the difference
of corner 2 V and corner 0 V divided by ((count + 1) / 2 - 1).
First fill the even vertices using corner 0 U plus the transverse offset,
then restart the longitudinal value and fill the odd vertices with
corner 1 U. The two sides use the same step even with an odd count.
Each longitudinal subtraction is rounded to the float coordinate.
0045C150 writes the longitudinal value to U, 0045C260 writes it to V;
the transverse assignment and offset are exchanged correspondingly.
The existing 28-byte RenderVertex retains its position fields.
Both functions write the VM color and RHW=1, then return zero.

The selected pinned VC9 LTCG context preserves independent logical
inputs and both bodies. Each complete 264-byte primary contribution
replays exactly with zero linked fields and zero differing bytes.
The private receiver/count and vertex registers are recovered by the
compiler, not imposed by assembly or padding. The focused real CRT
fixture checks counts -1 through 10, both directions and reversed spans,
exact coordinate values, unchanged position and trailing sentinel data,
and the null-argument early-return case. This verifies the source
protocol but does not identify the missing production callers.
