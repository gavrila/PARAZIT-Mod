"""Build the client PK3 from the staged multiplatform CI artifacts."""
from pathlib import Path
import shutil
import zipfile
from stage_server_files import version

root = Path('release/parazit-multiplatform')
mod = root / 'parazit'
assert (mod / 'parazit.cfg').is_file()
assert not (mod / 'parazit.cfg').exists()
platforms = ('windows-x86', 'windows-x64', 'linux-x86', 'linux-x64', 'linux-arm64', 'macos', 'wasm32', 'android/arm64-v8a', 'android/armeabi-v7a', 'android/x86', 'android/x86_64')
pk3 = mod / ('parazit-' + version() + '.pk3')
with zipfile.ZipFile(pk3, 'w', zipfile.ZIP_DEFLATED) as z:
    for p in sorted(Path('pak').rglob('*')):
        if not p.is_file():
            continue
        rel = p.relative_to('pak')
        if any(x.startswith('.') for x in rel.parts) or rel.name in ('pak.defs', 'pak.rules'):
            continue
        if rel.parts[0].lower() in ('antirush', 'vpn', 'przac', 'przac') or p.suffix.lower() in ('.db', '.sqlite', '.log', '.cache', '.bak') or p.name.lower() in ('server.cfg', 'server-private.cfg', 'parazit.cfg', 'parazit.cfg'):
            raise ValueError(rel)
        z.write(p, rel.as_posix())
    z.writestr('parazit-' + version() + '.dat', '')
    names = set()
    for folder in platforms:
        for stem in ('cgame', 'ui', 'qagame'):
            files = sorted(p for p in (root / folder).iterdir()
                           if p.is_file() and (p.name.startswith(stem) or
                                               p.name.startswith('lib' + stem)))
            if len(files) != 1:
                raise ValueError((folder, stem, files))
            p = files[0]
            if stem == 'qagame':
                shutil.copy2(p, mod / p.name)
            else:
                if p.name in names:
                    raise ValueError(p.name)
                names.add(p.name)
                z.write(p, p.name)
    assert len(names) == 22
with zipfile.ZipFile(pk3) as z:
    assert z.testzip() is None
print(f'Verified {pk3}: {len(names)} client modules')
