# Menu input, joystick configuration and selection storage

The joystick configuration controller, assignment operation, shared menu state
transitions and selection helpers now have maintained TH12 source. The raw
keyboard snapshot is also reconstructed. Structural references are TH11's
MenuJoystick, MenuJoystickAssignment, ConfigurationMenuSelection and
MenuPlayerDataSupport, with TH10's InputKeyboardSnapshot as a second reference.
All TH12 bodies, offsets, return paths and external fields were independently
reviewed. Original nominal classes, authorship and production TU organization
remain indeterminate.

| Native entry | Owner | Native bytes | Retained candidate |
| --- | --- | ---: | --- |
| 0043EEE0 | SetConfigurationMenuPage | 91 | Exact (one linked field) |
| 0043EF40 | SetConfigurationMenuState | 82 | Exact linked PE |
| 004435B0 | UpdateMenuJoystickPage | 872 | 824-byte linked frontier |
| 004442B0 | AssignMenuJoystickButton | 199 | 197-byte linked frontier |
| 00463910 | ReadMenuKeyboardSnapshot | 101 | Exact (101 bytes, six linked fields) |
| 00464900 | PushMenuSelection | 61 | Exact linked PE |
| 00464940 | PopMenuSelection | 48 | Exact linked PE |
| 00464970 | MoveMenuSelection | 121 | 121 bytes, 40 differences |

All owners have complete code/CFG/return and neighboring-boundary review. The
joystick controller's initial inventory extent omitted its inline table: the
complete owner includes 849 code bytes, three alignment bytes and five DWORD
entries at 00443904..00443917. Its five initial external interior references
originate in that private table; the table is only referenced by its own
dispatch. Eight CC bytes separate it from the next owner. Other reviewed bodies
have no external interior references. No Ghidra database mutation was needed.

## Physical views and shared navigation

MenuJoystickView is a partial physical projection, not an allocation-size or
original-class assertion. The file pointer is +14, page/previousPage/state are
+1C/+20/+24, selection begins +28, the timer begins +2B4, the joystick VM ID is
+2D0 and the five edited SHORT bindings begin +5A68. These offsets differ from
TH11 and agree with TH12's producers and consumers.

The complete D8h-byte selection storage contains the existing three-INT
current/previous/count prefix, sixteen saved currents at +0C, sixteen saved
counts at +4C, depth at +8C, sixteen excluded values at +90, wrapEnabled at +D0
and excludedCount at +D4. Push writes both arrays at the current depth, increments
depth, clears excludedCount, and caps depth at15 **after the save**. Pop decrements
depth, clamps negative values to zero, restores current/count at that index, and
clears excludedCount. Neither operation updates previous.

Move does nothing when count is nonpositive. Otherwise it adds the amount with
the observed 32-bit wrap, repeatedly wraps or clamps into range, and repeats the
advance when the result equals any excluded entry. Count and excludedCount are
captured before the advance loop. The native protocol has no extra validation
of depth, exclusions or a progress guarantee for an impossible selection.

SetConfigurationMenuState writes state and resets the timer. SetConfigurationMenuPage
also moves page to previousPage, installs the new page and clears state. A timer
whose initialization bit is clear gets its observed initialization sequence,
scale=&g_AnimationTimeScale and flags|1; an initialized timer retains its scale.
Both paths finish with current=0, fraction=0 and previous=-1. This is the member
reset protocol, distinct from the independently reconstructed SetStageTimer.
The controller does not itself advance this timer.

## Joystick controller and binding protocol

State0 selects the first of seven items, creates script2/layer17h with null
position and flags0, changes to state1, loads the five current global bindings
and refreshes their displayed digits. It falls through to the opening delay.
State1 opens only after time.current>6, changes to state2, signals/executes event3,
signals selection+11h and updates selection highlighting.

State2 snapshots the previous selection, processes up and down independently
from pressed/repeat, and only sends navigation feedback when the final selection
changed. Feedback is sound10, event3 with execution, event selection+7 and a
highlight refresh. TH12 adds this explicit highlight update compared with the
borrowed TH11 page source.

The page polls buttons once and considers only indices0..30, in ascending order.
The first pressed button can assign only when the selected item is0..4. A
same-value assignment returns immediately. Otherwise every other action using
the new button receives the selected action's old binding, then the selected
action receives the new SHORT value. This handles duplicate old bindings without
adding a uniqueness-validation pass. Refresh and sound7 occur after assignment.

On item5, confirm reloads the **current global bindings**, refreshes and plays
sound7; it does not synthesize factory defaults. On item6, pressed mask102h
reloads bindings and closes without saving, taking priority over confirmation.
Otherwise confirm mask80001h writes all five edited bindings, preserves the four
unknown WORDs, and copies the complete18-byte global binding object into existing
MainRuntime+1CC. The adjacent threshold at +1DE is not part of that copy.

Closing plays sound9, calls the actual SignalSecondaryAnimationEvent boundary
with event6 and changes to state4. It does not replace this call with TH11's
inline close-event writes. State4 waits until time.current>=10, changes to page3
and restores the prior selection stack. State3 and unsigned state values>4 do
nothing. TH12 sound IDs10/7/9 and layer17h are independently observed values.

