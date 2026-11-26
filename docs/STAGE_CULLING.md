# Stage object culling and layer integration

The complete 1503-byte TH12 object-culling owner at 00403F10 now has
independently reviewed source. TH11 StageCulling supplied a structural
reference; TH12 uses sixteen projected samples and different depth/min/max
branches. The complete native extent, adjacent CC padding, incoming camera
input, every reachable instruction and every absolute/control operand were
reviewed without modifying the analyzer database. There are no external
interior references, inline tables or owned skipped bytes. Original authorship,
names, nominal classes and production translation unit remain indeterminate.

| Entry | Owner | Native bytes | Candidate bytes | Result |
| --- | --- | ---: | ---: | --- |
| 00403F10 | CullStageSceneObject | 1503 | 1493 | frontier |
| 004046C0 | DrawStageSceneLayer | 728 | 724 | frontier |

## Inputs, rounds and sample geometry

The native entry takes object in ECX, offset in EDX, perspective camera in EAX
and squared distance limit on the stack, returning zero for acceptance and one
for rejection with RET4. The fourth logical camera input is required; it is not
an invented argument for register allocation. It supplies position/eye offset,
viewport and both matrices from the already maintained camera projection.

Object position plus instance offset forms a float-rounded world center. The
camera position plus eye offset forms three separately rounded eye coordinates.
Their float deltas are squared and summed, rounded to float and compared with
the limit. Only strictly greater distance rejects early. Equality and unordered
distance/limit comparisons continue to projection; do not replace this with the
decompiler's superficially equivalent `distance <= limit` gate.

Each object half-extent is independently rounded to float before forming min/
max endpoints. Sixteen local positions are projected: eight cuboid corners,
four samples on the middle X plane at full Y/Z endpoints, two middle-X samples
at center Z and min/max Y, and two at quarter-Z offsets with min/max Y. For a
center (20,30,40) and extents (8,12,20), the final four are (20,24,40),
(20,36,40), (20,24,35) and (20,36,45). The sixteen native stores were
independently walked with a finite example, including the stack adjustment
before the final stores. TH11's twelve-element array omits those last four
samples.

The local world matrix receives twelve zero and four unit diagonal stores
before D3DXMatrixTranslation is called with the instance offset. Projection
uses D3DXVec3ProjectArray with sixteen elements, twelve-byte input/output
strides, the actual viewport, projection, view and translated world matrix. The
source does not substitute a hand-written projection for these services.

## Native comparison predicates

Depth includes both zero and one: `0 <= z && z <= 1`. Ordered X/Y minima and
maxima update independently. A first point inside the initial range must update
both min and max; an unordered coordinate updates neither. The initial
rectangle is min X/Y 424/472 and max X/Y 24/8, so absence of qualifying points
rejects the object.

Four groups of four points extend the rectangle. Acceptance intersects the
aggregate rectangle with the inclusive screen edges 32/416 and 16/464. A single
point touching an edge is retained. An object can also survive when individual
samples lie outside opposite sides but their aggregate box spans the viewport.
The original uses float left/top constants and double right/ bottom
comparisons; those operand types are retained.

These conditions depend on parity rather than zero alone. FCOM status AH is
00/01/40/45 for greater/less/equal/unordered. TEST AH,41 followed by JP rejects
greater and unordered, accepting both less and equal. TEST AH,41 followed by
JNE has a different role in the strict minimum update. TEST AH,05 with JNP
rejects only a distance limit below the distance. A private truth-table check
records each native predicate explicitly. Initial screen-edge analysis mistook
JP for a strict comparison; the source and assertions were corrected before
acceptance, with the first producer retained privately.

## Compiler evidence and integration

All seven affected units have current cold PE/MAP/PDB comparison reports,
complete native manifests and current source/header/tool/producer receipts. The
accepted 123-byte mesh publisher remains zero difference. The unchanged Stage
construction, camera and other drawing cohorts do not require replay.

Culling remains a complete 1493-byte primary contribution for a 1503-byte
native owner. The producer keeps object/offset in ECX/EDX, but camera remains
on the stack, with an aligned EBP frame; native takes camera in EAX and has no
such frame. The genuine layer caller improves from the earlier 728-byte
producer with moved fields to 724 bytes with this real callee; it still fails
the full size guard. Neither owner receives exact credit.

Bounded private diagnostics tried the reference fastcall declaration, a natural
camera receiver method and a reordered four-input interface. All produced the
same 1493-byte extent and retained a stack camera. They were not adopted or
credited. Future work needs the original caller/TU/profile or genuine receiver
context, rather than an unused parameter, forced register or guard waiver.

The producer includes the real layer caller, both camera providers and batch
flush. The existing layer recipe now includes the actual culling body. Other
affected historical producers are replayed only because their quoted include
closure contains the shared object header; the wider Stage construction/VM
headers remain unchanged. No unused argument, assembly body, padding or
operand-order waiver is introduced to obtain a match.

`scripts/test-stage-culling.py` runs maintained culling, layer drawing,
perspective/ordinary camera and VM construction with the actual VC9 i386 CRT.
Explicit D3DX fixtures inspect the preinitialized matrix, all sixteen input
positions, strides, count and camera/matrix pointer identity. Controlled
projected outputs isolate the native culling rules from the external D3DX
implementation. The tests are not original-library or original-game runtime
equivalence claims.

Examples cover equality/far/negative distance limits, unordered distance and
limits, float-round boundaries at 2^24, every projected sample, inclusive zero/
one depth, all four screen edges and just-outside points, empty depth sets, NaN
coordinates and aggregate-box intersection. Layer integration runs the actual
culling owner, verifies pre-projection distance rejection, accepted VM drawing,
instance flags and all three counters. The earlier Stage object driver
deliberately keeps its culling fixture for controlled stream mutations.

Only the maintained source/CRT test executable is run. Diagnostic
address-anchor images are never executed. Original resources, full Stage
script/VM ownership, mesh construction, whole-game linkage, dual-runtime
validation and portability remain open. Private reviews, predicate/store
checks, complete fields and reports are in `.analysis/stage-culling/`; prior
canonical producers remain in `build/history/stage-culling-before/` and the
first new producer/input set in `build/history/stage-culling-initial/`. Commits
stay local; do not push.
