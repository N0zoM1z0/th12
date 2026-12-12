#!/usr/bin/env python3
"""Run bounded source-semantic examples with the pinned VC9 i386 compiler.

This executable contains the maintained sources, real CRT and synthetic test
inputs. Six unexercised SDK math entrypoints fail immediately if called.
It has no diagnostic address anchors or game files. It does not prove
original-game runtime equivalence, malformed-input safety or portability.
"""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/animation-vm-execution'
    directory.mkdir(parents=True, exist_ok=True)
    sources = [
        'src/AnimationVmExecution.cpp',
        'src/AnimationVmArguments.cpp',
        'src/AnimationVmTimers.cpp',
        'src/AnimationVmTweenSetup.cpp',
        'src/AnimationTween.cpp',
        'src/StageTween.cpp',
        'src/StageEasing.cpp',
        'src/StageTimerOffset.cpp',
        'src/AnimationRandom.cpp',
        'src/Random.cpp',
        'src/SecondaryScriptMath.cpp',
        'src/CameraMath.cpp',
        'src/AngleMath.cpp',
        'src/AnimationSpriteBinding.cpp',
        'src/AnimationDrawingMath.cpp',
        'src/AnimationGeometryMode.cpp',
        'src/AnimationGeometry.cpp',
        'src/AnimationVmRotation.cpp',
        'src/AnimationVmPolar.cpp',
        'src/GeneratedAnimation.cpp',
        'src/GeneratedAnimationPolar.cpp',
        'src/SceneAnimationVmDrawing.cpp',
        'src/SceneAnimationRelations.cpp',
        'src/SceneAnimationPool.cpp',
        'src/SceneAnimationVm.cpp',
        'src/SceneAnimationScriptBinding.cpp',
        'src/SceneAnimationPreservingBinding.cpp',
        'src/LaserLineSprite.cpp',
        'src/LaserLineInitialization.cpp',
        'src/LaserCurveSprite.cpp',
        'src/SceneAnimationPublishing.cpp',
        'src/SecondaryActorAnimation.cpp',
        'src/SecondaryInstructionUi.cpp',
        'src/SceneAnimationFactory.cpp',
        'src/SecondaryMasterCleanup.cpp',
        'src/SecondaryScriptCleanup.cpp',
        'src/SessionScore.cpp',
        'src/SessionDistortionEnd.cpp',
        'src/SessionHostEvents.cpp',
        'src/AnimationVmFlagBit.cpp',
        'src/AnimationVmEvents.cpp',
        'src/SessionActorRecordCleanup.cpp',
        'src/SessionActorRecordTransition.cpp',
        'src/SessionActorRecordArea.cpp',
        'src/SessionActorEmission.cpp',
        'src/SessionActorEmissionRequest.cpp',
        'src/SessionActorRecordPolar.cpp',
        'src/SessionActorRecordSprite.cpp',
        'src/SecondaryActorGeometry.cpp',
        'src/SecondaryActorArea.cpp',
        'src/SecondaryCounter.cpp',
        'src/SessionRetainedAnimationConstruction.cpp',
        'src/SessionObjectTransition.cpp',
        'src/LaserCurveArea.cpp',
        'src/SessionObjectListServices.cpp',
        'src/SessionObjectGeometry.cpp',
        'src/SessionObjectPolar.cpp',
        'src/SecondaryItemFactory.cpp',
        'src/SecondaryDropMath.cpp',
        'src/SoundEffectEnqueue.cpp',
        'src/SessionRetention.cpp',
        'src/AnimationDocumentDestructor.cpp',
        'src/AnimationDocumentMark.cpp',
        'src/SecondaryActorInstructionSetup.cpp',
        'src/AnimationVmBindingOps.cpp',
        'src/AnimationVmLookup.cpp',
        'src/AnimationDrawState.cpp',
        'src/RenderBatch.cpp',
        'src/ScenePrimitiveRectangles.cpp',
        'src/ScenePrimitiveCircles.cpp',
        'src/ScenePrimitivePolar.cpp',
        'src/SceneAnimationWorldState.cpp',
        'src/AnimationVmDraw.cpp',
        'src/SceneAnimationDrawWrappers.cpp',
        'src/RuntimeFog.cpp',
        'src/RuntimeFogEnable.cpp',
        'src/SceneAnimationWorldDraw.cpp',
        'src/AnimationFoggedProjected.cpp',
        'src/AnimationFoggedBillboard.cpp',
        'src/ProjectedAnimationTransform.cpp',
        'src/AnimationBillboardQuad.cpp',
        'tests/animation-vm-execution.cpp',
        'tests/session-actor-emission.cpp',
    ]
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, output, ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc'])
        objects.append(output)
    executable = directory / 'animation-vm-execution.exe'
    executable.unlink(missing_ok=True)
    msvc = linker.parents[2]
    command = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine'),
               str(linker), '/nologo', '/subsystem:console', '/machine:x86', '/incremental:no',
               '/out:' + windows_path(executable, environment),
               '/libpath:' + windows_path(msvc / 'VC/lib', environment),
               '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
               *[windows_path(obj, environment) for obj in objects], 'kernel32.lib', '/OPT:REF']
    linked = run(command, environment=environment)
    (directory / 'link.log').write_text(linked.stdout)
    if linked.returncode:
        raise RuntimeError('source-semantic executable link failed: ' + linked.stdout)
    PEImage(executable)  # Verifies actual PE32/i386 before executing owned code.
    # Use TH12's separate runtime prefix; this is an actual CRT-linked program.
    runtime = environment.copy()
    runtime['TH12_WINEPREFIX'] = str(ROOT / '.tools/wineprefix-runtime')
    runtime['WINEPREFIX'] = runtime['TH12_WINEPREFIX']
    completed = run([str(ROOT / 'scripts/run-headless-wine.sh'),
                     os.environ.get('WINE', 'wine'), str(executable)], environment=runtime)
    (directory / 'run.log').write_text(completed.stdout)
    if completed.returncode:
        raise RuntimeError('source-semantic examples failed: ' + completed.stdout)
    print('animation VM execution source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
