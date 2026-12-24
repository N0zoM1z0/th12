# Complete secondary script interpreter source

[Installed SCPT execution](SCRIPT_EXECUTION.md) connects this interpreter to
actual resource acquisition, program installation and base manager defaults.
It complements the focused virtual-service fixtures below; actor overrides
remain separate. Historical producer results below retain their named contexts.

The full TH12 interpreter now has maintained natural C++ source, adapted from
TH11 after independent complete target review. It connects actual frame entry,
thread creation, scheduling, typed stack operations, references and program
lookup. Actor-specific virtual instruction/global services remain outside this
generic execution owner.

| TH12 entry | Owner | Native bytes | Cold status |
| --- | --- | ---: | --- |
| 00467170 | RunSecondaryScript | 7,194 | 7,174-byte frontier; all 198 linked roles |
| 00468D90 | UpdateSecondaryScripts | 142 | Exact in the actor-state caller graph |
| 00406680 | SecondaryScriptSine | 31 | Exact normal COFF |
| 00406170 | SecondaryScriptCosine | 31 | Exact normal COFF |
| 00408860 | SecondaryScriptSquareRoot | 31 | Exact normal COFF |
| 004088C0 | SecondaryScriptAtan2 | 34 | Exact normal COFF |
| 00469200 | SecondaryScriptAngleDifference | 101 | Exact normal COFF |
| 00469270 | SecondaryScriptPolarPair::SetPolar | 30 | Exact (inline-asm FSINCOS) |

