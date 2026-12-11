# Animation VM lookup, release marking and offset access

Nine complete TH12 owners now have natural source, borrowing TH11's lookup and
binding patterns after independent native review. Names describe observed
operations. Original nominal VM classes, the distinction between two copy entry
names, authorship and production TU partition remain unknown.

| TH12 entry | Complete bytes | Operation |
| --- | ---: | --- |
| `0041C890` | 30 | ValidateSecondaryAnimationId |
| `00461920` | 79 | FindAnimationVmById |
| `00461A70` | 66 | ReleaseSecondaryAnimation |
| `00461AC0` | 49 | CopyAnimationVmOffsetA |
| `00461B00` | 49 | CopyAnimationVmOffsetB |
| `00461B40` | 67 | PositionSecondaryAnimation |
| `00461B90` | 45 | PositionSecondaryAnimationVm |
| `00461BC0` | 27 | GetAnimationVmOffset |
| `00461C50` | 21 | ClearMissingAnimationId |

Final cold comparison passes all nine complete owners, totaling 433 bytes,
and the frozen-source runtime examples pass with the real CRT.

Five offset-related entries were missing from the initial inventory. Read-only
explicit spans decode every byte, review neighboring returns/padding and find
no external interior entry or overlapping database owner. They have no recorded
incoming references in the current database; their source describes the complete
physical operations, not an inferred higher-level caller identity. The four
existing owners also have complete CFG/reference/boundary review. Separate
source-presence and indeterminate-origin records retain that distinction.

## Lookup and partial views

Find takes a renderer and a four-byte by-value AnimationVmId. Zero returns null
before accessing renderer. Otherwise it walks renderer lists +8856B8 and
+8856C0 in that order, following node.vm at +0 and node.next at +4. It compares
the VM ID at +0 and returns the first match. Nodes have nonnull payloads as in
native; no null-payload or cycle policy is added. A miss returns null.

This establishes the same renderer lists already reviewed for document
invalidation. The independent VM prefix also binds related +14, marker +18,
offset vector +430 and flags +47C. Offset +430 agrees with the separate drawing
view's offset member. These partial views establish neither the full VM
allocation nor ownership of the renderer, nodes or relationships.

ClearMissingAnimationId returns the found pointer and clears its input cell
only on a miss. ValidateSecondaryAnimationId has the same cell behavior and
returns integer zero/one. Neither creates a replacement ID or VM.

## Release marking and the TH12 position change

Release looks up its ID and ORs **10000000h** into VM flags +47C, preserving all
other bits. When marker +18 is null, it also marks each direct related-node
payload. A nonnull marker suppresses that propagation, but not the root mark.
It does not recursively visit grandchildren, unlink nodes or free a VM. TH11's
04000000h flag is not copied.

Both copy entries look up an ID and copy three scalar components to VM +430.
They remain separate native identities; no alias or invented mode distinction
merges them. The by-ID position operation instead evaluates x+32.0+192.0,
y+16.0 and unchanged z, storing floats in that same vector. The direct-VM
operation performs the same conversion without lookup or an added null guard.

Unlike TH11's corresponding position helpers, **none of these TH12 position
owners walks related nodes**. Parent-marker state does not add such behavior.
Failed by-ID lookup returns before reading the supplied position pointer.
GetAnimationVmOffset uses its supplied renderer, returns the actual mutable
+430 address on a hit, and returns null on a miss. It does not copy the vector
or extend the VM lifetime.

## Producer and complete comparisons

The small dynamic producer takes independent renderer, ID cell, VM and position
inputs and uses the actual lookup source. The compiler naturally exposes the
native EDX renderer/stack-ID lookup convention, ESI ID-cell clear/validate
conventions, ESI position/stack-ID wrappers and ECX VM/EAX position direct body.
All declarations remain ordinary stdcall functions with their real inputs.

Canonical acceptance requires the cold pinned VC9 /GL PE/MAP/PDB primary-source
contribution for each complete owner, current source/header/tool/producer
receipts and exhaustive linked fields. This includes the real renderer cell,
lookup calls and every double constant. Same-size bodies, identical copies and
masked diagnostics do not grant credit. No Oracle implementation changed and
no prior maintained source/header was edited for this group.

