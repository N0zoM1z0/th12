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

## Construction, registration and destruction

The complete 2BCh owner now has its actual constructor-bearing fields
and lifetime in SoundTestMenuLifetime.cpp. Its ordinary worker and
selection constructors run before the native whole-owner clear.
Set stateFlags bit 1 and publish the singleton. Registration selects
the first host asset table, zeros both stage variants, allocates the
two 24h chain nodes, installs the actual update and drawing callbacks
with priorities 7 and 68, and publishes their links on the owner.
The factory allocates the owner, calls its constructor and registration,
and destroys/frees the owner on nonzero registration result.

Destruction captures each chain element and the current chain manager
independently, unregisters under the native optional critical section,
clears the singleton, requests the immediate stop-all-sounds path,
and runs the real embedded worker destructor. The original enclosing
main-loop call site and the adjacent compiler-generated deletion
helpers remain open; do not invent an incoming factory edge.

The selected cold primary graph uses the previously established
RuntimeWorkerLifetime /Ob2 and /EHsc support profile, the actual
worker-stop and chain services, and independent variable chain
registration/removal operands. This restores the native inline worker
construction and the separate constructor/registration/destruction
conventions. The complete constructor is 142/142 with all three
linked fields, but has 14 differing bytes in the selection store
schedule. RegisterTasks is **195/195 exact** with ten linked fields;
the destructor is **260/260 exact** with 25 linked fields including
the compiler-generated EH handler; the factory is **68/68 exact**
with five linked fields. Strict cold replay confirms zero differences
for those three owners. Initial graph controls gave 131/142, 175/195,
268/260 and 69/68 respectively; no extra base constructor remains.

The extended real-CRT fixture runs actual creation, update and draw
chain dispatch, and deletion in both lock modes. It verifies the
owner publication, initial fields, priorities and contexts, stage
reset, four queued text requests, removal of both chain nodes,
balanced lock depth, singleton clearing, and all 60 stop-state
records. The test worker has no live thread. The two previously
exact drawing owners were cold rebuilt after adding the lifetime
declarations and both remain exact. The update and its adapter
were also cold rebuilt and retain nonexact status.
