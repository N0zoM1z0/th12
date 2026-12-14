# Independent replay session construction and deletion

The 45-byte native owner at 0043AE50 constructs the eight cursor members
at +A8h with a 24h stride using their real constructor and destructor,
then clears the complete 2E0h replay object. It returns the original
storage pointer. The already maintained inline ReplaySessionView
constructor has precisely this contract; the full clear intentionally
overwrites the initialized cursor contents, including their self links.
There is no separate global publication or allocation.

The 18-byte owner at 0043B6D0 invokes the actual replay destructor
0043B450 with the original storage pointer, then calls scalar operator
delete and returns that original address. There is no null-receiver guard.
This is distinct from the conditional, void-returning menu-slot deletion
owner 0043B7C0.

Both complete spans (14 and 7 instructions) have terminal RETs and
preceding/following INT3 bytes. Full-image raw DWORD window and executable
E8/E9 scans find no entry or interior references. The original standalone
callers, nominal declarations and production provenance remain indeterminate.
The current factories and replay destructor corroborate the underlying
lifetime contract, not a call relationship to these independent entries.

## Candidate context

An initial placement-new wrapper compiled with /Ob1 /EHs introduces a
null check and a wrapper EH frame. The wrapper is not the native 45-byte
constructor and is not the selected exact owner. Use /Ob0 in the separate
constructor producer to emit the existing, actual inline C++ constructor
as a primary contribution; the symbol is ??0ReplaySessionView@@QAE@XZ.
Its private ESI receiver and return in EAX follow from the ordinary
placement-new caller. The complete 45-byte body and all four native
linked fields match strictly in a fresh cold VC9 producer.

The deleting entry selects /Ob1 /EHs and links the genuine replay
destructor, input lifetime and chain removal bodies. The /Ob0 control
instead gives a 21-byte deleting owner with an EAX receiver and a
different destructor ABI, so the two compilation contexts remain
separate. The /Ob1 cold deleting contribution matches all 18 bytes and
both linked fields. The historical inline constructor and the existing
factory and destructor recipes are unchanged. No fake ABI, assembly or
padding is used.

The actual CRT lifetime fixture now includes guarded placement
construction of the entire 2E0h object, preservation of the global
during construction, and exact pointer identity at the deleting entry.
Existing heap ownership, channel and cursor unlinking, conditional
global clearing, ten null deallocations and actual chain-removal
ordering remain checked. The full affected fixture passes. Neither the
diagnostic link image nor the original game was executed.

    scripts/repo-python scripts/build-match-unit.py --unit construct-replay-session-storage
    scripts/repo-python scripts/compare-linked-function.py --unit construct-replay-session-storage
    scripts/repo-python scripts/build-match-unit.py --unit delete-replay-session-storage
    scripts/repo-python scripts/compare-linked-function.py --unit delete-replay-session-storage
    scripts/repo-python scripts/test-replay-session-lifetime.py
