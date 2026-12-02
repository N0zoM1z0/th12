# Replay auxiliary callback and FPS presentation

Startup43AE80 registers an auxiliary update and a draw callback in both active
replay modes. Their entries were missing from the maintained candidate inventory.
They now have independent boundary/origin rows, ordinary source, explicit native
bindings and complete cold exact comparisons. The underlying draw owner was
already boundary-reviewed; its source and exact acceptance are new.

| Native extent | Instructions / code bytes | Primary PE/MAP/PDB owner | Fields | Differences |
| --- | --- | --- | --- | --- |
|43C530..43C56A auxiliary update |18 /59 |59 |2 |0 |
|43C570..43C589 draw callback |8 /26 |26 |2 |0 |
|43BB20..43BBDB FPS drawing |49 /188 |188 |9 |0 |

## Boundaries and origin

Target-attested, read-only explicit spans and independent canonical recursive
CFGs cover every callback byte with no alignment or external interior entry.
Eight/five preceding and five/six following INT3 bytes separate the callbacks.
The startup instructions43B12F/43B3AC publish the auxiliary entry through fields
43B132/43B3AF;43B187/43B404 publish the draw entry through43B18A/43B407.
Full-PE pointer/interior and fixed REL32 scans find only those four entry fields.
Bounded canonical decoding of25 neighboring functions/1756 instructions finds
no external interior control. The draw owner has11 preceding/four following
INT3 bytes and one incoming tail jump at43C585, with no external interior entry.
The Ghidra project and mapped bytes are unchanged.

Registration, boundaries and exact codegen do not establish original authorship,
nominal class names or production TU partition. Both new origins remain
indeterminate. The existing full replay allocation remains2E0h; the independent
presentation projection names only mode10, unsigned FPS byte1CC and signed
frameCounter1D0. It does not create a second storage owner.

## Auxiliary update and draw gate

The auxiliary callback receives the actual context in ECX and returns1 for a
null runtime session, runtime flags60 bit2, replay mode other than1, or current
input without200h. Otherwise it returns6 when signed frameCounter%6 is nonzero,
and1 for zero remainder. The [update-chain dispatcher](CHAIN_EXECUTION.md)
interprets6 as restart from the update head with count reset; no input or replay
field is updated by this callback itself. Negative frames and both signed extrema preserve
signed remainder semantics. Pressed/repeat200 alone does not qualify.

The draw callback returns1 when a nonnull runtime session has flags60 bit2.
Every other path tail-jumps to the actual DrawFps owner with the original ECX
context. DrawFps independently returns1 for a null session or non-playback mode;
it does not itself test runtime flag4. Keep that callback gate separate from
the direct drawing method.

## FPS formatting and color lifetime

The mode0 exit is explicit before mode1 handling. Playback builds position
383.0f/450.0f/0.0f, converts the unsigned FPS byte to floating point and compares
against double30.0 then50.0. Colors are FF5050FF below30, FFA0A0FF below50 and
FFFFFFFF otherwise. Integer comparisons would preserve these bounded byte
results but would not recover this native codegen.

The captured g_AsciiScene receives the color at18F80, then actual QueueTextFormat
4015C0 formats a fresh FPS byte with the source-owned `%3d` string. There is no
FPS suffix. After formatting, the method reloads g_AsciiScene and resets the
current receiver's color to white. A formatter that replaces the global leaves
the captured receiver colored and resets the replacement. A thrown exception
skips that reset. The queue's own320-request capacity remains in its actual
provider; presentation still performs its color reset when the queue is full.

## Producer controls and verification

All three scopes share one three-TU producer: ReplayPresentation, actual
AsciiTextQueue and a context probe. The probe publishes each callback through
actual ChainElement::SetCallback, stores context and invokes the stored callback.
This has a real callback-address consumer, matching the native registration
contract. A direct-only probe let LTCG substitute a private EAX auxiliary input;
that control emitted65 bytes/all2 fields with59 differing/extra bytes. The early
source also gave the remainder result a separate conditional-return block.
The maintained source expresses the complete shared predicate and publishes
the callback address. Its complete59-byte owner and both fields replay zero.

An initial switch that merged mode0 with its empty default emitted180 bytes/
all9 fields for drawing, retaining163 differing/missing bytes. Preserving the
native explicit mode0 exit before mode1 restores the full188-byte extent and
every byte. No padding, fake ABI input, target byte payload or manufactured
callee result was introduced. The final26-byte draw callback also replays zero
against the actual draw method; the primary graph binds its actual formatter.

The bounded real-CRT runner passes all39 cases in a two-TU formatter observation
fixture covering global replacement and throwing prefixes, and all38 cases in
a three-TU context linking actual AsciiTextQueue to validate text, position, color, complete queue
writes and capacity319/320. Both compare full replay2E0h, runtime78h, input and
both ASCII storages, including untouched bytes. They also cover null/flag/mode/
current-input gates, signed frame examples and FPS threshold boundaries.
These are source-semantic examples, separate from original-game runtime and
whole-product closure; the diagnostic anchor image is never executed.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-replay-fps
scripts/repo-python scripts/compare-linked-function.py --unit replay-auxiliary-update-callback
scripts/repo-python scripts/compare-linked-function.py --unit replay-fps-draw-callback
scripts/repo-python scripts/compare-linked-function.py --unit draw-replay-fps
scripts/repo-python scripts/test-replay-presentation.py
```

Build the shared producer once and compare its three complete owners. Do not
replay unrelated historical ASCII or replay cohorts. Next implement the complete
[startup owner](REPLAY_STARTUP_REVIEW.md), using these real callbacks and the
[settings/value dependencies](REPLAY_STARTUP_DEPENDENCIES.md).
