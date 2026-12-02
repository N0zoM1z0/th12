# Reference initialization and factory

InitializeSessionReferences435AE0/1557 and CreateSessionReferences436410/151 now
have complete ordinary source in SessionReferencesInitialization.cpp. Initialize
is a nonvirtual member of the recovered C59Ch owner. Its native receiver is EDI
and its result is0/-1. The factory uses the actual
C59Ch constructor and destructor. Source presence and exact codegen remain
separate; complete selected comparisons govern acceptance.

Animation filenames come from4B3184 indexed by primary selection4B0C90; slot7
is acquired through45FE60 and stored at owner10. Null logs4A10D8 through the
runtime log4B0EC8 and464220, then returns-1. Retained data4CE8A8 is consumed into
ownerA2C and cleared; otherwise the filename table4B3190 is indexed by
secondary4B0C94 +2*primary and actual437680 loads/fixes configuration. Nonzero
loader result follows the same logging/failure path.

Two24h chain elements receive real callbacks437660/437670, owner context and
flags `(flags & ~2u) | 1u`. Actual registration462380/462420 uses priorities16/24;
owner8/C publication follows each registration. VM14 is Reset through402520,
its49D/49C bytes are set16, then the file binds script0 through454D10. Binding can
itself reset/clear the VM; pre-bind bytes must not be moved after that operation.

Position X/Y become0/400; Z is not explicitly reset. Quantized X/Y are0/51200.
Four floats at configuration10/14/18/1C are multiplied by double128 and truncated
to signed integers at owner990/994/998/99C. Configuration24 is set100, then fresh
configuration pointers supply32-bit wrapping product24*20 to existing settings
4B0CD0 and value24 to4B0CD4. Preserve these cells as projections of settings
4B0C40 rather than introducing duplicate globals.

TimerC420 becomes previous-2/current-1/fraction-1. Its lazy initialization uses
scale4B2ED0 and initialized flag mask1. Three freshly indexed character tables update loaded
configuration4/C/8 from4B31A8/4B31B4/4B31CC. Observed three-element values are
2/3.5/3,60/70/60 and5/7/6 respectively; these observations do not validate an
arbitrary selector domain. Table4B31C0 has100/118/100 for the third extent.

Three vectors9E4/9F0/9FC receive equal X/Y half extents, each calculated using
double0.5 and rounded to float. Their Z components are **5**, not zero. The
first extent reads freshly updated configuration4; the second reads4B31B4 and
the third4B31C0 using fresh primary selection loads. Position-minus-extent and
extent-plus-position populate9CC/9D8, C444/C450, C45C/C468, and a second copy of
the third box atC474/C480. Each component is rounded through a float temporary
before the vector result copy. Original nominal vector operators remain open;
do not force register schedules with fake ABI or volatile data.

Contact timerA30 is reset to previous-1/current0/fraction0. Grace timerC400 is
assigned120 with previous119 and fraction120. Both preserve existing timer
initialization protocol. Finally C41C becomes0, emitter-first-group word825C is
float1, C3FC becomes30, and the function returns0.

The factory uses ordinary allocation/C59Ch construction, then initializer;
failure destroys436270, deletes46CA4F and returns null. Its EH cleanup releases
an allocation when construction throws. Supplying a constant initializer or
discarding this cleanup cannot establish exact factory source.

TH10's PlayerInitialize is a useful behavioral relative. TH12's128 quantization,
24 drawing priority, loaded power-limit writes, physical offsets and VC9 call
graph remain TH12-specific. Existing TH10 volatile/profile choices are not a
TH12 acceptance method.


## Source and complete comparison scope

The new header projects the existing settings selectors50/54 and power90/94,
configuration fields00..28, quantized speeds990..99C,
three half extents, and four lower/upper box pairs without changing the full
owning constructor/lifetime type. Local vector value-return helpers preserve
float component rounding and ordinary struct assignment. Local timer assignment
reuses the established lazy-initialization protocol; contact reset uses the
existing SceneVmTimer method. No byte templates, padding, volatile data or fake
ABI declarations implement this owner.

Both failure edges reach one ordinary shared error label. The initializer
receives only its real owner; no fake arguments model registers or liveness.

Both primary units share one cold image and entry, so selecting both performs
one producer. Its actual providers include constructor/lifetime, Stage member
address escapes, configuration/resource/archive loading, animation acquisition,
chain registration/removal, VM reset/script binding, logging and the registered
callbacks. The entry calls the actual factory; the initializer has no extra
probe caller. The constructor retains its independently established/EHs profile;
ordinary initializer/factory and other providers use the existing VC9/EHsc
profile. Compiler/TU identities remain candidate evidence, not original source
provenance. No historical accepted-header cohort is rebuilt.

Native initialization has345 instructions/1557 bytes, no internal alignment or
unknown bytes; the factory has48 instructions/151 bytes. Their maintained
boundary review finds no exterior interior entry. Initializer's actual caller
is436465; factory's actual callers are40ED89 and421EA4. Both factory callers
ignore its returned pointer. Origin stays indeterminate. The complete native
initializer manifest has43 linked fields and factory has7, including its EH
handler. Size equality alone cannot establish exactness.

The factory's handler49773B has27 bytes and3 fields. Native FuncInfo4ABD84 owns
36 bytes and references the one-state8-byte unwind map4ABD7C. State0 transitions
to-1 through497730/11: load the raw allocation from saved EBP-10, push it, call
actual operator delete46CA4F, remove the argument and return. This protects
construction only; an initializer exception is not given an invented RAII
cleanup. Factory failure checks the initializer result, conditionally destroys
and deletes the owner, then returns null.

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-session-references \
  --unit create-session-references
