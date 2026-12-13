# Indexed and read-only keyboard polling

The complete native owners at 00463260--004635C2 (867 bytes) and
004635D0--00463908 (825 bytes) are adjacent to the existing exact
888-byte global polling function. A complete linear instruction
decode, terminal returns, CC separators, full-text relative interior
scan and raw image absolute interior scan establish both boundaries.
No incoming caller was identified; original names and archive
provenance remain open.

Both functions use the same virtual-key and DirectInput scan-code
button mappings as the existing keyboard poll, except that neither
includes the high F10 button bit 800000h (virtual key 79h or DIK 44h).
The shared inline mapping therefore retains that input only in the
existing global poll. If keyboard polling is disabled, use a zero
keyboard mask. The Win32 path ignores GetKeyboardState's return.
The DirectInput path accepts only a zero result; on the special
input-lost status or any other nonzero result, acquire the reloaded
keyboard device and keep a zero keyboard mask. Every path merges
the existing joystick input.

The read-only owner returns that combined mask without publishing
the input state or running its repeat service. The indexed owner
first forms the physical address of the state slot at 004D48B8 plus
index times 148h. Publish its previous/current fields and call the
actual 00465440 repeat/edge provider for that same slot. The observed
130h InputStateView is unchanged; the additional 18h per slot is an
opaque stride projection, not an allocation-size or valid-index claim.

The original 888-byte normal COFF owner remains exact after extraction
of the inline key mapping, with all thirteen relocations. The selected
read-only variant has the complete **825/825 exact** normal COFF body
and all eight relocations with zero differences. The indexed variant
first produced 900 bytes when the F10 mapping was incorrectly retained;
excluding it and using a physical byte-stride expression yields
**867/867**, all ten relocation roles, with 174 normalized differing
bytes confined to the prologue and early virtual-key scheduling.
Strict relocation comparison rejects the shifted early fields. The
alternative typed-array projection gave 866 bytes and was not selected.
No exact credit for the indexed owner.

The real VC9 CRT fixture executes all three maintained polling owners,
actual joystick merge and actual repeat/edge service, with observed
Win32 keyboard/WinMM and DirectInput method boundaries. It checks
high-bit mapping and F10 exclusion/inclusion, read-only preservation
of every state slot, indexed publication, repeat thresholds, neighboring
slot and opaque-tail sentinels, both keyboard backends, nonzero status,
device replacement before Acquire, and the disabled-keyboard joystick
merge. The fixture's three-slot storage is test-only. Separate large
caller graphs that include the original poll have not been rebuilt.
No original-game runtime equivalence or product linkage is claimed.
