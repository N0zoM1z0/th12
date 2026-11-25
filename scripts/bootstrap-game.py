#!/usr/bin/env python3
"""Copy and verify the operator's Japanese TH12 inputs without modifying the installation."""
from pathlib import Path
import argparse
import json
import shutil
import tomllib
from target_identity import file_hashes, verify_target

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('installation', nargs='?', type=Path)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    with (ROOT / 'config/game-files.toml').open('rb') as stream:
        manifest = tomllib.load(stream)
    source = args.installation.expanduser().resolve(strict=True) if args.installation else None
    if not args.check and source is None:
        parser.error('supply the installation directory, or use --check')
    if source:
        _, problems = verify_target(source / 'th12.exe')
        if problems:
            raise ValueError('unsupported source executable: ' + '; '.join(problems))
    for row in manifest['files']:
        destination = ROOT / row['path']
        candidate = destination if args.check else source / row['source']
        hashes = file_hashes(candidate)
        if hashes['sha256'] != row['sha256'] or candidate.stat().st_size != row['size']:
            raise ValueError(f'game input identity mismatch: {candidate}')
    if not args.check:
        for row in manifest['files']:
            destination = ROOT / row['path']
            destination.parent.mkdir(parents=True, exist_ok=True)
            if destination.exists():
                if file_hashes(destination)['sha256'] != row['sha256']:
                    raise ValueError(f'refusing to overwrite changed input: {destination}')
            else:
                shutil.copy2(source / row['source'], destination)
        target = ROOT / 'resources/th12.exe'
        if target.exists() and file_hashes(target)['sha256'] != manifest['files'][0]['sha256']:
            raise ValueError('refusing to overwrite changed canonical target')
        if not target.exists():
            shutil.copy2(source / 'th12.exe', target)
        target.chmod(0o444)
        manuals = ROOT / 'resources/private/manuals'
        if not manuals.exists() and (source / '附带文档').is_dir():
            shutil.copytree(source / '附带文档', manuals)
        (ROOT / 'resources/private').mkdir(parents=True, exist_ok=True)
        (ROOT / 'resources/private/installation.json').write_text(json.dumps(
            {'source': str(source), 'files': manifest['files'], 'saves_copied': False},
            ensure_ascii=False, indent=2) + '\n')
    _, problems = verify_target(ROOT / 'resources/th12.exe')
    if problems:
        raise ValueError('; '.join(problems))
    print('TH12 original EXE, game data, BGM and custom.exe identities OK')


if __name__ == '__main__':
    main()
