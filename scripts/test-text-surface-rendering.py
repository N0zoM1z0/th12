#!/usr/bin/env python3
"""Run bounded source-semantic examples with the pinned VC9 i386 compiler.

This executable contains the maintained sources, real CRT and synthetic test
inputs. It has no diagnostic address anchors or game files. It does not prove
original-game runtime equivalence, malformed-input safety or portability.
"""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main(*, source_names=None, test_name='text-surface-rendering') -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests' / test_name
    directory.mkdir(parents=True, exist_ok=True)
    sources = source_names or ['src/SceneAnimationVmText.cpp', 'src/SceneAnimationVm.cpp', 'src/SpriteText.cpp', 'src/TextSurfaceRendering.cpp', 'src/TextSurfacePixels.cpp', 'src/TextSurface.cpp', 'src/TextResources.cpp', 'tests/text-surface-rendering.cpp']
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        profile = ['/TP', '/O2', '/Ob1', '/MT', '/EHsc', '/Isrc']
        if source_names is not None:
            profile.append('/Gy')
        compile_source(ROOT / source, output, profile)
        objects.append(output)
    executable = directory / (test_name + '.exe')
    executable.unlink(missing_ok=True)
    msvc = linker.parents[2]
    command = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine'),
               str(linker), '/nologo', '/subsystem:console', '/machine:x86', '/incremental:no',
               '/out:' + windows_path(executable, environment),
               '/libpath:' + windows_path(msvc / 'VC/lib', environment),
               '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
               *[windows_path(obj, environment) for obj in objects], 'kernel32.lib', 'gdi32.lib', 'user32.lib']
    if source_names is not None:
        command.append('/OPT:REF')
    linked = run(command, environment=environment)
    (directory / 'link.log').write_text(linked.stdout)
    if linked.returncode:
        raise RuntimeError('source-semantic executable link failed: ' + linked.stdout)
    PEImage(executable)  # Verifies actual PE32/i386 before executing owned code.
    # Use TH12's separate runtime prefix; this is an actual CRT-linked program.
    runtime = environment.copy()
    runtime['TH12_WINEPREFIX'] = str(ROOT / '.tools/wineprefix-runtime')
    runtime['WINEPREFIX'] = runtime['TH12_WINEPREFIX']
    from shared_runtime import command as runtime_command
    runtime['WINEDEBUG'] = '-all'
    runtime['WINEDLLOVERRIDES'] = 'winemenubuilder.exe=d;mscoree,mshtml=d'
    runtime['XDG_CACHE_HOME'] = str(directory / 'xdg-cache')
    # Actual GDI and Wine D3D9/D3DX need a display; use the existing Xvfb path,
    # serialized under TH12's lock/CPU/nice limits and its own runtime prefix.
    completed = run(['flock', '--close', str(ROOT / '.tools/heavy-tool.lock'),
                     'nice', '-n', '10', 'taskset', '--cpu-list', '0',
                     'xvfb-run', '-a', '-s', '-screen 0 800x600x24',
                     *runtime_command('wine', executable, prefix='.tools/wineprefix-runtime')],
                    environment=runtime)
    (directory / 'run.log').write_text(completed.stdout)
    if completed.returncode:
        raise RuntimeError('source-semantic examples failed: ' + completed.stdout)
    print(test_name + ' source examples passed (VC9 i386, real CRT/GDI/D3D)')


if __name__ == '__main__':
    main()
