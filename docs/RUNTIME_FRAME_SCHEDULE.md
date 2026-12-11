# Runtime frame scheduling

Complete reviewed owners450080/337,4503F0/397 and450600/286 are
supplied in RuntimeFrameSchedule.cpp. Their actual direct calls are
44F881,44F8AA and44F89E respectively, within the larger unsourced
frame-loop owner. Physical projections retain the signed draw-counter
byte14h, double frame start40h, previous clock48h, next tick50h,
runtime frame-skip byte1E6h, worker7F0h, processing time9B8h and options
B40h. Original nominal type, authorship and complete allocation are open.

The common update path flushes the real render batch, selects camera1,
applies it, sets its viewport and active index, then invokes the actual
update-chain manager. Status0 stops the real runtime worker and returns1;
status-1 stops it and returns2. Otherwise increment the signed byte draw
counter and draw when it reaches the unsigned frame-skip setting plus1.
The draw path calls actual BeginScene, buffer reset, fog state FFh and
DisableRuntimeFog, draw-chain dispatch, render flush, SetTexture(0,0),
EndScene, resets the counter and invokes the appropriate present owner.
The adaptive path optionally advances nextTick by1/60 until it reaches
start when option10h is set. The fixed path samples the clock, resets
nextTick on backwards time, sleeps1ms when the remaining delta is at
least1.5ms, and only performs the update/draw path when start exceeds
nextTick. The paced path always updates. Each completed processing
path stores actual clock minus start in the runtime processing cell.
Native status mapping and unchecked timing/receiver semantics retained.

Selected cold graph uses the actual chain dispatch/removal, camera,
worker stop, render reset/flush, fog, clock and all three present bodies.
Deeper present dependencies remain diagnostic anchors, not a runnable
product. All three candidate extents are one byte longer than native;
30/30,33/33 and28/28 external fields bind. Shifted positional diagnostics
are199,196 and191 respectively. Native ExecuteUpdateChain uses an EBX
receiver; current real callee uses a stack argument, causing the extra
push and different saved register/epilogue. Strict extent rejects all
three; no exact credit or original runtime parity claim. No assembly or
artificial padding.
