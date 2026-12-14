# DirectInput device setup

TH12 now has complete natural source for DirectInput initialization, parent
release, device/object callbacks and both native availability wrappers. TH10's
`InputDirectInputInit`, `InputDirectInputDeviceEnum` and `InputDirectInputRange`
provided structural references; all TH12 offsets, branches, callbacks and
boundaries were independently reviewed. Original authorship, nominal C++ class
identity and production translation units remain indeterminate.

| Native entry | Owner | Native bytes | Retained candidate |
| --- | --- | ---: | --- |
| 004318F0 | ReleaseDirectInput8 | 23 | 28-byte linked frontier |
| 00451A60 | InitializeDirectInputDevices | 440 | 424-byte linked frontier |
| 00451C20 | InitializeInputDevicesAlternate | 79 | 74-byte linked frontier |
| 00451C70 | EnumerateJoystickDevice | 63 | Exact normal COFF |
| 00451CB0 | EnumerateJoystickAxis | 108 | 108 bytes, ten differences |
| 00451D20 | InitializeInputDevices | 79 | 74-byte linked frontier |

All six bodies have complete instruction/CFG/return and neighboring-boundary
review, with no external interior references. The callbacks and 00451C20 were
initial inventory gaps; their explicit read-only spans were reviewed without
creating Ghidra functions. Both 79-byte wrappers call 00451A60. The setup owner's
actual incoming paths therefore include 00451C2F as well as Ghidra's identified
00451D2F reference. The known main initializer calls 00451D20 at 0044F73A; no
entry reference or distinct runtime purpose has been established for 00451C20.
The latter is maintained as a separate physical duplicate, not inferred to be a
thread callback or a new runtime root.

## Setup and cleanup protocol

The partial receiver projects the existing MainRuntime root at 004CE8E8:
DirectInput8 +0C, keyboard +20, joystick +24 and configuration flags +200. Mask
08h of **configuration flags** disables setup and returns -1. This is distinct
from the runtime availability flags at +590. Instance and window are separate
native globals at 004CF3F8 and 004CF3F0; this owner does not call GetWindowLong.

DirectInput8Create uses version 800h. Failure clears the parent pointer and
appends the creation error. Keyboard creation failure conditionally releases
and clears the parent. Keyboard SetDataFormat failure releases/clears the
keyboard, then the parent. SetCooperativeLevel failure releases/clears the
keyboard and invokes the separate parent-release member. Cleanup rereads fields
after COM calls and tolerates those calls clearing the relevant pointers.
The cooperative flags are 16h for keyboard and 0Ah for joystick.

Successful keyboard setup calls Acquire but ignores its HRESULT, appends the
keyboard message, and invokes EnumDevices with class 4, null context and flags
1. If the receiver's joystick pointer is present, setup calls its data-format
and cooperative-level methods, sets the 2Ch-byte capability structure's size,
gets capabilities, resets the separate enumeration index to zero, enumerates
objects with flags zero, and appends the joystick message. All these joystick
HRESULTs and the EnumDevices result are ignored. The parent, keyboard and
joystick pointers are not held across unrelated COM calls when native reloads
are observed. Initialization returns zero even when these later operations fail.

The callback scans the one available joystick slot. If occupied, it returns
FALSE without another CreateDevice. If empty, it passes the device instance's
GUID at description+4 and the slot's address to CreateDevice, ignores the
HRESULT and returns TRUE **even after success**. The next callback stops once
the slot is populated. TH10's callback stopped immediately after successful
creation; that behavior was not copied into TH12.

The axis callback reads object.type at +18 and only handles types with either
low bit set. Its DIPROPRANGE has size24, header size16, object=type, how=2 and
signed limits -1000/+1000. It reads the joystick selected by the separate index
at 004CE8C8 and calls SetProperty with the native property identifier 4.
A negative HRESULT returns FALSE; skipped objects and success return TRUE.
The observed producer always selects index zero; no extra index validation or
multi-device support is asserted.