Frame entry has a complete 614-byte candidate but differing field offsets.
Thread start and the historical one-byte trace owner are exact in their
selected primary graphs. The scheduler-root probe still emits 158 bytes.
The separate canonical
recipe uses the [native actor-state caller](SCRIPT_CALLS.md#scheduler-caller-context)
and cold-replays all 142 scheduler bytes and three linked fields.

## Full extent and dispatch ownership

The initial inventory covered only 6,855 bytes ending at 00468C36. Independent
review establishes a full **7,194-byte** owner through 00468D89: 6,855 code bytes,
one NOP, a 62-entry/248-byte absolute jump table at 00468C38 and a 90-byte selector
map at 00468D30. Six CC bytes separate the next function at 00468D90.

All 1,812 decoded code instructions are reachable from the entry and guarded
dispatch targets; there are two RET4 sites. The unsigned opcode guard is 89.
Every table destination is a real instruction boundary. All 62 initially
external references into the code are entries in that same table. Every table
slot and selector byte was checked for incoming references: only the dispatch
references the table/map starts. The analyzer database is unchanged.

All 61 explicit native opcode IDs are present in source, including TH12's new
opcode 89. Unknown opcodes use the actual manager virtual slot. The canonical
manifest includes all 198 native linked fields, including fixed local table/map
destinations. Table data is not cropped, masked away or emitted as copied bytes.
R04 B's operand audit added the previously omitted selector-map field at native
+82 to both frontier manifests. The earlier 197-field claim was incomplete;
source/producer contracts and accepted entries are unchanged.
The candidate's 90 selector bytes agree, but its full extent still differs.
The function-boundary ledger is repaired; the candidate count is unchanged.

## Target-specific semantics

The interpreter processes instructions whose signed integer time is at most
the VM's float time, subject to difficulty-mask intersection. Skipped instructions
still advance by their stored byte length. Jumps and calls suppress ordinary
advance. A normal time gate adds delta; a terminating instruction returns -1.
A virtual ExecuteInstruction result of -1 yields zero without advancing the
instruction or adding delta.

Return opcode 10 restores instruction, time and then the extra saved stack-top
word documented in [SCRIPT_CALLS.md](SCRIPT_CALLS.md). Omitting that last word
would break the TH12 call protocol. Actual bytecode examples now enter a child,
read its transferred parameter, return to its parent and preserve the old top.

The math arms differ from the borrowed implementation. Opcode 86 retains
double component intermediates for squared distance. Opcode 87 reserves argument
zero for its destination and reads start X/Y at 1/2 and end X/Y at 3/4 in the
observed order before atan2. Opcode 89 reads current at 1, target at 2 and stores
the one-turn signed difference through destination zero.

Opcode 85 deliberately negates the converted **32-bit word**, not the numeric
float sign. Native NEG on float 1.0's bits therefore produces float -4.0. Source
and tests retain that behavior instead of substituting arithmetic float negation.
Typed underflow behavior, signed division/remainder, wrapping integer arithmetic,
post-decrement's old-value result and assignment-before-tag-conversion are also
retained. This does not claim malformed-bytecode safety.

Trace opcode 30 retains allocation, format scanning, caller reference evaluation,
integer/real conversion, variadic calls and cleanup even though the target trace
callee is RET-only. No output behavior is invented.

## Math owners and codegen context

The sine, cosine, square-root and atan2 wrappers preserve their native aligned
float return locals. The signed-angle helper is a distinct physical owner from
the already recovered motion copy at 00465280. Its three double constants replay
independently. The polar member 00469270 is exact as the shared inline-asm FSINCOS primitive.

The four CRT identities were cross-checked against symbol-bearing code sections
from the pinned VC9 libcmt archive: _sin_, _cos_, _sqrt_ and _87ctriga_ objects.
All nonrelocated section bytes agree at the observed symbol offsets. This is
callee-identity evidence; no CRT function receives separate exact credit here.

Producer graphs use the complete maintained interpreter, frame/start/scheduler,
reference, lookup and typed-stack source. Real math and trace support TUs retain
their ordinary compiled boundaries. The root probe now calls only the scheduler,
following the native scheduler-to-execution-to-frame/start graph.

An earlier diagnostic that also exposed direct internal helper calls produced
a 7,266-byte interpreter and an exact 142-byte scheduler. Removing those extra
entry paths improves the interpreter to 7,202 bytes but changes register/frame
generation and leaves a 158-byte scheduler. The interpreter manifests retain the scheduler-root and resource graphs;
that earlier scheduler result receives no canonical credit. Only the later
actor-state recipe accepts the scheduler. No fake calling convention or
padding reconciles the contexts. The interpreter, frame entry and thread
start still fail strict whole-size guards. No Oracle implementation changed.

The interpreter receives EAX and retains the native fixed120h stack
allocation, but caches its VM in ESI rather than native EDI. The scheduler now
uses an aligned frame and a stack first-node flag instead of native's register
flag. Entry shape and near-equal sizes do not close these full-body differences.

### Outgoing math slots

Opcode 81 writes the magnitude to its outgoing float slot before reading
and normalizing the angle. Opcode 89 similarly places current in the
outgoing slot before reading target. Passing the actual reads in the
call expressions preserves this order on VC9 i386, instead of rounding
separate locals and copying them to outgoing slots. Do not assume this
argument-order dependency is portable. Opcode 86 reads two float
components before promoting them for the squared-distance computation;
VC9 now preserves the native X rounding, then squares X before Y, but
still folds Y's separate float home into its double store.

Both selected cold owners are 7,170/7,194 bytes, with all 62 destinations,
all 90 native selector bytes and 195/198 decoded linked fields. Opcode 81
is now 94/94, including the correct outgoing slot schedule, but its
registers and stack offsets still differ. Opcode 86 is 67/75 (previously
59/75). Opcode 89 has the native outgoing order but still jumps into
opcode 82's destination-write tail, as does 87. Missing roles are the
second `PushSecondaryValue` in 84 and two `SecondaryFloatDestination`
calls. Strict whole-owner comparison rejects both contexts. No partial
match is recorded. The 30-byte polar member passes its affected cold
exact replay. The CRT fixture pops distinct values for the two readers
in each of 81 and 89, verifies the computed result and confirms that both
tagged cells were consumed.

Expressing jumps and calls as direct `continue` edges instead of the
advance flag did not change the baseline extent or field roles. An
explicit two-path integer negation in 84 restored the second push but
substituted an inline x87 conversion for `__ftol2_sse` and grew the owner
to 7,250. Changing the push to a stack member did not change the caller
schedule. Volatile result cells did not restore the missing destinations;
they grew the owner and added push calls. These are diagnostic controls,
not retained code.

In the archive/resource graph, writing the ordinary advance explicitly after
opcode 87's result store alone did not change its fused destination tail.
Doing so in 87 and 89 recovered the destination call in 89, but duplicated the
instruction advance that native branches to. This retained-object control was
7,202/7,194 with 196/198 fields and an unchanged selector map. Neither variant
was selected.

### Keep the angle result cells independent

Opcodes 87 and 89 now use their own `SecondaryValue` result cells, then resolve
and write the float destination. This retains the native read and outgoing-slot
order and stops VC9 from folding both stores into opcode 82. The candidate
again has independent destination calls and x87 result stores, each followed
by the common instruction advance. A shared result cell merged the 89 tail
again; reusing the 87 result storage for an input double retained the calls
but grew the stack and the opcode interval.

The independent-result checkpoint was 7,222/7,194 bytes with 197/198 linked
fields and the unchanged 90-byte selector map. Opcodes 87 and 89 are 120/114
and 64/58, respectively. Their new result homes are still high in the frame
rather than at native `ESP+0x10`, so their encodings differ. The VM pointer
is still ESI, not EDI. The remaining missing role is the second
`PushSecondaryValue` in 84. Strict comparison rejects the complete extent.
Reading the stack and tag directly in split negation controls restored that
push but substituted an inline x87 conversion for the native CRT call.
Neither that rewrite nor the 86 volatile rounding control is selected.

The typed-pop fixture now also verifies that 87 and 89 consume all their
referenced inputs in native order before resolving the global destination,
which is called once per opcode. Only the affected exact scheduler and
polar helper were cold-replayed; both passed with zero differences.

### Share the timed jump continuation

Opcodes 13 and 14 each pop and convert their own condition. A taken condition
enters opcode 12's time and target update, using the live instruction after
the pop. An untaken branch reaches the normal instruction advance. Previously
VC9 placed a duplicate update in 14 and let 13 jump into that copy while
12 used its own instruction register. The explicit source continuation
restores the native interval sizes: 12/13/14 are **21/78/79 bytes**.

The retained result homes from 87/89 still differ, but the whole interpreter now
has the native **7,194-byte** extent in both comparison graphs. The table and
selector map start at their native relative offsets and all selector bytes
agree. Only 197 of 198 fields are present: opcode 84's second push is still
absent, and the exhaustive comparator rejects the linkage set. The fixed stack
allocation is `0x128/0x120`. All 32 native push calls supply typed tags in DL
(23 integer, nine float). Routing raw pushes through the same source helper
inlines the zero-tag calls but leaves both the 69-byte specialized provider
and the missing interpreter call unchanged. The VC9/CRT conditional-jump cases distinguish a
taken relative target from the ordinary next instruction on both opcodes,
using float-tagged conditions converted to integer before testing.

Opcode 84's native float-tag path converts through `__ftol2_sse`, negates
that integer, and pushes from the same four-byte cell as the integer-tag
path. The two paths have separate push calls, both passing the tag in DL.
Volatile capture of either the float input or the converted integer restores
both calls and the CRT role, but duplicates five unrelated push sites and
moves the entire resource-context frame from `0x128` to `0x1A8`. Both
controls give 7,526 bytes and 203 field roles, including all 198 native
roles; opcode 84 is 115/107. A size-optimized split instead requests
`__ftol2`, not `__ftol2_sse`. Those controls are not selected.

### Keep opcode 84's typed conversion and both pushes

Read the value word and its tag once. In the float-tag path, truncate to a
signed integer before negating. Widen that integer for the negation, then
narrow the result to the stack word: this preserves the native `INT_MIN`
result without signed overflow. The integer-tag path negates the word
modulo 2^32. Keep the two outgoing pushes separate. Applying unsigned
word arithmetic directly to the float conversion was previously enough
for VC9 to replace the CRT conversion with an inline x87 sequence.

Both selected cold graphs are now **7,222/7,194** bytes. The audit resolves
all **198** field roles (134 calls and 64 absolute operands), and all 90
selector bytes agree. The field offsets are not exact.
Opcode 84 is **107/107** with `__ftol2_sse` and both real push calls. The
frame is still `0x128/0x120`, and the tag still goes on the stack rather
than in DL. The candidate tables moved by 28 bytes; the full owner is not
exact. The focused fixture exercises negative and positive typed inputs,
the `INT_MIN` result from both paths, and the untouched lower stack word.

A copied Y word in 86 restores the float spill but puts it high in the
frame (81/75 bytes and frame `0x130`). Sharing the rounded-Y/widened-X home
produces 73/75 with the same larger frame. Retain the selected calculation
until both the separate rounding and the frame match. Reusing the left
result cell in the float arithmetic arms leaves the large 53/57 intervals
and increases the total extent. Returning the second typed pop directly to
54/58 folds five other push sites; doing so for all five integer arithmetic
arms adds three push sites. Neither variant is selected.

### Pop directly into the live assignment destination

Opcodes 43 and 45 resolve the destination first and inline the ordinary
typed pop at `00467478` and `004674E5`. The value word is stored before the
live top is decremented for the tag. The conversion then reads that same
destination as float (43) or integer (45), without reinterpreting a rounded
x87 copy. If the destination aliases the stack top or the tag byte, the
tag operation sees the preceding store. A real-CRT fixture exercises both
aliases, the unconverted NaN word, and the rounded integer-to-float word.

Both cold interpreter graphs now have the direct destination `FLD`/`FILD`,
43/45 intervals of 76/76 and 82/82 bytes, and all 198 native field roles.
The overall extent rises from 7,222 to 7,234 (native 7,194), but summed
absolute case-interval deviation drops from 138 to 80 bytes, including
smaller errors in 54/56/58 and exact-length 59/70 paths. The `0x128/0x120`
frame and the VM/push register differences remain. Strict comparison still
rejects the complete owner; matched interval lengths grant no exact credit.
The two affected exact units (polar pair and actor-context scheduler) both
pass strict cold replay.

The native push has 32 direct inbound calls, all in this interpreter, and
no absolute reference. Reordering the real type/value parameters in a
diagnostic did not give DL; two orders instead merged one of the 32 calls.
The independent push probe has the native parameter placement, but does not
establish the reconstructed caller ABI.

### Trace and frame controls after the live pop

Capturing the instruction once per trace argument and selecting the literal or
resolved value before forming the outgoing argument gives 7,178/7,194 bytes,
the native `0x120` frame, all 198 field roles, and a 509/506-byte trace region.
Shorter typed arithmetic intervals raise the full deviation to 109, so do not
select on frame size alone. Combining this with in-place subtract/divide
outputs recovers 57's 144-byte interval and brings deviation to 87; 53 still
has a high right-operand slot. The receiver and push tag registers still differ.

The word-copy distance control on the same trace graph gives the complete
**7,194-byte** extent, both native table offsets, and all 198 decoded roles.
The comparator still rejects the field offsets; the frame is again `0x128`
and interval deviation rises to 135. Opcode 86 is 73/75, but its second
operand still goes directly into a double home. Neither control is selected.

## Actual-source execution

```bash
scripts/repo-python scripts/test-script-interpreter.py
```

This driver uses the real maintained RunSecondaryScript and scheduler, not the
separate scheduler-contract fixture in the earlier call tests. It links the real
VC9 i386 CRT and runs in TH12's runtime prefix. The diagnostic address-anchor
comparison images are never executed.

Bounded bytecode examples cover integer/float arithmetic and conversions,
comparisons including NaN, bitwise/logical operations, native word negation,
local/global assignments, math/vector/angle arms, jumps, time gating, difficulty
skips, virtual yield and trace evaluation. A real child call transfers a parameter
and restores the three-word return metadata. Real thread instructions exercise
creation, ID lookup, control and stop; real scheduling defers a newly created
thread until the next update and then reclaims its completed VM/node.

The test manager supplies explicit virtual service fixtures, and program loader
overrides abort if invoked. No game files or original actor virtual bodies are
substituted. Original-game runtime/exception-path equivalence, exact full
interpreter codegen, complete actor services and portability remain open.

### Preserve the subtract and divide operand slots

In the native 53/57 arms the float arithmetic result overwrites the
rounded left operand before that same word is pushed. Express both
updates directly rather than constructing a separate outgoing value.
With this spelling the selected scheduler cold graph retains
**7,234/7,194** bytes, all 198 linked roles and the complete matching
90-byte selector map. Summed destination-interval deviation improves
from 80 to 56 bytes, recovering the native lengths of 1, 57 and 64;
the 53 interval remains 156/144, and trace grows by two bytes. The
128h frame and private tag/VM register issues remain. This is not
a complete byte match; the strict extent guard still rejects.

A volatile distance Y capture enlarged the interpreter to 7,558
and introduced five extra pushes, so it was discarded. Capturing
the trace instruction pointer alone did not improve the selected
result. The resource-context graph has not been rebuilt for this
checkpoint. The affected real CRT interpreter fixture passes with
nine additional mixed-tag subtraction/division examples, including
single-precision rounding, preserved lower stack words, float result
tags and a negative-zero division result.

### Recover the native frame with in-place float operand reuse

The 53 and 57 arms both pop the right operand, pop the left operand,
update the latter in place, and push its float word. Keep their left
result slots scoped independently and reuse an incoming right-operand
temporary in the interpreter. The trace arm captures the instruction
for the format length/tag read and combines the variable tag offset
before adding the fixed header/length-word displacement.

The fresh selected scheduler cold graph produces **7,202/7,194**
bytes (previous 7,234), with the native **0x120** frame (previous
0x128), all 198 native field roles, and all 90 selector bytes.
The subtract and divide intervals both have their native 144-byte
lengths; the trace interval is 514/506 (previous 521/506).
This is a frame/extent recovery, not a uniformly better interval
layout: the summed destination-interval deviation rises from 56
to 74, principally because 59, 64 and 70 change their temporary
placements. The strict complete-extent guard still rejects.

The comparison controls included sharing both operand slots,
sharing the right operand in all float operations, adding opcode 64
to the shared slot, and using the tagged word projection for the
distance arguments. The opcode-64 control reached 7,194/7,194 and
the native frame but raised interval deviation to 90; the all-float
and distance controls raised it to 194 and 150. They are not selected.
The chosen source removes the unused template subtraction/division
arms rather than maintaining duplicate implementations. The private
VM and push-tag placement remain open. The resource-context graph
has not been rebuilt for this checkpoint.

The full real VC9 CRT interpreter fixture passes, including new
consecutive mixed-tag subtract/divide operations and a packed trace
with four typed references, both global reference types, stack
pops, escaped percent, and preserved lower stack word. These examples
verify the source protocols, not original-game runtime equivalence.

### Recover both single-precision coordinate captures in opcode 86

The native squared-distance arm reads X and then Y, stores each return
through a 32-bit floating home, widens both rounded coordinates, resolves
the destination, and sums the double-precision squares. The previous
spelling allowed VC9 to store Y directly to a double home. Reusing the
interpreter's existing float operand home for Y restores both single-word
captures and the native **75-byte** destination interval (previous 67).
The cold scheduler graph is **7,218/7,194**, retains the native 120h frame,
all 198 linked roles and all 90 selector bytes, and preserves the two
144-byte subtract/divide intervals. Total interval deviation is 72
(previous 74); the overall extent is farther from native and the trace
interval grows. The strict comparator rejects the complete extent. This
is a local capture/precision recovery, not an exact interpreter.

Controls with separate union coordinates, a coordinate pair, and shared
angle result homes were compared. The first two increase overall interval
deviation; shared angle homes recover individual interval lengths but
lose the native frame or merge distinct destination calls. Explicit
comparison branches also merge native push sites. None is selected.

Three additional real-CRT source cases pass: mixed tagged stack operands
with a double-precision square/sum boundary, a global input aliased to
the output with a second stack operand, and signed-zero coordinates.
The scheduler graph was cold rebuilt after the initial build timed out;
the resource graph was not rerun. Original-game equivalence remains open.

### Capture the original post-decrement word and live trace operands

Opcode 78 stores the original integer before resolving its destination,
updates a separate working value, and pushes the original typed word.
Keeping both natural locals restores the native decrement and 44-byte
interval (previous 46). For each trace argument capture the live
instruction once and select the resolved or literal typed operand before
converting it for the output format. A reference callback can change the
next argument, so do not retain the instruction snapshot across arguments.

The selected cold scheduler graph is **7,198/7,194** bytes (previous
7,218), with the native 120h frame, all 198 linked roles and the complete
90-byte selector map. Summed interval deviation is 65 (previous 72);
opcodes 53, 57, 78 and 86 have native interval lengths. The trace region
grows to 522/506 and the shared jump interval shrinks; this is not a
uniformly better layout or an exact interpreter. The strict whole-owner
extent comparison rejects. Separate original-value capture, union capture,
typed trace selection and integer pop-return controls were compared; the
combined original-value and typed selection is retained.

The real VC9 CRT fixture passes new post-decrement examples with a
mutating global destination callback, signed wraparound and a preserved
lower stack cell, plus a trace reference callback which changes the next
argument's type and reference mask. The selected scheduler was cold
rebuilt; the resource graph and original-game behavior remain open.

### Preserve the dynamic typed-stack calling context

The previous scheduler-only LTCG graph specialized PushSecondaryValue to
its two constant type tags and passed each tag on the stack. The original
interpreter instead uses EAX for its stack, DL for the tag and one stacked
value pointer; the independent generic push recipe retains that contract.
Add the existing secondary-stack-values-context producer to the actual
scheduler graph. It exercises the genuine variable-tag stack API, without
changing any source declaration, adding fake parameters or forcing a
register. The selected cold interpreter now passes DL at **all 32** push
sites (23 integer, nine float), versus none in the scheduler-only graph.
The push body is 70/71 bytes and uses native RET4 rather than RET8; its
remaining indexed-store encoding still prevents exact acceptance. The
interpreter retains 7,198/7,194 bytes, the 120h frame, all 198 linked roles,
the complete 90-byte selector and interval deviation 65. Strict complete
extent comparison still rejects. No exact credit is assigned.

The independent real CRT stack fixture additionally verifies reading a
source word aliased to the just-written tag and reading the live top after
tag advancement; both examples pass. The previous interpreter fixture is
unchanged. The historical resource graph is not rebuilt.

### Consume converted left operands before publishing arithmetic results

The native integer multiply, divide and remainder arms (54, 56, 58)
first pop the right operand using the existing tagged conversion. The
second pop stores the raw left word, consumes its tag and, if float,
uses the signed CRT conversion return directly in the arithmetic. It
does not write the converted integer back to the left cell until the
actual arithmetic result is ready to push. Preserve this data flow
with a natural inline value-returning pop, keeping the same first
underflow test, tag semantics and original word home. Other arithmetic
and predicate arms retain their own reviewed pop behavior. No malformed
stack behavior is asserted beyond the native initial guard.

The selected retained-provider diagnostic is **7,190/7,194** bytes
(previous 7,198), all 198 linked roles, 90 selector bytes and native
120h frame. All three integer result intervals now match the native
lengths 141/153/141 respectively, versus 143/155/143 before. The
complete interval deviation falls from 65 to 57. The trace interval
also shrinks one byte and the termination interval matches its native
length. Register choices and stack homes still differ; the four-byte
whole-function extent gap is not exact credit. Extending the same
helper to all arithmetic gives deviation 65, and early-return special
arms give 59, so neither control is selected.

The full real VC9 CRT interpreter fixture passes with 25 new cases:
three operations, all four integer/float tag combinations, both signs
of the left operand, and wrapped multiplication at INT_MIN. Each case
checks the result tag, lower stack word and final cursor. A fresh
selected cold build remains necessary.

The selected cold run-secondary-script producer now reproduces the
7,190-byte extent, 198 linked roles, 90 selector bytes and interval
deviation 57. Receipt provenance verifies. All 32 typed push sites
retain the native DL tag contract (23 integer and nine float). Strict
complete-extent comparison rejects the four-byte size gap. The separate
resource graph is unchanged and was not cold rebuilt; no exact credit.

### Recover the live trace argument array base

Each numeric trace argument samples the current instruction and its signed
format length independently. Keep the byte-tag offset separate from the
base of the word array, then use the advancing word index to retrieve
the literal or reference operand. A callback may replace the current
instruction entirely; only the format scan cursor remains associated
with the original format string. The source does not retain the sampled
argument array across callbacks.

The retained-provider diagnostic yields **7,174/7,194** bytes, native
120h frame, all 198 linked roles and 90 selector bytes. The trace interval
improves from 521/506 to 504/506, and summed interval deviation from 57
to 45. The complete extent gap grows from four to twenty bytes; selection
is based on improved local intervals with the native frame and full
field roster, not just total length. The common union capture reaches
deviation 34 but enlarges the aligned local frame to 128h. Explicit
angle coordinate captures do not improve the selected layout, and
scalar-result alternatives merge native destination roles. They are not
selected. Strict complete-extent comparison remains open.

The full real VC9 CRT fixture passes four additional trace examples
where the first reference callback replaces the instruction and its
format length (12, 16, 20, 24). The remaining original format scan uses
the live replacement's type, mask and value word and advances the live
instruction after tracing. The guard stack word remains unchanged.
Fresh cold verification is pending; no exact credit.

The selected cold run-secondary-script producer reproduces the
7,174-byte extent, all 198 roles, 90 selector bytes, native 120h
frame and interval deviation 45. Receipt provenance verifies. All
32 typed push sites retain the native DL tag contract (23 integer,
nine float). Strict complete-extent comparison rejects the twenty-byte
size gap; no exact credit. The independent resource graph is unchanged
and was not rebuilt.

### Restore the VM receiver through the actual frame provider

The frame transfer's separate tag/word cursor and live lookup-owner
recovery change the natural LTCG register assignment in the actual
scheduler/dynamic-stack graph. The large interpreter now captures
its incoming EAX VM in EDI rather than ESI, with the original
four-register-save 120h prologue. The native instruction cursor and
individual operand homes are still open. Full extent remains
7,174/7,194, all 198 linked roles and 90 selector bytes, interval
deviation 45. Frame and thread providers improve to 618/614 and
146/147; see [frame recovery](SCRIPT_CALLS.md#separate-byte-tag-and-word-cursors-and-recapture-the-lookup-owner).
No cold receipt or exact credit is claimed for this diagnostic.

The selected cold interpreter build reproduces the native EDI
receiver and entry saves, 7,174/7,194-byte extent, 120h frame, all
198 roles, 90 selector bytes and interval deviation 45. All 32
typed push calls retain their DL tag ABI. Receipt provenance verifies;
strict complete-extent comparison still rejects the twenty-byte gap.
The two directly affected exact polar and actor-scheduler recipes
pass cold regression. No exact interpreter credit is assigned.

### Recover the actual stacked frame skip

The frame provider's per-index reference-bit test and common integer
output restore its 10h local frame and native stacked skip ABI. Opcode
11 now has its native 21-byte interval with the skip pushed and the VM
passed in EAX/EDI. The retained-provider scheduler graph retains
7,174/7,194 bytes, the 120h frame, EDI VM receiver, all 198 roles and
90 selector bytes; interval deviation is 43 (prior 45). The independent
thread-start primary owner passes cold 147/147 exact with all three
fields. See [the frame and thread recovery](SCRIPT_CALLS.md#recover-the-stacked-skip-and-common-integer-publication).
No exact interpreter credit is claimed.

The selected interpreter cold build confirms 7,174/7,194 bytes, native
120h local frame and EDI VM receiver, all 198 linked roles, 90 selector
bytes and all 32 native DL tag sites. Opcode 11 is 21/21 and trace
505/506; complete interval deviation is 43. Receipt provenance verifies;
strict complete-extent comparison still rejects the unequal size. Both
directly affected exact polar and actor-scheduler units pass independent
cold regression. No exact interpreter credit is assigned.

### Recover the final guarded frame metadata publication

The actual frame provider now reaches its native 614-byte extent in a
fresh independent primary build; the last two linked offsets agree
and the first three do not. See [frame publication](SCRIPT_CALLS.md#capture-and-publish-the-final-guarded-frame-word).
The retained-provider scheduler diagnostic preserves 7,174/7,194,
198 roles, 90 selector bytes, 120h frame, EDI receiver and interval
deviation 43. The full real CRT fixture passes. This does not establish
a new cold interpreter result or exact frame/interpreter credit.

The selected cold interpreter confirms the complete 7,174-byte extent,
all 198 roles, 90 selector bytes, 120h frame and EDI receiver, interval
deviation 43 and all 32 native DL tags. Frame and thread providers
reproduce the independent cold lengths and field offsets above. The
receipt verifies; the strict interpreter extent guard rejects the
20-byte gap. All three affected exact thread, polar and actor-scheduler
primary recipes pass cold regression. No exact interpreter or frame
credit is assigned.

### Keep the trace tag and value indices in their native units

The trace tag uses a byte offset while the value array uses a signed
length divided by four plus the argument word index. Express the word
index before indexing the live instruction, rather than retaining an
intermediate pointer to the array base. The callback replacement fixture
now covers every length from 12 through 24, including each nonzero
remainder, and encodes the value at the truncated word offset.

The selected cold producer receipt verifies; the complete interpreter
remains 7,174/7,194 bytes, with all 198 linked roles, 90 selector bytes,
the 120h frame and EDI receiver. Interval deviation improves from 43 to
41. Strict extent comparison rejects the remaining twenty-byte gap.
Opcode 30 now occupies its native 506-byte interval (previous 505),
and opcode 1 its native 20-byte interval (previous 21). The full
real-CRT fixture including the thirteen replacement lengths passed after
retrying the initial timed-out build. Three directly affected exact
primary units passed independent cold replay: thread start 147/147,
polar pair 30/30 and actor scheduler 142/142. No exact interpreter
credit is assigned.

### Type the relative branch payload and exercise backward targets

The shared timed-jump arm (opcodes 12, 13 and 14) uses two consecutive
signed words: an instruction-relative byte displacement at +10h and a
new script time at +14h. Represent the payload with those named fields,
rather than performing pointer arithmetic with the unsigned raw-word
view. The target still publishes time before the relative destination,
and a taken conditional uses the same live instruction as opcode 12.
The negative displacement must point backwards within the instruction
stream, not represent a huge positive C++ array offset.

The affected retained-provider diagnostic retains the complete
7,174/7,194-byte owner, all 198 linked roles, 90 selector bytes, native
120h frame, EDI receiver and interval deviation 41. The compiler still
merges the final pointer-add/store with the ordinary advance tail, so
opcode 12 remains 16/21 bytes. Direct continue does not change this
layout. Reusing the arithmetic-right home in opcode 89 reduces its
interval but changes the frame to 118h and raises summed deviation to
97; using a scalar result in opcode 87 loses a destination call.
Neither experiment is selected.

The changed interpreter and test driver were recompiled against the
retained CRT fixture providers. The complete fixture passes nine new
backward-branch cases (12/13/14, negative/positive/large new time),
including float-tag conditional conversion, lower stack-word
preservation and binary32 rounding at 16777217. The first test version
compared an excess-precision computed expected value; the corrected
fixture compares the explicitly expected stored float values. No
uninterrupted cold interpreter receipt or new exact credit is claimed.

### Audit the five remaining dispatch interval gaps

The selected interpreter, cold-built with the updated
[frame transfer](SCRIPT_CALLS.md#guard-the-transfer-cursors-and-retain-the-checked-metadata-index),
reproduces **7,174/7,194** bytes, the EDI receiver and 120h frame, all 198
linked roles, and the complete 90-byte selector map. There are five differing
case-interval lengths. Outside the intervals the candidate is three bytes
shorter before the first case. The full diagnostic byte count stays at 6,687
unequal positions; the strict extent check rejects, not an exact match.

| Opcode | Candidate/native interval | Decoded difference |
| --- | ---: | --- |
| 12 | 16/21 | The timed path shares the ordinary advance's pointer add/store. |
| 59 | 159/171 | The left operand uses 7Ch instead of 80h, shortening four stack displacements. |
| 70 | 171/183 | The left operand uses 78h instead of 84h, shortening four stack displacements. |
| 87 | 120/114 | The result store/reload use 124h instead of 10h. |
| 89 | 64/58 | The result store/reload use 120h instead of 10h. |

For 59 and 70 the 12-byte gaps come from four stack accesses with
8-bit displacements where the native left operands use 32-bit
displacements. Their pop/convert and push sequence already agrees in
shape. Separating the right and left declarations and giving 59 its own
typed result cell does not move the left operands. Reusing the arithmetic
right home in 70 instead shortens the comparison to 159 bytes, shrinks
the frame to 118h, and increases whole-owner interval deviation to 119.
These retained-object controls do not replace the selected source.

Raw copying the timed destination or restructuring the recheck loop leaves
its shared add/store. A volatile cursor store breaks other intervals and
clones five pushes. Explicit comparison cells did not recover the 59/70
operand homes. Scalar angle results can fold a destination call; naming
the call inputs separately in 89 retains the calls but adds outgoing stack
copies that native does not have. No tested interpreter edit is selected.
Recover the physical lifetimes and independent stores, not only the owner
size.

The native angle results reuse the word at ESP+10h, which is also the
push-result home in opcode 59. Sharing that source cell across the angle
cases folds a destination call in VC9. Sharing it only with the angle
subtraction can reach 7,194 bytes and retain the 120h frame, but clones the
integer push in opcode 61. Splitting the angle cells or naming the equality
and inequality push continuation does not recover the native roster.
These controls are not exact and do not replace the selected interpreter.

With the current providers, grouping the two comparison operands into a
struct moves several previously matching cases and raises interval
deviation from 41 to 91 at the same extent. Sharing angle result homes
with post-decrement, time adjustment or float push also increases
whole-owner deviation. An explicit time guard after the timed jump grows
opcode 12 to 59 bytes and moves part of the common loop tail. None is
selected. The scoped [float argument provider](SCRIPT_VALUES.md#limit-the-float-arguments-index-seed-to-the-typed-pop-path)
recovers two native field offsets without changing the interpreter body.

### Snapshot the dispatch cursor at each time check

At each iteration capture the active instruction, check its signed time,
then use the same snapshot for the difficulty mask and opcode selection.
Keep the live reread for the ordinary advance: a host callback can replace
the current instruction before returning. The negated ordered comparison
also preserves the native no-dispatch path when the VM time is NaN.

A scoped cold build reproduces the complete retained link, including
opcode 12's native **21/21** instruction sequence (was 16/21). The timed
arm publishes the pointer itself and jumps to the timed recheck, without
sharing the normal size-based advance. Both conditional jumps still use
the same timed arm. The complete **7,182/7,194** owner retains the 120h
frame, all 198 roles, 64 local fields and all 90 selector bytes. Full
role-bound unequal positions fall from 6,687 to 6,470. Interval deviation
moves from 41 to 42: 12 now agrees, but the cursor change moves code in
16, 30 and the stop epilogue. Strict extent still rejects the owner.

The VC9/CRT fixture passes five new cases: unordered VM time does not
execute a hook, normal advance follows the replacement cursor installed by
a host callback, and each timed jump runs a target whose time equals the
new script time without visiting the fall-through stop. Scoped cold replays
of thread start, the polar pair and the actor-context scheduler remain exact.

Keeping a cursor local live through the bottom of the loop adds a stack
flag write to the timed arm. Using the captured instruction's indexed
word for opcode 16 restores its `SHR` but, combined with the top-of-loop
capture, folds the timed pointer publication again. Reusing the angle
operand slots or a shared frame-transfer cell likewise does not close the
complete owners. These controls are not selected.

### Separate the time check from the ESI dispatch cursor

The native entry tests time before it reloads the instruction into ESI.
Use the dispatch capture for difficulty, opcode, the named-thread operand
and the trace format. Opcode 16 takes the typed payload word at unsigned
`(length + 4) >> 2`. The trace keeps scanning the captured format even
when a callback redirects the VM. Each typed argument still samples the
live instruction, selects its tag by byte offset, and resolves its word
with the captured reference bits. Ordinary advance still uses the live
cursor; a taken timed branch still bypasses it.

The primary cold owner is now **7,194/7,194** with the native 120h frame,
EDI receiver, ESI dispatch cursor, 198 decoded fields (64 local) and all 90
selector bytes. The first 93 bytes have native instruction boundaries;
only decoded branch/table fields differ. Opcode 16 agrees over all 45 bytes
by instruction and call/continuation binding; the 21-byte timed arm retains
its native instruction sequence. The complete role-bound difference count
falls from 6,470 to 4,480. This is not exact: interval deviation rises from
42 to 48, trace grows to **517/506**, 59/70 are still each 12 bytes short,
and 87/89 each six bytes long. The strict oracle now gets past extent and
rejects the exhaustive field layout. In the resource context, the same 198
field records bind, but 111 non-linked bytes differ between the two graphs
and the full count against native is 4,499. The primary in-graph frame entry
is unchanged (614/614, 436 differences).

The VC9/CRT fixture adds eight opcode-16 cases: all four length remainders,
with both literal and referenced IDs. Existing trace callback-replacement,
NaN time and timed recheck examples pass. Cold thread start, polar pair,
and actor-context scheduler all stay exact. No exactness ledger changes.

Moving the trace reference capture before the tag with the same typed
cell can recover the two comparison interval lengths and lower the raw
bound count to 1,698, but widens the frame to 128h and the owner to 7,238.
Capturing only the mask gives deviation 29 with the wider frame and 6,770
bound differences. Using the same time-gate capture for both the named
thread and the trace can also reach 7,194, but misses the native reload and
leaves 6,423 differences. Sharing one trace cell across both format arms
keeps the extent but raises deviation to 76 for only four fewer unequal
positions. Separate integer/float cells widen the frame to 128h and raise
deviation to 128. None replaces the selected source.

### Restore the LTCG trace sink and the four-reference operand slots

`TraceSecondaryScript` at `00466EA0` is a `ret`-only variadic function and the
native trace arm keeps `percent` in EAX across the call. Building
`src/SecondaryScriptTrace.cpp` with `/GL` in the unit gives LTCG that register
knowledge (variadic functions are never inlined). With per-arm `float`/`int`
trace cells, per-case operand locals for 51/53/55/57, a plain `float`
`argumentY` in 86 and plain `float` results in 87/89, the candidate has the
native 1,941 instructions, 7,138/7,194 bytes, a `118h/120h` frame, and all 50
four-reference operand slots in native order.

The slot order follows a compiler rule checked on isolated samples: locals in
first-reference order are stably sorted by size, then by references per byte,
and passed through a middle-pivot quicksort on references per byte.
Declaration order and names have no effect. Native first-reference order is
the existing case order.

Remaining frame gap: native uses three 8-byte slots (`10h`, `18h`, `20h`) and
`20h` holds the trace cell, the opcode 83 double, opcode 86 `argumentX` and
opcode 87 `endY`. The candidate puts both doubles in `18h`, leaving `20h` as
two 4-byte slots and moving the opcode 84 value out of the heavy group.
Native also stores opcode 86 `argumentY` as `float` before widening it, which
the plain local does not. `SecondaryValue` or polar-pair homes for these
arguments restore the `120h` size but not the slot membership. Candidate
`[eax+esi]` against native `[esi+eax]` addressing in the inlined pops is the
other widespread difference. The unit stays frontier.

### Restore the three 8-byte slot memberships

Two inline value forms close the frame gap. The trace arm reads each literal
through an inline function that returns either the literal or the referenced
value. The value then stays in EAX or ST0 up to the join, and the candidate no
longer stores the integer cell before the reference test. Opcode 86 passes its
two floats to an inline squared-length function; the float parameter home gives
the native store and reload of the second argument before widening.

The candidate now has the native `120h` frame, the same users in the `10h`,
`14h`, `18h`, `20h` and `24h` slots, and the native opcode 86 and trace value
sequences. It measures 7,166/7,194 bytes with 1,935/1,941 instructions.

Open items: the order of the first twelve 4-byte slots (`28h` to `54h`), which
did not respond to swapping cases 84 and 85 or to respelling the case 84
negation; and cross-jumping of the opcode 87 and 89 store tails into opcode 82,
which the native code keeps separate. Assigning the result directly to the
destination is wrong: it evaluates the destination first.

### Opcode 84 as one store, 2026-12-23

Native keeps the popped word of opcode 84 in the last slot of the heavy
4-byte group (`54h`), while the candidate sorted it first. Writing the arm as
one conditional store followed by one push leaves VC9 to duplicate the push
tail, which gives the local one reference fewer in the ordering and the same
seven stack accesses as native. The `jne` into the integer path, both pushes
and opcode 85 at the front of the group now follow the native order; the fast
graph goes from 791 to 922 aligned instructions at 7,166/7,194 bytes.

Dropping the integer template's intermediate `operand` (each arm now writes
`left` directly, popping the converted word only for multiply, divide and
remainder) raises the aligned count from 922 to 1,441.

Still open:

- The candidate keeps an unreferenced 4-byte slot at `28h`, so every later
  4-byte slot is four bytes high. It disappears when the trace loop derives
  `typeOffset` from the argument counter, but that loses the native `2Ch`
  counter. Argument-passing and declaration-order forms do not affect it.
- Opcodes 87 and 89 still jump into opcode 82's destination write. Distinct
  result cell types (`SecondaryValue`) keep them apart but place the cells
  high in the frame.

## Open findings after the integer template change, 2026-12-23

- Call targets agree with the original everywhere except one: opcodes 87 and 89
  cross-jump into opcode 82's destination store (5 calls to 0x4690B0, native 7).
  Every scalar spelling of the three results merges. A one-member struct result
  in 87 and 89 keeps all 7 calls but moves both cells to the aggregate slots
  (0x128/0x12C), while the original uses the shared temporary slot 0x10.
- The candidate has one unreferenced 4-byte slot at 0x28, and the original has
  none. It exists only while the `%f` trace instantiation is present. Forms
  that remove it also change how the low slots are shared, so none was kept.

## LTCG math, direct stores and the three-float vector, 2026-12-24

- The math module is link-time generated in this unit, as in the original.
  With it, opcodes 82, 87 and 89 assign straight to
  `*SecondaryFloatDestination(self, 0)`, keep three separate store tails and
  match the original arms. As a normal object, c2 evaluates the destination
  first.
- The opcode 81 vector has three components. A two-float local is aligned to
  eight bytes and leaves a padding slot at `28h`; the original places the
  vector at `124h` with four unused bytes after it.
- With both changes the candidate is 7,198/7,194 bytes, frame `120h`, and 60 of
  71 stack-slot pairs agree. The 4-reference operand group matches exactly.
- The remaining slot difference is one reference count. A simulation of the c2
  ordering (stable sort by size and density, then the middle-pivot quicksort)
  reproduces the original order when the opcode 85 value has one more
  reference than the current source gives it, and only then. Duplicating the
  negation in two branches confirms the order but not the code, so no form is
  kept yet.
- `update-secondary-scripts` already failed to replay before this change: its
  rebuilt owner is 158/142 bytes with an added stack realignment. Its sibling
  `update-secondary-scripts-actor-context` still replays.

