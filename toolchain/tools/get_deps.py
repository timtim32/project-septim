# Fetch the VIBLIVION_SDL build's third-party packages into toolchain\deps (git-excluded), pinned and SHA-256 checked.
#
#   python -I get_deps.py [--force]
#
# - SDL2 2.30.12, VC development package (github.com/libsdl-org/SDL): headers, x64 import lib and SDL2.dll. zlib licence.
# - OpenAL Soft 1.25.2 binaries (github.com/kcat/openal-soft): headers, x64 import lib and soft_oal.dll, which the
#   build installs as OpenAL32.dll. LGPL-2.1: ship it as a separate DLL, with its COPYING.
# - minimp3 (github.com/lieff/minimp3) at a pinned commit: minimp3.h. CC0.
# Each package lands in toolchain\deps\<name>; only the listed members are extracted. The archive is downloaded to a
# fresh temporary folder that is deleted afterwards. Re-running skips packages already present unless --force.
import argparse, hashlib, os, shutil, sys, tempfile, urllib.request, zipfile

DEPS = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'deps')
MINIMP3 = '48e3a085f0e1a99446b34614e1e7f17f09dc2e82'

# name -> archive URL, SHA-256 and member prefixes to extract (relative to the archive's top folder)
ZIPS = {
    'SDL2-2.30.12': ('https://github.com/libsdl-org/SDL/releases/download/release-2.30.12/SDL2-devel-2.30.12-VC.zip',
                     '1ca980f9964fb44cf94be235c9818fa1dc8e3f76b08096d751b2d689e5e37d02',
                     ('include/', 'lib/x64/SDL2.dll', 'lib/x64/SDL2.lib', 'LICENSE.txt', 'README-SDL.txt')),
    'openal-soft-1.25.2-bin': ('https://github.com/kcat/openal-soft/releases/download/1.25.2/openal-soft-1.25.2-bin.zip',
                               '67a0c4b800bd860c93c04f38caf8cbe4875f9c84700ac430efc451f70e265434',
                               ('include/AL/', 'bin/Win64/soft_oal.dll', 'libs/Win64/OpenAL32.lib',
                                'libs/Win64/OpenAL32.def', 'COPYING',
                                'readme.txt')),
}
# name -> {file: (URL, SHA-256)}
FILES = {
    'minimp3-' + MINIMP3[:7]: {
        'minimp3.h': (f'https://raw.githubusercontent.com/lieff/minimp3/{MINIMP3}/minimp3.h',
                      'eb4b44812cfe77a358aa1820462cc877473a8d97206009ebecd18b60a123875a'),
        'LICENSE': (f'https://raw.githubusercontent.com/lieff/minimp3/{MINIMP3}/LICENSE',
                    '6a1ee543e5282cd9061881edf462e6fdab181f328da71fc2c9a6950a80e94d01'),
    },
}


def fetch(url, path, sha):
    print('downloading', url)
    with urllib.request.urlopen(url) as r, open(path, 'wb') as f:
        shutil.copyfileobj(r, f)
    digest = hashlib.sha256(open(path, 'rb').read()).hexdigest()
    if digest != sha:
        sys.exit(f'SHA-256 mismatch for {url}: got {digest}, expected {sha}')


def extract(archive, name, prefixes, dest):
    with zipfile.ZipFile(archive) as z:
        for m in z.infolist():
            top, _, rel = m.filename.partition('/')
            if top != name or m.is_dir() or not rel.startswith(prefixes):
                continue
            if rel.startswith('/') or '..' in rel.split('/') or ':' in rel:
                sys.exit(f'unsafe member {m.filename}')
            out = os.path.join(dest, *rel.split('/'))
            os.makedirs(os.path.dirname(out), exist_ok=True)
            with z.open(m) as src, open(out, 'wb') as f:
                shutil.copyfileobj(src, f)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--force', action='store_true')
    a = ap.parse_args()
    os.makedirs(DEPS, exist_ok=True)
    with open(os.path.join(DEPS, '.gitignore'), 'w') as f:
        f.write('*\n')
    tmp = tempfile.mkdtemp(prefix='deps-')
    try:
        for name, (url, sha, prefixes) in (ZIPS.items() if os.name == 'nt' else ()):   # elsewhere from the system
            dest = os.path.join(DEPS, name)
            if os.path.isdir(dest) and not a.force:
                continue
            archive = os.path.join(tmp, name + '.zip')
            fetch(url, archive, sha)
            shutil.rmtree(dest, ignore_errors=True)
            extract(archive, name, prefixes, dest)
            print('installed', dest)
        for name, files in FILES.items():
            dest = os.path.join(DEPS, name)
            if os.path.isdir(dest) and not a.force:
                continue
            for fn, (url, sha) in files.items():
                fetch(url, os.path.join(tmp, fn), sha)
            shutil.rmtree(dest, ignore_errors=True)
            os.makedirs(dest)
            for fn in files:
                shutil.move(os.path.join(tmp, fn), os.path.join(dest, fn))
            print('installed', dest)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    main()
