# Runtime camera initialization

Complete reviewed owner430BE0/807 now has natural C++ source. It is called
by the actual runtime resource initializer42F560. Global camera records
at204h/31Ch/434h have stride118h. The passed receiver is used only for
flag4000h; all camera writes belong to the global runtime. Initialize
middle camera position/target/eye to zero, up(0,1,0), field of view
0.52359879f, viewport depth0..1, rectangle0,0,640,480 and tag1. Initialize
first and third positions to(0,0,1000), remaining vector fields and depth
likewise, tag0. First viewport is32,16,384,448 under flag4000h, otherwise
0,0,640,480. Third is13,0,422,480 under the same live flag, otherwise
0,0,512,512. Direction/right, matrices, offsets and other unrelated
storage are not cleared or initialized here.

Selected fresh cold candidate775/native807, strict extent rejects. The
original compiler schedules many x87 intermediate stores across the
vector copies; maintained natural aggregate assignments give a different
schedule. No exact credit, original runtime or graphics execution claim.

## Refined native order and focused state execution

The actual native first-camera position/target initialization is interleaved
with completion of the middle viewport. Express that order and the initial
height write between local position formation and assignment. The selected
candidate improves775 to801/native807, all69 fields role-bound and shifted
positional diagnostic765 to633. Fresh selected cold compilation confirms
the candidate; strict extent rejects. This remains nonexact.

The focused `scripts/test-runtime-camera-pause-timing.py` executable uses
the real pinned VC9 CRT and independently expected physical camera writes
against sentinel-filled runtime storage. Both receiver flag variants pass
full byte-state checks, including untouched matrices, offsets, fields and
the distinct receiver. No graphics API or original executable is run. The
fixture also exercises pause timing registration, drawing and lifetime.
See PAUSE_RECORD_TIMING_LIFETIME.md.

The actual interleaved middle viewport writes during the first camera
vector setup give801/native807 bytes and all69 candidate fields bound.
Selected positional diagnostic improves765 to633, with fresh cold extent
rejection; no exact credit.

`scripts/test-runtime-camera-pause-timing.py` executes the maintained
camera initializer and pause timing owners with the real VC9 CRT. Both
receiver flag variants are checked against independent full-runtime byte
expectations, including untouched fields and a deliberately different
global flag. The fixture passes without graphics or original game files.

## Unconditional default reset (00430F10)

The separate complete 705-byte cdecl owner restores the same three global
camera records without inspecting a receiver or the runtime mode flag.
The middle camera has tag one; the first and third have tag zero. Unlike
00430BE0, only the third position has Z=1000; first and middle positions
are zero. All three viewports are unconditionally 0,0,640,480. Vector,
field-of-view and depth defaults agree with the earlier initializer.
Direction/right vectors, matrices, active-camera selection, flags, and
all unrelated bytes remain untouched.

The initial selected compile timed out during the anchor link. Reusing
only the already compiled inputs gives a complete 699/705-byte
diagnostic owner; all 62 absolute field occurrences bind to the native
global offsets and the two floating constants. The first 34 instructions
match after address normalization; subsequent x87 scheduling and viewport
store interleaving differ. No cold receipt or exact credit is claimed.
The focused real-CRT fixture passes two full-runtime sentinel comparisons
with opposite mode flags and repeated reset, including untouched bytes.

### Cold typed-storage control

Move the middle viewport completion into the first camera's vector setup
and complete the first and third viewports before their final eye copies.
The force-inlined and explicitly scoped aggregate controls both give
698/705 bytes, all 62 roles and 463 shifted positional differences. The
scoped version avoids retaining a separate unused vector helper, and the
probe now supplies the actual typed MainRuntimeView storage, rather than
an address anchor for that global. A full selected cold build produces a
receipt and the strict comparator rejects the extent. All 147 initial
bytes agree after address normalization. Although the extent is one byte
farther from native than the first incremental control, the cold selected
graph and explicit viewport order are retained; the remaining x87 scheduling
is still unresolved. The sentinel fixture passes again.