The 004615A0 factory boundary has five real source inputs: file, script, layer,
position and flags, plus the hidden four-byte ID result. Native LTCG supplies
layer/position in EAX/ECX and the remaining values on the stack. The declaration
retains all actual inputs; its body and private ABI selection remain open.
Digit refresh00443920 and highlighting00444380 now have maintained bodies,
with their sprite binder; see [MENU_ANIMATION.md](MENU_ANIMATION.md). Sound
request00453D90 and its pan/stop companions are maintained in
[SOUND_ENQUEUE.md](SOUND_ENQUEUE.md).
Existing animation events and joystick polling are reused as real compiler
support, without changing their sources or replaying unrelated exact owners.

## Raw keyboard snapshot

ReadMenuKeyboardSnapshot clears all256 output bytes before checking enablement.
Disabled input returns0. The Win32 path calls GetKeyboardState and returns2 even
if that API fails. The DirectInput path calls GetDeviceState and returns1; any
nonzero result, including positive S_FALSE, performs one Acquire. It reloads the
global device before Acquire, ignores its result and does not retry the state
read. Bytes written by a failing state read remain in the output. Backend-kind
returns are not success indicators. This differs from TH10's Win32 return0.

## Compiler evidence and source examples

The canonical state82 and pop48 owners pass complete cold primary-source
PE/MAP/PDB comparison, with their one/zero decoded native fields and current
source/header/support/tool receipts. Each producer uses the actual maintained
joystick controller as its root, with the maintained helper sources, integrated
digit/highlight/sprite-binding owners and existing animation/polling support. Other rows retain complete rejected candidates;
matching Move's size does not grant exact credit. The page's complete table and
all native linkage fields remain declared. No invented register parameters,
address-byte source, synthetic production call paths or Oracle relaxation is used.

The page, assignment and page-change contexts still differ in argument/register
selection and optimization; the factory body and original
production TU context remain open. Push has no caller in this recovered page
and retains the ordinary source parameter boundary. Snapshot's ordinary
stack-parameter producer differs from the native ESI boundary. Private reviews,
full producer artifacts and reports are under `.analysis/menu-input/` and
`.analysis/input-lifetime/`.

```bash
scripts/repo-python scripts/test-menu-input.py
```

This actual VC9 i386 CRT-linked driver executes all eight maintained owners.
Examples cover stack save/saturation/restore, wrap/clamp/exclusions, timer lazy
initialization, unchanged and duplicate bindings, frame delays, simultaneous
navigation, first-button filtering, reload/save/cancel priority, all18 copied
bytes with adjacent canaries, and unknown states. Keyboard examples check
backend codes, clearing, API failure, S_FALSE, output canaries and replacement of
the global device between state-read and Acquire.

Factory, digit/highlight, sound, animation-event and button-poll service bodies
are explicit synthetic fixtures in this test; the controller, navigation,
assignment, timer and snapshot bodies are real sources. Test-only _USER32_
allows an explicit stdcall GetKeyboardState fixture; canonical profiles retain
the genuine DLL import. This source-semantic driver does not prove physical
controller behavior, original-game runtime equivalence or whole-product closure.


## Keyboard snapshot exact linked context (2026-12-11)

The prior 115-byte ordinary COFF body lacked the native ESI output
contract. The actual practice-stage selection owner (445FC0) and its
independent variable-buffer caller now provide the correct private
VC9 context. A separate fresh selected linked build with
MenuKeyboardSnapshot.cpp as primary accepts all 101 native bytes and
six external fields, including memset and GetKeyboardState. No source
assembly, padding, or artificial register interface is involved.


## Menu page setter exact in the main-page context

The real title main page supplies the independent page and state setter
calls used by the native 43EEE0 owner. The previous broad joystick-only
context is superseded by a separate selected cold primary
ConfigurationMenuState.cpp graph (actual TitleMainPage.cpp and its
independent caller). All 91 bytes and the time-scale linkage field
match strictly. No source changes to the timer or page setter were
required; the historical state-setter recipe is left intact.


## Selection stack push exact (2026-12-11)

The prior 63-byte push candidate loaded the incremented depth into
ECX before comparing it; an /Os trial shortened the candidate to 60
bytes but changed the clear and compare schedule. A natural
increment-and-clamp followed by exclusion-count clear restores VC9's
native 61-byte body, including the direct memory comparison and
clear before the conditional store. A separate fresh cold primary
MenuSelection.cpp context with the actual main page and independent
caller verifies all 61 bytes, zero external fields. The same-TU
pop/move historical graph was freshly rebuilt: pop48 remains strict
exact, move121 retains its previous 40 differences. The existing
menu input real-CRT fixture passes stack saturation and restoration,
movement, timer and keyboard tests after this source change.
No padding, forced register ABI or comparator changes.

The same smaller main-page receipt-bound graph also strictly verifies
PopMenuSelection (48 bytes, zero fields); its selected recipe now uses
that graph, avoiding a redundant joystick-only support build.
