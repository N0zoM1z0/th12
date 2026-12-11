# Animation position tween setup (00427B90)

The complete228-byte owner configures the existing StageVectorTween at
VM+9Ch. Native calls at0042719B,00449679 and00449A23 pass the VM,
initial position (often VM+424h), target vector, duration and byte mode.
The body stores duration, copies the actual global vector at004CE8D0
into each of the two control vectors, zero-extends the mode, then
copies the initial and target vectors. The timer initializes its scale
pointer and bit1 on first use, retaining other flag bits; all calls
reset fraction/current to zero and previous to -1. Existing scale
pointers on initialized timers remain untouched. This owner sets up
the tween; it does not immediately write VM position or step it.

The initial aggregate control assignments generated214/native228 bytes
and merged the six external-vector loads into three. Independent
ordinary memcpy calls for each control vector restore the observed
six word loads and their ordering, as well as the single saved ESI.
Copying all four vectors via memcpy and a volatile raw-word variant
produced the same selected code; the simpler two-copy source is retained.
Fresh selected cold PE/MAP/PDB comparison reproduces the native EAX VM,
EDX initial, ECX target, two stack arguments, RET8, all228 bytes and
seven linked fields with zero differences. The actual menu and item
caller owners remain separate obligations.

The same focused item/tween real-CRT fixture verifies the existing VM
position as initial input, independent target and nonzero external
controls, signed duration and byte mode, first-use timer binding,
preservation of a live alternate scale, unrelated flags, negative-zero
and NaN endpoint words. All examples pass.
