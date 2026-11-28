#!/usr/bin/env python3
"""Run bounded source-semantic examples with the pinned VC9 i386 compiler.

This executable contains the maintained sources, real CRT and synthetic test
inputs. SDK math exports forward to Wine d3dx9_40. It has no diagnostic address
anchors or game files. It does not prove
original-game runtime equivalence, malformed-input safety or portability.
"""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/secondary-effect-factory'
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
        'src/SceneAnimationPublishing.cpp',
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
        'src/SceneAnimationFactory.cpp',
        'src/SceneAnimationRemoval.cpp',
        'src/StageSceneMeshConstruction.cpp',
        'src/StageSceneMeshRow.cpp',
        'src/StageSceneMeshPublication.cpp',
        'src/VmBindings.cpp',
        'src/SecondaryEffectList.cpp',
        'src/SecondaryTrailEffect.cpp',
        'src/SecondaryTrailUpdate.cpp',
        'src/SecondaryTrailPolar.cpp',
        'src/SecondaryTrailDrawing.cpp',
        'src/SecondaryTrailCallbacks.cpp',
        'src/SecondaryEffectFactory.cpp',
        'src/SecondaryPulseEffect.cpp',
        'src/SecondaryPulseUpdate.cpp',
        'src/SecondaryPulseDrawing.cpp',
        'src/SecondaryPulseCallbacks.cpp',
        'src/ScenePrimitivePolyline.cpp',
        'src/SecondaryEffectDescriptors.cpp',
        'src/SecondaryMotionEffect.cpp',
        'src/SecondaryGreenTrailEffect.cpp',
        'src/SecondaryRibbonEffect.cpp',
        'src/SecondaryRibbonUpdate.cpp',
        'src/SecondaryRibbonCallbacks.cpp',
        'src/SecondaryRibbonEmitter.cpp',
        'src/SecondaryRibbonEmitterUpdate.cpp',
        'src/SecondaryDamageAreas.cpp',
        'src/SecondaryMotion.cpp',
        'src/SecondaryMotionMath.cpp',
        'src/SecondaryMotionAngle.cpp',
        'src/SecondaryMotionPolar.cpp',
        'src/SecondaryRibbonSegmentAngle.cpp',
        'src/SecondaryRibbonReflectionAngle.cpp',
        'src/SecondaryRibbonPolar.cpp',
        'src/SoundEffectEnqueue.cpp',
        'tests/stage-execution-sdk.cpp',
        'tests/secondary-effect-factory.cpp',
    ]
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, output, ['/TP', '/O2', '/Ob1', '/MT', '/EHsc', '/Isrc', '/fp:precise'])
        objects.append(output)
    executable = directory / 'secondary-effect-factory.exe'
    executable.unlink(missing_ok=True)
    msvc = linker.parents[2]
    command = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine'),
               str(linker), '/nologo', '/subsystem:console', '/machine:x86', '/incremental:no',
               '/out:' + windows_path(executable, environment),
               '/libpath:' + windows_path(msvc / 'VC/lib', environment),
               '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
               *[windows_path(obj, environment) for obj in objects], 'kernel32.lib']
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
    print('secondary effect factory source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
