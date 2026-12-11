# Session host suspension and display refresh

The complete reviewed owner41D560/1108 is supplied in
SessionHostSuspend.cpp. Both existing ScriptViewerUpdate and
RuntimeSessionUpdate invoke the maintained SuspendScriptViewerHost symbol.
The actual host is the singleton at4B43E4, with existing 6D50h storage;
independent physical settings/runtime/ID projections avoid changing the
nominal class or assuming original field names. The animation ID at6CBCh
is distinct from the adjacent timer at6CC0h.

Pause each non-null chain at8h,Ch,6CD4h; create the initial script0 ID
at6CBCh only if absent. If the first embedded VM flag1 is clear, bind
script13..20 and21..28 in the two eight-VM banks, scripts3/4 in the ASCII
paired bank and scripts4Fh/50h in the four auxiliary VMs. Deliver events
7/8/9 and execute the actual VM interpreter, then deliver three settings
events (low signed16 of value+10) using the observed auxiliary index+1
and subsequent wrap at4 back to1. Notify the actual callback before storing
the event and running the VM. Update both lives/bombs through the real
counter services.

When runtime mode differs from8 and resource flag20h is clear, publish
script1 from the retained file. Otherwise the flag20h arm performs the
actual lock9/allocation/zero-offset/bind script4Dh/primary-back publication
sequence. Always bind the final embedded VM to ASCII script0. The stage1
conditional checks dialogue word74h and settings word84h before script33h.
The runtime word564h selects the optional difficulty+40h ID at6CA4h;
always publish difficulty+45h to6CA8h. Native event3 is delivered to6CA4h
both times, not the newly published second ID. Clear cleanupState6CF4h
last. Native unchecked pointers and index bounds are preserved.

Fresh selected VC9 cold build produced1071/native1108 bytes. All53 native
external fields are represented and all53 candidate fields role-bind to
actual globals, CRT/Win32 or maintained function symbols; normalized
shifted positional diagnostic949 differing positions. Strict complete
extent comparison rejects. Actual interpreter, script binding, counters,
VM allocation/publication, lookup and event owners are linked, with deeper
unresolved diagnostic dependencies. No original runtime or exactness claim,
no assembly or artificial padding.


## Focused source execution

`scripts/test-session-host-suspend.py` builds the actual maintained host
owner and counter, VM reset, binding, allocation, publication, lookup and
event services with the pinned VC9 i386 CRT. The lower animation interpreter
is a test-only observation boundary; it records execution and installs
a callback to observe the real notify-before-store order. No production
source substitutes that interpreter. The fixture exercises initial ID
creation, all 22 embedded VM bindings, three fixed and three rotated
auxiliary events, lives/bombs refresh, retained-file script1, flag20h
script4Dh publication, stage1 script33h, difficulty IDs and the repeated
event3 to6CA4h, final ASCII binding, active-bank bypass and absent chain.
The third call checks mode8 without flag20h. All twelve critical depths
balance, real primary VM IDs and event ordering are checked. The source
fixture passes; it does not prove actual script execution, the original
game runtime, or whole-product closure.
