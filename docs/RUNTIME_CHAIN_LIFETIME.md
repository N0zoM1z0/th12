# Runtime chain manager lifetime

The complete reviewed list cleanup462740/106 and normal-path manager
release44F200/127 are supplied in RuntimeChainLifetime.cpp. The latter
is the actual main loop44FB7F destructor call before storage release.
ClearRuntimeChainList starts at the specified sentinel's next pointer,
captures each element and next link before removal, and skips null
payloads. For each nonnull element conditionally lock critical section0,
invoke actual UnregisterChainElement with the captured manager, then
reread the live flag for unlock. No unconditional lock or extra reset.
The fresh selected cold contribution is exactly106 bytes, all9 external
fields replay with zero differences. The native EAX head, stack manager
and RET4 emerge from the genuine independent caller context.

DestroyRuntimeChainManager stops the runtime worker at7F0h, sets pause1,
executes actual update-chain dispatch, clears both lists, and resets the
three callback words of draw then update heads. The maintained ordinary
function expresses the native normal path; original destructor nominal
class/member declarations and exceptional unwind are not recovered.
Cold63/native127 bytes; original parent EH handler and compiler state
frame absent, update-chain ABI differs. No exact credit or exceptional
path equivalence claim. Both real chain service bodies and worker stop
are linked. No source padding or assembly.

The actual frame-call context experiments captured the enter import and
used local volatile count/next reads, giving356/native352 bytes for the
update dispatcher but retaining its stack receiver; removing the
independent manager caller specialized it to a global and lost one
field from each frame caller. All trial edits were reverted. The existing
update and exact draw sources remain unchanged.
