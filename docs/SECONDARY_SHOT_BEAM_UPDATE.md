# Secondary beam shot update (0043A6B0)

The independently reviewed 331-byte owner occupies the native update
callback table cell 004AEBDC. The actual fastcall interface receives the
reference owner in ECX and the shot in EDX; the owner argument is ignored
in favor of the live global reference. Convert the indexed emitter's
quantized X/Y by 1/128, set Z to zero, and assign the shot position even
if state is already two. In state two return zero without further work.

Other states set sound buffer 21's pan from the reference world X
multiplied by 1000/192, ignoring its COM result. Increase shot height
by 28 while it is ordered less than 448; the last increment may exceed
448. For state one, a negative shot timer, emitter index minus one
greater than or equal to the reference's active count, a retained host
animation, or a missing secondary master ends the beam. Capture the
primary animation ID, set state two, notify the primary and auxiliary
animations in order with event one, then reload the descriptor and
global reference to clear the beam flag. Queue sound 21 for stopping.
If not hit, still in state one, and signaled equals one, notify the
primary animation with event three and clear signaled. Return zero.

## Verification

The first direct-call cold graph gave 326/331 bytes but incorrectly
specialized the callback receiver to ESI. Installing the actual function
pointer in the descriptor context restored EDX input in the next cold
graph, 332/331. Both complete extents reject strict comparison. Explicit
index capture and primary animation ID capture were tested; the selected
source retains the latter and the native event order. The final selected
cold compile timed out after producing the five object inputs, before
linking. Resuming the link of those objects gives a complete 332-byte
diagnostic PE/MAP/PDB owner with all 16 native linked roles and 13 at
their exact offsets. The first 97 normalized bytes agree; the remaining
schedule includes the reload/register differences around event and beam
flag writes. No final cold receipt or exact credit is claimed.

The real-CRT fixture runs the actual notify-only event, VM lookup and
sound queue providers. It checks all four termination gates, ordinary
active updates, hit/signaled checks, other states, state-two position
following, unclamped last height increment, pan sign and ignored COM
result, event/flag/stop ordering, and no duplicate release event.
The DirectSound SetPan method is an observation boundary. The unrelated
interpreter entry asserts if invoked. This is not original-game runtime
equivalence evidence.
