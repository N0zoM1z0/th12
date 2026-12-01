# Sound-manager setup

`SetupSoundManager` supplies the complete791-byte owner at00453120. Its actual
caller is the now-supplied setup worker's call at4530EB. The logical inputs are a
manager and HWND; native receives them in ECX/EDX and returns EAX with RET.
The existing249-instruction boundary review and indeterminate origin remain
unchanged. Source presence does not establish original nominal class names.

## Passed manager and global providers

The first phase initializes sixty24-byte runtime records in the **passed**
manager at+1988. Each gets request value-1, a descriptor pointer found by ID in
the global20-byte-stride table, and its ordinal. The descriptor search advances
while its pointer is nonnull, with no count or new sentinel. Buffer pointers,
pan and saved-playing fields are left alone. Twelve request IDs at+20 become
-1; counts and pan rows are not reset.

The passed manager reuses these independently observed fields:

| Offset | Operation |
| --- | --- |
| +0 | Borrow the successful owner's DirectSound device |
| +8 | Silence buffer output |
| +C | Store the HWND after SetTimer |
| +10 | Newly allocated four-byte device owner |
| +18 | Clear the music-worker handle before creating the silence buffer |
| +5294 / +5298 | Set both percentage values to100 |

The later effect-loading loop instead uses the **global** manager's runtime
records, global descriptors and filename table. Descriptor+4 selects the
filename. Preserve this distinction even though the actual worker supplies the
global manager. These views allocate no storage; the complete52A0h manager and
canonical data tables remain product obligations.

## Device and silence buffer

Allocate a value-initialized four-byte device owner and publish it at+10. No
extra allocation-failure guard is added before its native dereference. Release
and null a current device, then call the actual DirectSoundCreate8 ordinal11
thunk and SetCooperativeLevel(window,2). Either negative HRESULT logs through
AppendLog, reloads the passed manager's current owner, releases/nulls its device,
deletes that owner, clears+10 and returns-1.

Call the real272-byte ConfigurePrimarySoundFormat and ignore its HRESULT.
Borrow the passed manager's freshly loaded owner device into+0. Prepare an
18-byte packed PCM format: tag1, two channels,44100 samples/second,16 bits,
alignment4,176400 bytes/second and zero extra bytes. Zero a36-byte description,
then set flags8008h, size36, buffer bytes8000h and the local format pointer.

Clear+18 and create the silence buffer. On success, Lock offset0/length8000h/
flags0 with both region outputs. Zero **8000h bytes from the first pointer**,
independently of returned region lengths; do not split the clear across the
regions. Unlock with the four returned values and Play(0,0,1), ignoring both
HRESULTs. Create/Lock failure returns-1 while retaining the owner and any
published buffer. This differs from the earlier device-creation failure path.

Set the two passed-manager percentages to100. Call SetTimer(window,0,250,NULL),
ignore its result and store the HWND at+C. Do not treat+C as a returned timer
ID or confuse it with the separate startup HWND at+528C.

## Effect loading and failure boundaries

Before each of sixty global loads, check the global stop state at+5288 for
exactly2; return-1 immediately on that state. Pass the current runtime record
and the current descriptor's filename to the real796-byte LoadSoundEffect.
A nonzero result logs using a **fresh** descriptor/filename lookup for that
ordinal and returns-1, without deleting the device owner or stopping the silence
buffer/timer. All loads succeeding emits the separate completion log and
returns0. Do not add a uniform cleanup transaction to these distinct exits.

The actual loader, WAV finder, logger and primary-format provider are supplied
in the diagnostic graph. The primary-format provider is a normal support
object, preserving its native standard stack boundary. The trace hooks are
also normal support so native calls to their RET-only entries remain present.
The setup worker's callback ABI and original-game DirectSound behavior remain
separate from these static comparisons.
The graph now includes the real57-byte worker and its address-taking startup,
with the latter kept normal; see [the worker contract](SOUND_MANAGER_THREAD.md).
Independent setup/provider inputs remain reachable through the diagnostic root.

## Complete comparison frontier

The retained cold primary PE/MAP/PDB contribution is787/native791 bytes. All28
actual linked fields are bound in complete role-based diagnostics;284 complete
differing/missing positions remain, including4 missing bytes. The strict
comparator rejects this owner. Neither equal prefixes nor support exactness
grants acceptance. The load796/all39, chunk finder71/all1, log211/all12 and
normal primary-format272/all3 providers compare completely with zero
differences in this graph.

The remaining differences include the two stack descriptors' initialization
schedule, filename temporaries and error-block placement. Native puts device
cleanup/general failure before the separate load-error block; the retained
candidate places the latter first, shortening its branch by4 bytes. The native
load-error epilogue also keeps its cookie load before stack cleanup. Keep
observed branch destinations and actual provider conventions fixed.

Initial ordered format assignments gave785/791 and546 differences. The retained
two-zero-initialization/scoped-error form gives787/791 and284 differences.
Normalized format assignment plus a break/result loop gave784/791 and515
differences. Aggregate initialization with reordered assignments gave784/791
and535 differences. The local TH10 SoundPlayer initializer suggested a natural
inlined device-success helper and description-before-format initialization;
this VC9 trial gave788/791 and539 differences and was discarded. TH10's VC7
compiler profile was never used. Swapping the loader's two meaningful source
arguments preserved its complete796-byte exact body but changed none of the
setup frontier's284 differences, so the canonical loader interface was
restored and cold-verified. Do not repeat those trials without new evidence.

The real57-byte worker/address-taking startup context also leaves the complete
787/791/all28/full284 result unchanged. A natural nonvirtual manager-member
form with one HWND input likewise gives that same complete result, while
worker57/all7, startup66/all8 and the four parser/load/log/format support owners
remain zero-difference. A separate ordinary inline deletion operation in the
device-failure path also leaves787/791/all28/full284 unchanged; the release
owner's successful inline-delete lifetime finding does not explain this setup
gap. Both trials were discarded, restoring all maintained source, probe and
recipe bytes exactly to the already cold-verified worker checkpoint. No new
exact credit or nominal class-ownership claim follows. The variant artifact
families are removed, not relabeled with restored-source receipts.

```bash
scripts/repo-python scripts/build-match-unit.py --unit setup-sound-manager --unit sound-manager-thread
scripts/repo-python scripts/compare-linked-function.py --unit setup-sound-manager
scripts/repo-python scripts/compare-linked-function.py --unit sound-manager-thread
```

Setup and worker now supply one another's real context. Select both
`setup-sound-manager` and `sound-manager-thread` after edits to either TU or the
new shared diagnostic root; include `start-sound-manager` when its source or
callback declaration changes. If another provider source changes, also replay
that provider's selected canonical unit and compare its complete extent in this
graph. Generated families are removed after terminal verification; never
repopulate unrelated historical caches merely for shared headers.
