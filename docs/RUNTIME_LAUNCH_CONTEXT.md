# Runtime launch context and shortcut target reading

## Shortcut reader (004517A0)

The 274-byte helper takes a destination buffer and an ANSI shortcut path.
A null destination returns zero. Initialize COM, instantiate ShellLink
with CLSID_ShellLink and IID_IShellLinkA, then query IID_IPersistFile.
Allocate a MAX_PATH-wide-character path and convert using CP_ACP, load
the shortcut in read mode and request its target path and find data.
Return one for a successful GetPath. Release the temporary allocation
and the two acquired interfaces in order, and uninitialize COM.
The source preserves the native success/failure gates rather than
executing the resolved target or creating a shortcut during startup.

## Launch inspection (00451530)

The 344-byte cdecl owner is called by the maintained main runtime
loop. Set STARTUPINFOA.cb and clear the remaining 64 bytes. Read the
module filename, console title, and startup information into the two
261-byte buffers and startup structure. A missing startup title sets
input/runtime flag 40h; a present title clears it. Only a title which
passes FileExists and has a suffix enters the path comparison.
For a .lnk suffix (case insensitive), repeatedly read the original
startup shortcut into the title buffer until the resulting suffix
differs. For another suffix, copy the startup title directly. A
case-sensitive mismatch against the module path sets the existing
device creation refresh-override byte at main runtime +B30h. Return
zero for a nonnull runtime mutex and -1 otherwise.

This preserves the original valid-input assumptions: the native loop
does not check the shortcut reader's return or a null resulting suffix,
and it always retries the original title, rather than following a new
chain of shortcut names. This reconstruction is not a hardened
general-purpose path resolver. The main runtime's full allocation is
still a separate open obligation.

## Selected cold graph and bounded tests

The direct-helper probe initially generated 278/274 and 353/344-byte
owners. A common-exit source control produced 259/274 with all eleven
roles but a realigned frame. Retaining the original early-exit source
and the native sole launch-inspector caller gives 264/274, without the
extra stack realignment. The eleven native roles bind, with one extra
security-cookie check on the null path. The path argument remains
register-specialized instead of stacked. The inspector is 353/344 with
all eighteen linked roles (including the +B30h addend); its frame remains
realigned. Both complete cold comparisons reject extent. No exact
credit is claimed.

The focused real VC9 CRT/Win32/COM fixture creates a temporary test
shortcut to the fixture executable, verifies its target, deletes it,
and checks the failure and null-destination cases. The startup
inspector is exercised in two explicitly launched fixture children
whose startup titles are respectively the executable and a nonexistent
file. Both verify present-title bit clearing and mutex return values.
The fixture does not execute a shortcut, test malformed links, or write
the extended runtime tail; the differing-target override branch and
original-game runtime equivalence remain open.