Native reviews, the five explicit gaps and complete candidate reports are
private under `.analysis/animation-bindings/`. The diagnostic address-anchor
images are never executed, and per-unit acceptance does not close the full
renderer allocation, VM interpreter, native product or original TU partition.

## Bounded source examples

```bash
scripts/repo-python scripts/test-animation-bindings.py
```

The actual lookup, binding and position sources link with VC9 i386 and the real
CRT. Explicit list/VM storage fixtures cover zero ID without a renderer read,
first-list precedence for duplicate IDs, second-list hits, high-bit IDs,
miss clearing and integer validation results. Marking cases preserve other
flag bits, distinguish marker suppression from root marking and verify no
grandchild traversal. Position cases exercise both native copy entries, the
converted/direct paths, mutable getter identity, unchanged related vectors and
misses with an unread position pointer. No original game data or interpreter
implementation is supplied. Full gameplay/runtime equivalence and portability
remain open.


## December 11: ID-slot offset copy (00461DD0)

Unlike the two by-value offset helpers, this native entry reads the ID
through EAX and receives the source position through ESI. The repeated
0041FCC0 calls (including 0042036C/83) use ID slots and indexed positions.
The natural source reuses the real FindAnimationVmById provider with the
global renderer, copies the three offset words only on successful lookup,
and leaves the ID slot unchanged. A bounded repeated-call context first
produced a 39-byte owner because VC9 specialized the lookup to the global
renderer. Preserving an independent dynamic renderer input to that real
lookup restores its native EDX renderer argument and the 45-byte caller.
Selected cold PE/MAP/PDB comparison passes with both linked fields and
zero differing bytes. No original complete 0041FCC0 owner is claimed.

## December 11: ID-slot sprite binding (00461EA0)

The native wrapper receives the ID slot in EAX and a sprite index on the
stack. It looks up the VM using the global renderer and, only on success,
uses the VM's existing file and the real BindSprite provider. Calls at
0042071C/70 in the unsourced 0041FCC0 owner use a script-lookup result slot.
The bounded dynamic renderer/file/VM context produces the full 36-byte
owner with all three linked fields replayed. Strict comparison has two
differences (+1, +8 decimal), exchanging EAX and ECX for the initial ID
load/push. Explicit local ID, value and renderer variants produce the
same result. No exact promotion.

The animation-bindings real-CRT fixture now also exercises the two ID-slot
wrappers, successful offset copies, misses preserving the ID, actual sprite
selection, corner UVs, transforms and the busy/no-data early returns.
The fixture passes with the maintained lookup and sprite-binding providers.

## December 11: related-VM script lookup (00462020)

The native 53-byte owner starts at the root VM's embedded draw node
(+10h) and compares each signed 16-bit script ID. A direct match returns
the node's VM, including the root. The wildcard -1 accepts a different
VM, but does not match the root unless the root's script ID is -1.
This differs from the root-inclusive wildcard in 00462060. Calls at
0043F065/C7 and 0043FFB1/FE pass the resolved root and script and use
the selected VM for event updates. The natural source retains the
actual root/child identity check and returns null on an exhausted list.
As in native, the root is an existing VM; missing-root safety is not
claimed. The selected cold candidate uses ESI root and EDX script,
but exchanges the cursor/selected-VM registers and merges the return
epilogues, producing 49/native53 bytes (13 raw differing/missing
positions). Label and do-while variants produce the same candidate;
a conditional-result variant is farther away. Strict comparison rejects
the extent. The focused real-CRT fixture passes root/child, signed
script, duplicate, missing and wildcard cases.

The follow-up expresses the comparison and return directly through
`node->vm` instead of keeping an independent VM local. VC9 then retains
the native EAX cursor, ECX selected VM, and separate success/failure
returns. Fresh selected cold PE/MAP/PDB comparison reproduces all53
bytes, zero linked fields and zero differing bytes. The real-CRT
related-script fixture passes again, including signed IDs, root identity,
wildcard and duplicate selection. The existing 00462060 variant is
unchanged.


## December 11: title slot related-animation events

