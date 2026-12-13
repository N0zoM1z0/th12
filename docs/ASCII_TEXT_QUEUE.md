# ASCII text queue and variadic formatter

The active callback prerequisite is4014F0/207 ->4015C0/80, consumed by the actual
41B5F0 actor update callback. The complete queue and formatter are maintained
as natural `AsciiSceneView` members in `AsciiTextQueue.cpp`. They reuse the
existing actual AsciiInf/TaskInf lifetime owner; this package does not construct
a second scene or own its draw/update callbacks.

## Physical queue and ordering

Ascii+97C contains320 slots of138h bytes. The last slot ends immediately before
count+18F7C, which precedes the already maintained scene options at18F80. Each
record has a256-byte text array, raw positionXYZ at100, color10C, scales110/114,
a preserved118 word and the copied options at11C..134. Static layout assertions
bind the independent field view to the existing lifetime extent.

The queue reads signed count and rejects only count>=320. It increments count
before copying the unbounded NUL-terminated byte string. Negative count and
oversized text are not normalized or newly checked. It then copies the raw
position, color, scales and current options; request+118 and the scene's18F90
word are not copied. The source adds no truncation, format filtering or fallback.

The formatter owns the observed256-byte stack buffer, invokes real VC9
`vsprintf`, then calls the actual queue member. Format/varargs are supplied by
the caller; this is not a text-literal adapter. Formatting runs even when the
queue will reject its result, and formatter side effects can change the live
count/options before the queue reads them. The direct native queue callers are
4015F6,4016F9 and401756; the formatter has47 raw direct call sites, including
41B6EE in the selected callback. The other consumers remain their own owners.

## Boundary and origin review

Both existing reviewed full extents and indeterminate origins are retained.
Complete raw textE8/E9 scanning finds no exterior interior destination. The
unaligned whole-file windows at4A9795..4A9855, including the apparent4015C0
literal, lie inside24-byte numerical triples: their first doubles range5.25
through5.5 in1/32 steps. They do not establish function pointers or interior
entries. Their original data provenance is a separate obligation.

## Complete comparison

The first normal compile produced217/207 and99/80. A genuine independent-input
formatter/queue caller context recovers the native private receiver/position/text
register roles without annotations or fake signatures. The first explicit
byte-copy loop produced207 bytes with25 differing positions: its two increments
and register choices differ from the native single advancing source pointer.
The directed natural `strcpy` intrinsic hypothesis reproduces the complete
native207-byte owner. A fresh selected cold replay accepts every byte with
zero differences and no linked fields. The actual formatter caller preserves
ECX owner, EAX text and EBX position naturally.

The same cold context reproduces the complete80-byte formatter, native ESI
owner/EBX position/stack format/varargs andRET. All four exhaustive linked
fields bind the real cookie, canonical CRT_vsprintf46CAD8, actual queue4014F0
and compiler cookie-check46C932; full replay has zero differences. Both public
primary contributions have PE/MAP/PDB ownership and valid cold receipts. Only
these complete selected owners enter the existing exact ledger. Source presence,
equal sizes and the discarded loop draft received no exact credit.

## Actual-provider examples

`scripts/test-ascii-text-queue.py` links both actual members and the real VC9
CRT into a PE32/i386 executable, using synthetic physical input storage. It
never runs a scene constructor, substitutes an owned function, or uses address
anchors/game files. Examples check raw signed-zero/NaN position bits, Shift-JIS
bytes/whitespace, option stamping, preserved118/text tail/outer guards, mixed
varargs, empty text, the final255-byte string, full-capacity rejection and
format-before-count/option/capacity behavior. `%n` ordering cases explicitly
enable the real CRT count-format option; the initial default-disabled attempt
was rejected by VC9's invalid-parameter path and is not gameplay evidence.

