#!/usr/bin/env python3
"""Exercise Start with real ANM, CRT, GDI and D3D providers; synthetic inputs."""
from pathlib import Path
import runpy


if __name__ == '__main__':
    runner = runpy.run_path(str(Path(__file__).with_name('test-text-surface-rendering.py')))
    names = '''
        SessionDistortionStart AnimationVmExecution AnimationVmArguments
        AnimationVmTimers AnimationVmTweenSetup AnimationTween StageTween
        StageEasing StageTimerOffset AnimationRandom Random SecondaryScriptMath
        CameraMath AngleMath AnimationSpriteBinding AnimationDrawingMath
        AnimationGeometryMode AnimationGeometry AnimationVmRotation AnimationVmPolar
        GeneratedAnimation GeneratedAnimationPolar SceneAnimationVmDrawing
        SceneAnimationRelations SceneAnimationPool SceneAnimationVm
        SceneAnimationScriptBinding SceneAnimationPublishing SceneAnimationFactory
        AnimationVmBindingOps AnimationVmLookup SoundEffectEnqueue SceneAnimationVmText
        SpriteText TextSurfaceRendering TextSurfacePixels TextSurface TextResources
        AnimationDrawState RenderBatch ScenePrimitiveRectangles ScenePrimitiveCircles
        ScenePrimitivePolar SceneAnimationWorldState AnimationVmDraw
        SceneAnimationDrawWrappers RuntimeFog RuntimeFogEnable SceneAnimationWorldDraw
        AnimationFoggedProjected AnimationFoggedBillboard ProjectedAnimationTransform
        AnimationBillboardQuad
    '''.split()
    runner['main'](source_names=['src/' + name + '.cpp' for name in names] +
        ['tests/session-distortion-start.cpp'], test_name='session-distortion-start')