Both availability wrappers clear C00h, call setup, ignore its result, and then
replace bits 400h/800h from keyboard/joystick pointer presence. Other bits are
preserved. Existing nonnull pointers can therefore restore availability even
when configuration mask 08h disabled setup.

## Compiler boundary

The device callback passes a complete cold VC9 normal-COFF comparison, including
all three native relocations. The axis callback has the correct complete extent
but ten byte differences in temporary registers and call scheduling. Equal size
is not exact credit.

The retained linked producer includes both native wrapper bodies, real logging
support and normal callback support. Its root remains the known 00451D20 owner.
VC9 specializes setup/release to the fixed global MainRuntime address, removes
the receiver argument from wrapper calls and produces 424/28/74/74 bytes.
Native setup instead receives its receiver in EAX and the release member uses
ESI. Every owner is rejected by the complete-size guard. All 28 native setup
fields and seven fields per wrapper remain declared for future strict replay.
No private-register ABI, artificial call path or manufactured return is added.

A single-wrapper trial gives the same sizes. A member-function setup trial also
retains this global specialization. Those diagnostic variants receive no exact
credit. The final source retains both actual native bodies. Original production
TU/visibility and private calling-convention selection remain open. Private
reviews, compiler receipts and comparisons are under `.analysis/input-init/`.

## Source examples

```bash
scripts/repo-python scripts/test-directinput-setup.py
```

The actual VC9 i386 CRT-linked driver runs all six maintained bodies and the real
AppendLog source against synthetic stdcall COM/API fixtures. It checks each
fatal failure path, release order, fields cleared by COM calls, ignored later
HRESULTs, complete successful sequencing, one-slot continuation, GUID offset,
axis filtering/range/header/failure, both wrappers' availability masks and
idempotent parent release. SDK identity objects and data formats are synthetic
test values; no original game data or diagnostic execution anchors are used.

Standalone global declarations project fields within the native MainRuntime.
Fixtures explicitly mirror device pointers between these declarations and the
partial receiver. This does not establish same-storage aliases in a complete
product link. Original SDK data-format/GUID ownership, physical hardware,
original-game runtime equivalence and full product closure remain open.

### Retain the receiver-taking setup context

The availability-only producer specializes both setup and release to the
fixed runtime address. A separate selected producer enters the maintained
receiver-taking setup and the actual availability wrapper. The release
member now receives its owner in ESI, as in the target, with the complete
23-byte extent and zero differences. The selected release recipe has no
linked fields. This does not assert that setup or either wrapper matches;
their earlier independent diagnostic recipes are unchanged. The existing
real VC9 CRT setup and idempotent parent-release examples pass.

### Recover the two availability wrappers in the same owner graph

The receiver-taking setup graph also retains the two actual availability
wrappers as distinct PDB contributions. Both 00451C20 and 00451D20 now have
complete **79-byte** extents, all seven native linked fields and zero
differences on strict receipt-bound replay. The former remains a separate
physical duplicate with unknown incoming use. Neither is replaced by an
artificial argument setup or hand-written wrapper.

The 440-byte setup owner itself improves from 424 to **438** bytes. The
native EAX receiver and ESI saved owner are restored. The initial instance
load is sunk across the configuration test, keyboard SetDataFormat uses a
different call register, and the joystick gate uses a register test rather
than the native memory test followed by a reload. Strict size comparison
still rejects setup; its source fixture remains passing. The same selected
cold producer is reused for the two wrappers and the release member.

### Capture the instance before testing the configuration

The native setup loads the current instance between the configuration test
and its branch. Capturing the instance once at entry, before the C++ test,
restores that exact scheduling under VC9 without changing the API contract.
The selected cold owner remains 438/440 bytes with all 28 linked roles.
Only two instruction regions still differ: keyboard format call register
selection and the joystick presence test/reload. Explicit method-pointer
and slot-reference controls do not improve them and are not selected.
No volatile storage or register forcing was introduced.

The release owner and both availability wrappers replay again with zero
differences in the freshly built graph. An additional real CRT case
changes the instance and invokes setup/release on an independent owner
while checking that the runtime root's device slots remain untouched.
This is a source-context test, not evidence of an original extra caller.
