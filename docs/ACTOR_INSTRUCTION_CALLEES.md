# Actor instruction direct-callee register

This is the scoped dependency register for the complete 4154D0/17,740 owner.
Canonical native code through RET has 74 distinct direct targets at 486 call
sites, including the security-cookie check at 419648. Indirect virtual calls
and Win32 IAT calls are separate obligations; this is not the complete product
call graph. Native entries and extents were checked against the current function
ledger, and source paths were rejoined to that ledger during the cleanup handoff.

Use [the instruction contracts and dependency order](ACTOR_INSTRUCTIONS.md) to
select the next package. A source path means a maintained body exists; it does
not imply exactness or a closed runtime gate. Current exact acceptance belongs
to `config/matches.csv`. Pending ownership labels below are review leads, not
invented nominal classes or signatures.

| Native entry | Bytes | Sites | First call | Maintained source / pending role |
| --- | ---: | ---: | --- | --- |
| 00402410 | 62 | 1 | 00415618 | [SelectActorInstructionCamera](../src/SecondaryInstructionPresentation.cpp) |
| 00402F20 | 21 | 1 | 004194E0 | [DeleteActorInstructionMeshScalar](../src/SecondaryInstructionPresentation.cpp) |
| 004055D0 | 113 | 1 | 00419597 | [SeekStageScriptMarker](../src/StageScriptSeek.cpp) |
| 004061B0 | 20 | 2 | 00419524 | [ConstructActorInstructionAngle](../src/SecondaryInstructionPresentation.cpp) |
| 00406340 | 52 | 2 | 00416823 | [ResetAnimationVectorTweenTime](../src/AnimationVmTimers.cpp) |
| 004067E0 | 59 | 3 | 00417B5E | [SetStageTimer](../src/StageTween.cpp) |
| 004088C0 | 34 | 1 | 00419440 | [SecondaryScriptAtan2](../src/SecondaryScriptMath.cpp) |
| 00408910 | 32 | 3 | 00416A7E | [SetActorInstructionMotionAngle](../src/SecondaryInstructionPresentation.cpp) |
| 00409310 | 63 | 4 | 004175E2 | [ActorInstructionRandomAngle](../src/SecondaryInstructionPresentation.cpp) |
| 0040B5E0 | 136 | 1 | 00417E6B | [EmitSessionActorRecords](../src/SessionActorEmission.cpp); full132/136, nonexact; actual recursive providers supplied |
| 0040CAA0 | 312 | 4 | 0041908F | [CleanupSessionActorRecordsInCircle](../src/SessionActorRecordArea.cpp) |
| 0040CF60 | 717 | 2 | 004187B1 | [MarkSessionActorRecordsInRectangle](../src/SessionActorRecordArea.cpp) |
| 0040E060 | 1400 | 1 | 00418942 | Supplied: SessionDistortionStart.cpp; full1264/1400, nonexact |
| 0040E5E0 | 321 | 1 | 00418975 | [EndSessionDistortion](../src/SessionDistortionEnd.cpp) |
| 0040E730 | 41 | 1 | 00415AF4 | [SessionScoreView::AddRawScore](../src/SessionScore.cpp) |
| 0040FF10 | 267 | 1 | 0041956F | [ConstructStageScriptMesh](../src/StageSceneMeshConstruction.cpp) |
| 00412100 | 52 | 1 | 00417A2E | [EmitSecondaryDrops](../src/SecondaryDropEmission.cpp) |
| 004124E0 | 21 | 1 | 00417AF1 | [SetSecondaryHostFlag03C](../src/SecondaryMasterAccessors.cpp) |
| 00412500 | 42 | 1 | 004195DF | [SecondaryActorIdExists](../src/SecondaryActorLookup.cpp) |
| 00412530 | 39 | 1 | 004195FF | [FindSecondaryActorById](../src/SecondaryActorLookup.cpp) |
| 004126F0 | 26 | 5 | 00417864 | [SetActorInstructionHostPair](../src/SecondaryInstructionHosts.cpp) |
| 00412720 | 18 | 1 | 0041884F | [ReadActorInstructionRetentionValue](../src/SecondaryInstructionHosts.cpp) |
| 004127B0 | 29 | 1 | 00418994 | [ReleaseActorInstructionDistortion](../src/SecondaryInstructionHosts.cpp) |
| 004128E0 | 28 | 1 | 00418B67 | [ConstructActorInstructionRecord208](../src/SecondaryInstructionRecords.cpp) |
| 00412900 | 27 | 1 | 00418FAC | [SetSessionInstructionObjectVector](../src/SecondaryInstructionRecords.cpp) |
| 00412960 | 34 | 8 | 00418EC8 | [FindSessionInstructionObject](../src/SecondaryInstructionHosts.cpp) |
| 00412990 | 582 | 4 | 004156DC | [CreateSecondaryActor](../src/SecondaryActorFactory.cpp) |
| 00413700 | 306 | 7 | 00416655 | [UpdateSecondaryActorPosition](../src/SecondaryActorPosition.cpp) |
| 00414C60 | 350 | 1 | 00418833 | [RequestSecondaryMasterActorCleanup](../src/SecondaryMasterCleanup.cpp) |
| 00414DC0 | 369 | 1 | 00417B8C | [RequestSecondaryActorsByScriptCleanup](../src/SecondaryScriptCleanup.cpp) |
| 0041A680 | 32 | 1 | 00418784 | [SetSecondaryActorThresholdScripts](../src/SecondaryInstructionRecords.cpp) |
| 0041A900 | 16 | 117 | 004173AC | [ActorReadIntArgument](../src/SecondaryActorArguments.cpp) |
| 0041A910 | 61 | 9 | 00417BAD | [ActorIntDestination](../src/SecondaryActorArguments.cpp) |
| 0041A950 | 14 | 42 | 0041823C | [ActorReadFloatArgument](../src/SecondaryActorArguments.cpp) |
| 0041A960 | 14 | 9 | 0041917F | [ActorFloatDestination](../src/SecondaryActorArguments.cpp) |
| 0041A970 | 49 | 15 | 00415684 | [ActorResolveIntArgument](../src/SecondaryActorArguments.cpp) |
| 0041A9B0 | 57 | 13 | 004155A5 | [ActorResolveFloatArgument](../src/SecondaryActorArguments.cpp) |
| 0041C300 | 19 | 4 | 004173EC | [ResetActorPairControl1](../src/SecondaryActorInstructionSetup.cpp) |
| 0041C320 | 19 | 4 | 004173F3 | [ResetActorPairControl2](../src/SecondaryActorInstructionSetup.cpp) |
| 0041C350 | 52 | 7 | 00416CF8 | [ResetActorPairTweenTime](../src/SecondaryActorInstructionSetup.cpp) |
| 0041C550 | 19 | 1 | 00419165 | [SetActorInstructionSetting](../src/SecondaryActorInstructionSetup.cpp) |
| 0041C580 | 30 | 1 | 00417F55 | [ActorInstructionPair::SetPolar](../src/SecondaryActorInstructionSetup.cpp) |
| 0041C5E0 | 23 | 1 | 004171BE | [SetSecondaryMotionTilt](../src/SecondaryActorInstructionSetup.cpp) |
| 0041C6A0 | 181 | 6 | 00415B82 | [CreateActorAnimationVmId](../src/SecondaryActorAnimation.cpp) |
| 0041FBE0 | 180 | 1 | 0041881E | [SelectSessionRetainedAnimation](../src/SessionRetainedAnimationConstruction.cpp) |
| 00421740 | 55 | 1 | 00415D0D | [PublishActorInstructionHostAnimation](../src/SecondaryInstructionUi.cpp) |
| 00422C40 | 69 | 1 | 0041620D | [CacheActorInstructionPosition](../src/SecondaryInstructionUi.cpp) |
| 00428450 | 208 | 3 | 00418B56 | [CreateSessionLaser](../src/SessionLaserFactory.cpp) |
| 00428670 | 121 | 1 | 00419387 | [ResetAndTransitionSessionObjects](../src/SessionObjectListServices.cpp) |
| 004286F0 | 95 | 4 | 004190A0 | [ApplyAreaToSessionObjects](../src/SessionObjectAreaService.cpp) |
| 00428750 | 47 | 2 | 004187BB | [TransitionSessionObjects](../src/SessionObjectListServices.cpp) |
| 0043E250 | 225 | 1 | 00415B01 | [PublishActorInstructionPopup](../src/SecondaryInstructionUi.cpp) |
| 004529A0 | 85 | 1 | 00418809 | [CreateStageTransition](../src/SceneTransitionCreation.cpp) |
| 00453E20 | 164 | 1 | 004187D5 | [QueuePositionedSound](../src/SoundEffectEnqueue.cpp) |
| 00454D10 | 223 | 4 | 00415DF0 | [BindSceneAnimationScript](../src/SceneAnimationScriptBinding.cpp) |
| 00461250 | 123 | 1 | 00415FE6 | [PublishSceneVmPrimaryBack](../src/SceneAnimationPublishing.cpp) |
| 004612D0 | 118 | 3 | 00415DF9 | [PublishSceneVmPrimaryFront](../src/SceneAnimationPublishing.cpp) |
| 004615A0 | 369 | 1 | 00416022 | [CreateSceneAnimationVmId](../src/SceneAnimationFactory.cpp) |
| 00461970 | 102 | 1 | 004164B5 | [SignalSecondaryAnimationEvent](../src/AnimationVmEvents.cpp) |
| 00461A70 | 66 | 5 | 00415B3C | [ReleaseSecondaryAnimation](../src/AnimationVmBindingOps.cpp) |
| 00461C50 | 21 | 7 | 00415BB4 | [ClearMissingAnimationId](../src/AnimationVmBindingOps.cpp) |
| 00461D40 | 64 | 1 | 004179A2 | [SetSecondaryAnimationFlagBit1](../src/AnimationVmFlagBit.cpp) |
| 00461D80 | 64 | 3 | 00415BE7 | [ClearSecondaryAnimationFlagBit1](../src/AnimationVmFlagBit.cpp) |
| 004621C0 | 200 | 5 | 00415D75 | [AllocateSceneAnimationVm](../src/SceneAnimationPool.cpp) |
| 004643D0 | 105 | 2 | 00417655 | [RandomNext16](../src/Random.cpp) |
| 004646E0 | 145 | 8 | 00416A51 | [NormalizeAngle](../src/AngleMath.cpp) |
| 00464EB0 | 202 | 5 | 00416DF0 | [RecomposeSecondaryMotion](../src/SecondaryMotion.cpp) |
| 00468E20 | 146 | 48 | 00415A65 | [ReadSecondaryIntArgument](../src/SecondaryScriptValues.cpp) |
| 00468EC0 | 175 | 70 | 00415C1F | [ReadSecondaryFloatArgument](../src/SecondaryScriptValues.cpp) |
| 004690B0 | 89 | 1 | 00417C4C | [SecondaryFloatDestination](../src/SecondaryScriptValues.cpp) |
| 0046C6D4 | 6 | 1 | 0041563E | SDK thunk: D3DXVec3Project |
| 0046C932 | 15 | 1 | 00419648 | VC9 security-cookie check |
| 0046C9EA | 101 | 1 | 0041954F | VC9 operator new |
| 00477420 | 122 | 9 | 0041557A | CRT memset |

Recreate selected analysis under `.analysis/` using the local read-only Ghidra
frontend. Historical callee JSON and decompiler hypotheses were discarded after
their useful contracts and this register were retained. Do not reuse stale
source-presence snapshots or infer source/ABI from Ghidra names.
