#!/usr/bin/env python3
"""Run the actual item pickup/settings sources with the VC9 i386 CRT.

Reference emitter refresh, popup and positioned sound are explicit boundaries.
The executable has no address anchors or game files and proves only the
covered source-semantic examples, not original-game runtime equivalence.
"""
from pathlib import Path
import os
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/secondary-item-power-pickup'
    directory.mkdir(parents=True, exist_ok=True)
    sources = ['src/SecondaryItemPowerPickup.cpp', 'src/SessionSettingValue.cpp',
               'src/SceneAnimationVm.cpp', 'tests/secondary-item-power-pickup.cpp']
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, output, ['/TP', '/O2', '/Ob1', '/Gy', '/MT', '/EHsc', '/Isrc'])
        objects.append(output)
    executable = directory / 'secondary-item-power-pickup.exe'
    executable.unlink(missing_ok=True)
    msvc = linker.parents[2]
    command = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine'),
               str(linker), '/nologo', '/subsystem:console', '/machine:x86', '/incremental:no',
               '/out:' + windows_path(executable, environment),
               '/libpath:' + windows_path(msvc / 'VC/lib', environment),
               '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
               *[windows_path(obj, environment) for obj in objects], 'kernel32.lib', '/OPT:REF', '/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_FixtureSettingsStorage']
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
    print('secondary item power pickup source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
