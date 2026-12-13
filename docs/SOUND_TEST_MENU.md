# Sound test menu

The physical Sound Test owner has three 0xD8 selection records at
34h, 10Ch and 1E4h, a worker at 10h, task links at 8h and Ch, and
state at 30h. The allocation size is 2BCh, as shown by 0043D7E0.
Native registration at 0043D655 and 0043D6A2 publishes the update
and draw adapters at priorities 7 and 68 respectively. Original nominal
class and authorship remain indeterminate.

## Update and drawing

The complete 376-byte worker at 0043D870 initializes two choices and
60 sound indices in state zero, then falls through to state one. It
captures the current choice as previous before applying pressed or
repeat bits 20h and 10h. The sound choice captures its previous index
before applying 80h and 40h. Confirmation uses pressed mask 80001h,
and the separate stop request uses pressed mask 102h. The quit choice
selects runtime mode 3 or 2 according to flag 2000h. Other states
return one without changes. Keep the native independent input reads,
including those following calls to the selection and sound providers.

The complete 208-byte worker at 0043D9F0 always queues the heading
with the small-font formatter. State one additionally queues the
sound number at (42,16), Quit at (42,26), and the cursor at
(32,16+10*choice). All positions have Z zero. Only this path restores
white. The Quit and cursor strings share the existing script-viewer
data roles. The 0043DAD0 fastcall adapter forwards the worker result.

Selected independent cold primary graphs give **208/208 exact** for
drawing, with all 19 fields and zero differences, and **10/10 exact**
for its registered adapter, with its sole direct call bound. Splitting
the initial heading vector from the scoped state-one vector and using
the native single-case switch recovers the six missing bytes. The update
starts at 323/376 with six folded input reads; the selected explicit
live volatile input reads and three-way selection initialization give
381/376 and all 19 native roles. Strict extent rejects. The update
adapter is 10/7 because the compiler selects ESI rather than the
native private EAX worker input. No exact credit for either update owner.

The real-CRT fixture links the actual text queue/formatter, selection
movement, and sound enqueue/stop producers. It checks heading-only
and complete drawings, all four text positions and font stamping,
both choice rows, initialization, input repeat and wrap, sound
enqueue/stop, pressed-only confirmation, both exit modes, and an
unhandled state. The worker and chain storage are physical test inputs
without invoking an unsourced lifetime; the two shared string values
are fixture definitions. The actual constructor, registration and
destructor are separate restoration obligations.
