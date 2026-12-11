# Title replay slot scan

The complete 304-byte worker body at 00446560 reads the global title scene
at 004B4530. It loads fixed filenames `th12_%.2d.rpy` for numbers 1..25
into replay slots 0..24, checking the title flags at +5C18h after each
load. It then calls `_mkdir` and `_chdir` for the existing replay directory,
enumerates `th12_ud????.rpy` with the actual Win32 find APIs, and fills slots
25..74. Each user replay load occurs in the parent directory; enumeration
continues in the replay directory. The native body checks cancellation bit4
after each load and before FindNextFileA; it still enters the user scan
after a cancelled fixed scan. The handle is closed even when FindFirstFileA
returns INVALID_HANDLE_VALUE. The final parent-directory change and flags
update `(flags & ~4u) | 8` are unconditional. No extra validation, directory
restoration, or null-handle policy is invented. The two new string symbols
remain external data obligations, as do the existing directory/format symbols.

The source retains the actual LoadReplayMenuSlot implementation and its
replay/session lifetime providers in the bounded link. VC9 generates the
native aligned 18Ch frame, fixed-slot and user-slot loop shapes, and
flag accesses. The candidate is 301/native304 bytes; the compiler combines
the cdecl stack cleanup following `_mkdir` with the following `_chdir`
cleanup, shortening the owner by three bytes. All 21 linked fields are
bound in the read-only shifted-field diagnostic, not a strict acceptance.
The complete-extent comparison rejects, and no exact credit is claimed.
No game execution or malformed-file safety is asserted.

## Focused source execution

`scripts/test-title-replay-slot-scan.py` executes the maintained scan
against the real CRT and Win32 directory/find APIs inside a unique temporary
directory. A test-only replay-loader observation boundary records the
filename, caller directory, cancellation and returned slot identity; it
is not linked into the diagnostic comparison image. Cases cover no
matching files, a single user file, cancellation during the fixed scan
followed by the native user-scan attempt, and a 52-file fixture bounded
to 50 user slots. Fixed-slot order, the caller directory, untouched slots,
and the completion/clear-cancellation bits are checked. The fixture passes
and removes its files and directories. It does not execute the real replay
reader or establish native original-game runtime equivalence.
