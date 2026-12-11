# Pause record frame timing

The complete reviewed owner41CB70/257 is recovered in PauseRecordFrameTiming.cpp.
It uses the existing pause record timing singleton at4B43E0. The observed
fields are four-byte-aligned double last14h, consecutive over-rate count1Ch,
unsigned frames20h, double elapsed24h and limit2Ch, float rate34h. The latter
accumulators are consumed by the actual high-score insertion owner; original
nominal declaration and authorship remain open.

The actual frame clock supplies now; a backward clock resets the last sample.
On delta>=1, advance last by the delta, convert the unsigned count to a
float-rounded rate, store it, and increment the over-rate count only above65.
When the dialogue singleton exists and flag mask14h is clear, advance the
limit by60, and the elapsed accumulator by60 if rate>57, otherwise by rate.
Clear dialogue flag80h if present. Reset frames for each completed sample,
then always add the unsigned runtime frame-skip byte1E6h plus one. The
complete native return value is1. Native branch behavior and arithmetic
order remain unchanged.

Selected fresh cold build produces all257 bytes and all8 external fields,
zero differences through strict complete extent comparison. Actual clock
provider participates. No original runtime or whole-game closure claim.
