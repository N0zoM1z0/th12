# Stage execution — R03 C2 entry obligations

R03 C1 now supplies actual render-target lifetime, baseline device state and
surface capture with real file binding/VM execution. Stage source owners already
exist, but their focused drivers still replace some owned acquisition, VM,
transition, mesh or drawing providers. Preserve those narrow observations and
close the actual dependencies before accepting a Stage execution source gate.

## Correct the transition contract before integration

Native DrawStageSceneStorage calls 4529A0 at 40391D with **six** stack words:
`(3,30,0,0,0,11)`. Complete factory `4529A0..4529F4` owns 85 bytes and returns
with RET18h. It allocates 44h bytes, initializes the embedded timer's flag,
clears the complete object, sets object flag two and forwards the receiver plus
all six words to 452A60. Allocation failure returns null. This is native evidence
for a real sixth argument, not permission to add an unused ABI parameter.

The maintained Stage header/caller currently declare/pass five words and its
synthetic transition fixture follows that incomplete declaration. They need a
coherent correction before actual transition integration. Update the source
call, header, fixtures and binding symbols together, then cold-compare selected
affected Stage owners. The earlier five-word source examples do not validate
the native transition contract.

The complete initializer `452A60..452EF3` owns 1172 bytes including its nine-cell
switch tail at 452ED0. It registers actual update/draw callbacks using the
existing chain services. Its sixth forwarded factory word feeds draw priority:
after tracking the initializer's pushes, `[esp+2C]` at 452E01 is that word and
is passed to AddToDrawChain at 452E12. Stage's observed value is eleven.
Review the other words and all callback owners before assigning their final
types/names or writing the initializer. Invalid modes do not gain a fabricated
safe fallback. Linear decoding of the private table is not executable CFG proof.

## Dependency order

1. Review the complete transition factory/initializer/callback closure. Correct
   the six-word Stage consumer and reconstruct lower transition owners using
   actual chains and rendering helpers before opening the transition path.
2. Integrate Stage script/object/mesh update with actual R02 interpretation,
   factory/binding and generated vertices, retaining the runtime camera alias.
3. Integrate actual culling, layer traversal, perspective/camera, fog/state and
   R03 drawing. Exercise the native transition branch as well as ordinary draw,
   overlay and retained-mesh paths; null fixtures cannot close those obligations.
4. Close acquisition/init/teardown against their actual resource and animation
   providers, preserving the reviewed source-cache, slot and destruction rules.

Keep complete native comparisons, exact codegen, the scoped source gate, native
product and original/reconstructed runtime separate. Conditional timing/record
providers still belong to R05/R07 before full frame closure in R08.