scripts/repo-python scripts/compare-linked-function.py --unit initialize-session-references
scripts/repo-python scripts/compare-linked-function.py --unit create-session-references
scripts/repo-python scripts/test-session-references-initialization.py
```

## Bounded owned-source protocol checks

The real-CRT driver links actual initializer/factory, owning construction and
destruction, configuration fixup, chain registration/removal, VM Reset and script
binding. Animation acquisition, resource bytes, logging, script execution,
mark/destroy services and registered callbacks are explicit fixtures. Settings
use one full98h typed fixture storage bound to the existing prefix symbol.
Selectors and power fields share that same object; pointer/offset checks bind
50/54 to the fixture cells, and limit/step writes remain within the storage.

Examples cover cache consumption, resource loading after selection changes in
acquisition, native signed truncation, unsigned32-bit power-limit wrapping,
all four box pairs and preserved position Z, lazy and preinitialized timers with
separate scales, busy script binding's whole-VM clear, and the two pre-bind16
bytes observed before the real binding clears them. The actual script-execution
fixture returns an error which initialization ignores. Failure cases cover
animation/configuration load errors followed by actual factory destruction,
chain/free bookkeeping and reference publication/clearing. A normal new failure
throws bad_alloc before construction; the factory lets it propagate. These are
bounded source protocols, separate from original-game frames or asynchronous
constructor faults. Diagnostic anchor images are never executed.


## Current complete cold results

The current ordinary-member/single-settings/single-failure source is nonexact:
initializer1568/native1557, all43 fields and every candidate byte accounted for,
full1502 differing/extra positions including11 extra; factory150/native151,
all7 fields, full122 including1 missing. Strict complete-size guards reject both.
The initializer uses a stack receiver/RET4 and EBP owner, versus native EDI/RET.
Its locals occupy0Ch versus native10h. Factory saves ESI rather than native EDI
and uses a smaller cookie frame. Matching field inventories grant no credit.

Factory's full27-byte handler has exactly two differing cookie-frame displacement
bytes at6/9 after its3 fields are bound. FuncInfo36, map8 transition and actual
allocation cleanup11/all1 agree after address-role binding. The handler difference
keeps this closure nonexact. The actual constructor in this same cold image is
266/all10/full0, and its full EH27/all3, FuncInfo36, two-state map16, member14/4C8
cleanup11/14, VM107/34, pair3/3 and iterator33 support closure also agrees. This
adds no secondary-owner canonical credit and does not close the parent factory.
Actual acquisition124/all8 and release28/all3 are also zero-difference support
owners in this same cold image; acquisition's complete instructions agree, so
its immediate ABI is not the source of the new initializer receiver difference.
The coupled references destructor is430/native415/all32/full160 with15 extra;
its normal member cleanup includes extra EH-state stores. Its standalone recipe
and frontier remain separate. The constructor-TU CRT contract control below
isolates these extra stores; do not invent a no-op destructor or a throwing/free wrapper to shape the frame.

The current nine-source CRT driver passes all six cases. No inherited timer,
rendering, session or historical header cohort was replayed. The only shared
owning-header addition is the nonvirtual Initialize declaration; allocation,
data members, construction and destruction bodies are unchanged. Related
constructor/callee ownership is checked in the new cold image.

## Retained diagnostic findings and next questions

The first free-function source with separate selector externs gave cold1569/
1557,42-vs43/full1472 including12 extra, and factory153/151/all7/full126 with2
extra. Those selector names hide the known4B0C40+50/+54 object identity from
LTCG. The maintained source now uses the actual shared settings storage.

Bounded diagnostic relinks reused already attested unchanged support objects;
they created no cold receipts or accepted units. Shared settings restored all
native selector reloads: free-function source1592/all46/full1517, with three
extra logging fields. Ordinary member source1598/all46/full1481 changed caller
cleanup but still duplicated the failure log. A single common failure exit gives
1568/all43/full1502; removing the probe's nonnative direct initializer edge is
byte-identical. The final whole-context cold build reproduces that last result.
Do not repeat these source/entry switches alone as a proposed exact solution.

TH10's PlayerFloat3 keeps aggregate storage and a derived arithmetic value type
with a three-float constructor. A bounded TH12 control used the same value-type
pattern with unchanged attested support objects. Initializer1568/all43/full1502
and factory150/all7/full122 remain unchanged as metrics. Full normalized code
comparison finds only two initializer bytes changed, at848/854: the two operands
of one x87 addition exchange loads. Factory normalized code is identical. This
simple value-type change does not resolve the receiver or scratch-frame frontier;
no source or compiler-profile change was retained.

A separate destructor control exposes the true nonthrowing CRT free declaration
before parsing the inline VM member destructor. In the destructor TU alone it
leaves430/all32/full160 unchanged. Exposing it in the/EHs constructor TU restores
the standalone417/all32/full143 frontier, removing the mixed-context extra EH
state writes. This diagnostic does not establish that control's constructor or
full EH closure as exact. Explicit slot pointers and an equivalent local inline
slot helper leave the417-byte destructor metrics unchanged. A single/Os control
outlines the VM destructor, introducing a nonnative call field, and was discarded.

Under that constructor-TU control, the destructor first differs at251 because
of a branch displacement across the remaining two-byte excess. Native code
materializes renderer slot7's address in ESI and reloads through that pointer
after destruction; source keeps the renderer base and repeats its displacement.
Do not force the address addition, registers or frame. The factory's true callers
40ED80/111 and421CD0/1452 remain further source-context obligations.
