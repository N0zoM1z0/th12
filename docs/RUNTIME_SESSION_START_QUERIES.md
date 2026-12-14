# Independent runtime session start queries

The native 004230C0 owner returns the signed mode at +74h of the
existing 78h RuntimeSessionStartView. The global query at 00423220
returns the complete 32-bit newSession word at MainRuntime+564h,
and 00423230 returns one when that word is zero, zero otherwise.
The field is used by the real session startup flow. These independent
entries have no extra null checks or storage writes. Their names
describe the physical contract, not recovered original nominal types.

All three spans have adjacent INT3 bytes, terminal RETs and respectively
two, two and four instructions. Full-image raw DWORD and executable
E8/E9 scans find no external entry or interior references. The actual
original standalone callers remain unknown. Fresh pinned VC9 /GL cold
primary comparisons match 4/4, 6/6 and 12/12 bytes with the private
EAX receiver and both real MainRuntime field bindings, no differences.

The real VC9 CRT fixture covers seven signed mode words and six global
word patterns, including extrema, and checks the complete session,
both guards and MainRuntime storage for preservation. No diagnostic
image or original game is executed.

    scripts/repo-python scripts/build-match-unit.py --unit get-runtime-session-start-mode --unit get-runtime-new-session-value --unit is-runtime-new-session-value-clear
    scripts/repo-python scripts/compare-linked-function.py --unit get-runtime-session-start-mode
    scripts/repo-python scripts/compare-linked-function.py --unit get-runtime-new-session-value
    scripts/repo-python scripts/compare-linked-function.py --unit is-runtime-new-session-value-clear
    scripts/repo-python scripts/test-runtime-session-start-queries.py
