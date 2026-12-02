#!/usr/bin/env python3
"""Run bounded source-semantic examples with the pinned VC9 i386 compiler.

This executable contains the maintained sources, real CRT and synthetic test
inputs and owned temporary replay files. It has no diagnostic address anchors
or original game inputs. It does not prove
original-game runtime equivalence, malformed-input safety or portability.
"""
from pathlib import Path
import os
import struct
from ltcg_link import ROOT, compile_source, run, tool_environment, windows_path
from linked_image import PEImage, map_publics


def codec_storage(path):
    """Zero-initialized data fixture, with the native root/last-node alias.

    This COFF object contains no code, relocations or target bytes. The actual
    decoder supplies the dictionary array in the immediately following BSS
    contribution. Verify all final addresses before executing the owned test.
    """
    names = [('?g_ReplayCompressionNodes@@3PAUReplayCompressionNode@@A', 0),
             ('?g_ReplayCompressionRoot@@3HA', 0x18008)]
    strings = bytearray(b'\0' * 4)
    symbols = bytearray()
    for name, offset in names:
        position = len(strings)
        strings.extend(name.encode('ascii') + b'\0')
        symbols.extend(struct.pack('<IIIhHBB', 0, position, offset, 1, 0, 2, 0))
    struct.pack_into('<I', strings, 0, len(strings))
    header = struct.pack('<HHIIIHH', 0x14c, 1, 0, 60, len(names), 0, 0)
    section = struct.pack('<8sIIIIIIHHI', b'.bss', 0, 0, 0x18010, 0, 0, 0, 0, 0, 0xc0500080)
    path.write_bytes(header + section + symbols + strings)


def main() -> None:
    linker, environment = tool_environment()
    directory = ROOT / 'build/tests/replay-menu-files'
    directory.mkdir(parents=True, exist_ok=True)
    sources = ['src/ReplayPauseStates.cpp', 'src/ReplayMenuSlotSave.cpp', 'src/ReplayMenuSlotRead.cpp', 'src/ReplayMenuSlotLoad.cpp', 'src/ReplayMenuSlots.cpp', 'src/ReplaySessionLifetime.cpp', 'src/ReplayInputLifetime.cpp', 'src/ReplaySessionPreparation.cpp', 'src/SecondaryQuantizedReferencePosition.cpp', 'src/MenuSelection.cpp', 'src/MenuPrimarySelection.cpp', 'src/MainRuntimeMode.cpp', 'src/StageTween.cpp', 'src/StageEasing.cpp', 'src/AngleMath.cpp', 'src/SharedFile.cpp', 'src/SharedFileReadHelpers.cpp', 'src/FileSystem.cpp', 'src/ReplayCompression.cpp', 'src/ReplayCompressionTree.cpp', 'src/ReplayCompressionTreeOps.cpp', 'src/ReplayCompressionSearch.cpp', 'src/ByteCipher.cpp', 'src/ArchiveDecompress.cpp', 'tests/replay-menu-files.cpp']
    objects = []
    for source in sources:
        output = directory / (Path(source).stem + '.obj')
        compile_source(ROOT / source, output, ['/TP', '/O2', '/Ob1', '/MT', '/EHsc', '/Isrc'])
        objects.append(output)
    storage = directory / 'codec-storage.obj'
    codec_storage(storage)
    objects.insert(next(i for i, p in enumerate(objects) if p.stem == 'ArchiveDecompress'), storage)
    executable = directory / 'replay-menu-files.exe'
    executable.unlink(missing_ok=True)
    msvc = linker.parents[2]
    command = [str(ROOT / 'scripts/run-headless-wine.sh'), os.environ.get('WINE', 'wine'),
               str(linker), '/nologo', '/subsystem:console', '/machine:x86', '/incremental:no',
               '/out:' + windows_path(executable, environment),
               '/libpath:' + windows_path(msvc / 'VC/lib', environment),
               '/libpath:' + windows_path(msvc / 'Microsoft SDKs/Windows/v6.0A/Lib', environment),
               *[windows_path(obj, environment) for obj in objects], 'kernel32.lib',
               '/map:' + windows_path(directory / 'test.map', environment)]
    linked = run(command, environment=environment)
    (directory / 'link.log').write_text(linked.stdout)
    if linked.returncode:
        raise RuntimeError('source-semantic executable link failed: ' + linked.stdout)
    PEImage(executable)  # Actual PE32/i386; bind data layout before execution.
    publics = {row['symbol']: int(row['address']) for row in map_publics(directory / 'test.map')}
    nodes = publics['?g_ReplayCompressionNodes@@3PAUReplayCompressionNode@@A']
    if (publics['?g_ReplayCompressionRoot@@3HA'] != nodes + 0x18008 or
            publics['?g_ReplayCompressionWindow@@3PAEA'] != nodes + 0x18010):
        raise RuntimeError('codec fixture data layout differs from the native alias contract')
    # Use TH12's separate runtime prefix; this is an actual CRT-linked program.
    runtime = environment.copy()
    runtime['TH12_WINEPREFIX'] = str(ROOT / '.tools/wineprefix-runtime')
    runtime['WINEPREFIX'] = runtime['TH12_WINEPREFIX']
    completed = run([str(ROOT / 'scripts/run-headless-wine.sh'),
                     os.environ.get('WINE', 'wine'), str(executable)], environment=runtime)
    (directory / 'run.log').write_text(completed.stdout)
    if completed.returncode:
        raise RuntimeError('source-semantic examples failed: ' + completed.stdout)
    print('replay menu files source examples passed (VC9 i386, real CRT)')


if __name__ == '__main__':
    main()