The distinct title wrappers at 0043F040 (90 bytes) and 0043F0A0
(80 bytes) use the ID bank beginning at title-state+2C8h. The first
always uses slot zero, selects the related script, notifies event 29
and does not invoke the interpreter. The second selects the supplied
slot, resolves the same root-excluding wildcard lookup, notifies the
signed event and invokes ExecuteAnimationVm. Both clear a missing
root ID before continuing, and assume the related VM exists, as in
the native bodies. No new missing-VM safety contract is imposed.
The complete 0043FDE0 menu owner remains open.

The bounded caller preserves independent inputs to the actual VM and
related-script lookup providers. The slot/event/execute owner matches
all80 bytes and four links, including the external interpreter call.
The root/notify-only owner is95/native90 bytes, differing in the
constant event materialization after the two lookup calls. Strict
extent rejects the latter. The diagnostic link is not executed and
the interpreter's codegen frontier remains independent.

## December 11: title slot event-1 retirement and event-3 execution

The physical 0043EFD0/32 owner sends event1 through the ordinary notify
provider and then clears the indexed ID slot at title-state+2C8h. Its
callers include the card-menu and music-comment menu states. The
0043F010/21 owner instead sends event3 through the notify-and-execute
provider without clearing the ID. The bounded independent event/renderer
inputs retain the actual helper bodies in the link. The retirement owner
is strictly exact over all32 bytes and its sole REL32 field. The event3
owner has the native21-byte extent and bound REL32, but the first ID load
uses exchanged receiver/index registers and EAX instead of EDX; three
strict byte differences remain. The diagnostic context does not establish
complete runtime equivalence of the title menu or the interpreter.

Three explicit constant-event variants for 0043F040 retained the same
95-byte result. They were not substituted for the simpler Notify call.

## December 11: title slot script-ID delegation (0043F0F0)

The 21-byte physical entry delegates to FindSecondaryAnimationByScript
with the mutable ID at title+2C8h+4*slot, preserving the root-inclusive
script lookup and its aggregate result storage. The original incoming
reference has not been established. The bounded context retains independent
lookup/renderer inputs and the real helper bodies. A scene-first ordinary
source signature produced one register-addressing difference; three
equivalent address expressions and three probe variations retained it.
The equally natural slot-first interface with the same three semantic
inputs recovers EAX scene, ECX slot, EDI script and EDX return storage.
Fresh selected cold comparison passes all21 bytes and one REL32 field.
No original source argument ordering or nominal declaration is claimed.

The replay-menu dependency fixture now also executes the new title-slot
lookup with the actual script lookup and renderer-list provider. Signed
script selection, root-inclusive wildcard, a missing script result, and
unchanged neighboring ID slots pass with the pinned real CRT.

## December 11: title animation slot creation (0043EFA0)

The complete native wrapper loads the title menu file at +14h and uses
the slot index as the script, layer23, null position and flags zero. The
returned animation ID is published into the same indexed bank at +2C8h.
Repeated title-menu calls include 004493F3. The natural source calls the
maintained CreateSceneAnimationVmId implementation and retains an independent
dynamic creation call in its bounded link. The selected owner is35/native37
bytes, with its single creator link bound diagnostically. The scene/slot
inputs EDI/ESI and final store agree; the factory private layer/position
registers and hidden-result stack order differ. Reordered dynamic probe
inputs do not improve the result. Strict extent rejects, so this is a
source frontier, not exact codegen or native runtime proof.

The follow-up 0043F010 comparison now passes. The same two semantic
inputs in a slot-first ordinary signature recover EAX scene/ECX slot;
reading the actual four-byte AnimationVmId record as an aggregate
recovers the EDX load/push rather than reconstructing it from an
unsigned integer. Both the direct typed-bank read and a const-reference
form generated zero differences. The by-value copied-local trial retained
the two remaining register differences. Both affected owners were freshly
cold-built and strictly compared, with 0043F010/21 and 0043EFD0/32 exact.
The original nominal source signature remains unproved.

The 0043F010 event3 wrapper now also passes strict cold comparison.
The slot-first ordinary signature recovers the native EAX scene/ECX
slot inputs, and copying the typed AnimationVmId directly from the bank
recovers the EDX load and push. The earlier unsigned-word conversion
retained two register encoding differences. Both affected owners were
rebuilt and compared with zero differences (32 and21 bytes, one link
each). Original nominal declaration remains open.
