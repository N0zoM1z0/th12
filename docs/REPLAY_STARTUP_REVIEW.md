# Native replay startup review

The complete native owner43AE80..43B44E spans1487 bytes/421 instructions with
no internal alignment or external interior references in the maintained
boundary review. Its logical inputs are replay owner, mode and filename;
native inputs are a stack owner/RET4, EAX mode and ECX filename. Original
nominal declaration, authorship and production TU remain unknown. This owner
now has [ordinary source and its actual factory](REPLAY_STARTUP.md). Its source
mapping and selected primary comparison are separate from exact acceptance of
its dependencies.

## Shared ordering and recording mode0

Every path first writes mode10 of the captured owner. Mode0 publishes that
owner to g_ReplaySession before clearing the input channel. The clear index
is captured before publication; allocation reads stage again afterward. The
returned input link is published atA0 before subsequent allocations.

The allocation order is metadata24h, payload70h, then stage headerA0h. Metadata
is zeroed and receives signature72323174, version4 and word10=100h. The payload
constructs its embedded3Ch settings member at18 before its entire70h body is
zeroed. Preserve the actual initializer call even though the outer body later
clears those bytes; do not invent a new C++ return or change the allocator ABI.
The stage header is zeroed, stored using fresh stage, then captured once for
its initialization. The code has no rollback around these publications.

Payload5C/60/64 receive primary/secondary/difficulty. Payload byte0A bit0 is
replaced from resource flag10. A nonnull runtime session copies its3Ch snapshot
at24 into payload18; null skips the copy. That snapshot ends before runtime
flags60. Payload6C finally receives the full word at settings84.

The stage header starts with truncated stage and text-RNG seed words0/2. Only
the RNG seed word is read; its calls word+4 is cleared without touching word+2.
Header flags9C bit0 follows the low bit of runtime564. A separate test of the
**whole** runtime564 word controls zeroing position30/34. Keep these predicates
distinct. Score0C, power10, value14, four16-bit values18..1E, queue values20/24/28,
adjustment2C, continue value38 and value44 come from the existing settings
projection. Twenty words4C..98 are generated from unsigned0, subtracting
21522153h each iteration modulo32 bits. They are not a copied target table.

## Playback mode1

Mode1 publishes g_ReplaySession before ReadReplayMenuSlot(self,filename). Any
nonzero read result returns-1 with no local cleanup or singleton rollback.
A successful read unconditionally copies payload18..53 into runtime24..5F.
It selects cursor by fresh stage, restores record/sample pointers from their
saved starts and writes cursor index=-1. The captured cursor header drives
most settings restoration; do not substitute channelBuffers or reload the
global replay owner after callbacks.

Payload player/difficulty fields restore the three selections. The stage seed
restores only the text-RNG seed word and clears calls. Power is sign-extended
from16 bits, published, compared against settings90 first, then settings94.
When bounds are inverted, the first successful comparison still wins; this is
not a reordered min/max clamp. The four words18..1E also sign-extend to settings.

Header20,24,28 are passed in order to **the same** SessionValueQueueView at
settings0C. These calls can rotate host animations and execute callbacks; they
are not three plain settings assignments. After them, stage is re-read for
a second cursor-header lookup whose3C value restores settings98. Other writes
include adjustment8C, continue84 and settings9C. Retain the captured startup
owner throughout even if a callback replaces g_ReplaySession.

## Chain publication and other modes

Both successful active modes allocate three ordinary24h chain elements, using
the established constructor pattern that clears flag1 and initializes links.
Configuration replaces flag2 with flag1, clears auxiliary callbacks and sets
the captured replay context. Registration results are ignored. Owner pointer
words are published only **after** each registration returns:

| Chain | Mode0 callback | Mode1 callback | Priority / publication |
| --- | --- | --- | --- |
| Update |43C510 recorder |43C520 playback |11, owner08 |
| Auxiliary update |43C530 |43C530 |28, owner1D4 |
| Draw |43C570 |43C570 |58, owner0C |

Mode0 publishes fresh stage to activeStage1D8 and frameCounter1D0=-1 after the
last registration. Mode1 writes activeStage=-1 and leaves frameCounter untouched.
There is no broad zeroing of the replay owner or its completed word14.

Mode2 reads into the supplied owner without publishing the singleton or
registering chains; nonzero read returns-1. Other modes only retain the initial
mode publication and return0. No new guard, resource cleanup or return value
should be manufactured for these paths. Allocator/reader/registration exception
prefixes need explicit tests when the full owner is implemented.

## Adjacent callback and drawing obligations

Read-only review identified two previously uncovered callback entries. Their
independent boundary/origin review, source and complete cold exact acceptance
are now retained in [the presentation package](REPLAY_PRESENTATION.md):

- 43C530..43C56A is59 bytes, between8 preceding and5 following INT3 bytes. Its
 two entry-address publications are startup43B132/43B3AF. A null runtime session,
 runtime flag4, replay mode!=1, or current input without200 all return1. Otherwise
 signed frameCounter%6 nonzero returns6, zero returns1. Negative frames retain
 signed remainder semantics. It uses current input, not pressed/repeat.
- 43C570..43C589 is26 bytes, between5 preceding and6 following INT3 bytes. Its
 two publications are43B18A/43B407. Runtime flag4 with nonnull session returns1;
 otherwise it tails to43BB20 with the original ECX context. The complete59/26
 byte callbacks now replay zero with all2 fields each.

The draw body43BB20/188 is now complete cold exact with all9 fields. It
returns1 without drawing for null session or replay mode!=1. In playback it
chooses colorFF5050FF below FPS30, FFA0A0FF below50, otherwiseFFFFFFFF; positions
are383/450/0 and the format is `%3d`. It captures the ASCII receiver, formats
the fresh byte at replay1CC via actual QueueTextFormat4015C0, then reloads the
global ASCII owner to reset color18F80 toFFFFFFFF. A callback can replace that
global; an exception skips the reset. Do not invent an FPS suffix or reset only
the captured receiver. The explicit mode0 exit before mode1, floating thresholds
and actual formatter binding are all retained by the exact source.

The [settings/value dependencies](REPLAY_STARTUP_DEPENDENCIES.md) now supply
ordinary sources needed by startup. The callback/draw package is now exact.
The whole1487-byte owner and199-byte factory now have source with actual reader,
input allocation/lifetime, settings, queue and registration providers in a
selected60-TU producer. Their complete affected comparisons are retained in
the [startup source package](REPLAY_STARTUP.md); do not infer exact credit from
the previously accepted dependencies.