These bounded source protocols do not establish original/reconstructed runtime,
full Ascii startup/draw integration or the complete actor-cycle gate. The
437A80 prerequisite and all eight callbacks now have source;41B5F0 also passes
bounded actual queue/score examples but remains nonexact. Continue the current
[callback frontiers](ACTOR_INSTRUCTION_HOOKS.md) in
[dispatcher dependency order](ACTOR_DISPATCHER.md).

```bash
scripts/repo-python scripts/build-match-unit.py --unit queue-ascii-text --unit format-ascii-text
scripts/repo-python scripts/compare-linked-function.py --unit queue-ascii-text
scripts/repo-python scripts/compare-linked-function.py --unit format-ascii-text
scripts/repo-python scripts/test-ascii-text-queue.py
```

## Small-font formatter401720

QueueSmallTextFormat401720/103 is now complete exact ordinary source in the
separate `AsciiSmallText.cpp` TU. It performs the same256-byte real-vsprintf
formatting and actual QueueText call, then unconditionally writes font1 to
`requests[count-1]`. The native address expression uses count*138h+964h;
97Ch-138h+120h explains this field without a second queue layout. Count is
freshly loaded after QueueText. This is a post-enqueue record stamp, not a scene
option change. A full queue still formats and overwrites the last existing
record's font even though QueueText rejects the new text. No capacity guard,
truncation or invalid-count repair was added.

The native owner has23 instructions/103 code bytes,12 preceding and9 following
INT3 bytes, no internal gaps and a terminal RET. Existing reviewed boundaries
and indeterminate origin remain. Complete full-file raw E8/E9 review finds23
entry references (including nine viewer draw sites), no exterior interior
relative destination. Three unaligned absolute interior candidates at file
A8945/A895D/A8975 lie five bytes into24-byte numerical triples whose leading
doubles are5.8125/5.84375/5.875; they are not established pointers or entrypoints.
Native operand review accounts for cookie DIR32 and three direct REL32 fields:
vsprintf46CAD8, actual queue4014F0 and cookie-check46C932.

The first selected cold producer reproduces the complete103-byte primary
PE/MAP/PDB owner with all4 fields and zero differences. The actual same-image
queue207/all0 and ordinary formatter80/all4 also agree; no duplicate credit is
added for these support observations. Its independent caller root retains
both original queue contexts. Only the new member declaration touches the
existing lifetime header; old primary/header cohorts are not cold-replayed for
this declaration-only extension. The original production partition remains open.

The passing three-source real-CRT driver checks mixed varargs, empty text, raw
position bits, preserved record bytes, final255-byte input, formatting-induced
count/option changes and full-capacity last-slot stamping. It uses actual queue
and formatter source with synthetic storage and no function replacements.
The `%n` cases explicitly enable the real CRT option. These bounded source
protocols remain separate from original-game runtime and invalid-input behavior.

```bash
scripts/repo-python scripts/build-match-unit.py --unit format-small-ascii-text
scripts/repo-python scripts/compare-linked-function.py --unit format-small-ascii-text
scripts/repo-python scripts/test-ascii-small-text.py
```

The script viewer Draw40F350/768 now has complete source and its callback40F660/10
is exact with the actual EDI receiver context. The drawing owner retains its
strictly rejected scheduling frontier; see [drawing contracts](SCRIPT_VIEWER_DRAWING.md).
No private-ABI annotation is justified by this dependency's exact result alone.

## Queue compaction cursors

`AdvanceAsciiTextQueue` (004022A0) decrements each record's +12C word with
unsigned wrapping arithmetic and retains the record if the resulting signed
value is nonnegative. The selected independent record, destination and
lifetime cursors recover the native EBP owner, ESI retained count, EAX index,
EBX input and EDI output. The cold owner is 125/native124 bytes; the former
indexed loop was 100 bytes. Exact-size rejection remains. The new real-CRT
fixture checks stable compaction, signed minimum wrap, raw float payloads,
stale records and zero/negative counts. It passes. No exact credit.
