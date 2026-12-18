#!/usr/bin/env python3
"""fix-world-stutters agent check driver: two short City Isle runs (Save 9, 60 fps, sound off), each from an empty
pipeline cache and without the start-up prewarm, so the world needs pipelines nobody built yet:
  - async: [Display] bAsyncPipelines=1. A shot of the world 1 s after it shows, then the map (F4), which must wait for its
    pipelines (a menu), and a shot of it;
  - wait:  [Display] bAsyncPipelines=0, the old behaviour, for comparison.
The macOS driver's own shader cache stays warm, so builds are fast here; the check counts them rather than timing a
cold start. Prints one JSON object, which fix-world-stutters.chk checks. Shots go to
build/macos/review/fix-world-stutters/.
  python3 -I toolchain/tools/checks/world_stutters.py"""
import glob, json, os, re, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
BUILD = os.path.join(ROOT, 'build', 'macos')
REVIEW = os.path.join(BUILD, 'review', 'fix-world-stutters')
VIBCTL = [sys.executable, '-I', os.path.join(ROOT, 'toolchain', 'tools', 'vibctl', 'vibctl.py')]
LINE = re.compile(r'render-thread compile in frame (\d+): (\d+) pipelines \(([\d.]+) ms\)')


def vibctl(*args, env=None, check=True):
    p = subprocess.run(VIBCTL + list(args), cwd=ROOT, env=env, capture_output=True, text=True)
    if check and p.returncode:
        sys.exit(f'vibctl {" ".join(args)} failed: {p.stdout[-1500:]}{p.stderr[-1500:]}')
    return p


def shot(name):
    out = vibctl('shot').stdout
    m = re.search(r'(\S+\.png) \d+x\d+', out)
    if m and os.path.isfile(m.group(1)):
        subprocess.run(['sips', '-Z', '1400', m.group(1), '--out', os.path.join(REVIEW, name)], capture_output=True)
    return os.path.isfile(os.path.join(REVIEW, name))


def run(label, on, r):
    cache = tempfile.mkdtemp(prefix=f'stutter-{label}-')
    env = dict(os.environ, VK_RHI_SHADER_CACHE=cache, VK_RHI_NO_PREWARM='1')
    out = vibctl('start', '--save', 'Save 9', '--label', f'stutter-{label}', '--set', 'Audio:bSoundEnabled=0',
                 '--set', 'Audio:bMusicEnabled=0', '--set', 'Display:iMaxFPS=60', '--set',
                 f'Display:bAsyncPipelines={on}', env=env).stdout
    r[f'{label}_in_world'] = bool(re.search(r'in world at', out))
    if on:
        vibctl('wait', 'seconds', '1')   # past the game's black frames after a load
        r['shot_early'] = shot('world-early.png')
    vibctl('wait', 'seconds', '5')
    if on:
        vibctl('key', 'f4')
        vibctl('wait', 'seconds', '2')
        r['shot_map'] = shot('map.png')
        vibctl('key', 'f4')
        vibctl('wait', 'seconds', '2')
    q = vibctl('quit', check=False)
    r[f'{label}_clean_quit'] = q.returncode == 0 and 'exited (code 0)' in q.stdout
    path = sorted(glob.glob(os.path.join(BUILD, 'runs', f'*-stutter-{label}')))[-1]
    log = open(os.path.join(path, 'RHI.log'), encoding='latin-1').read()
    shutil.rmtree(cache, ignore_errors=True)
    return log


def main():
    os.makedirs(REVIEW, exist_ok=True)
    for f in glob.glob(os.path.join(REVIEW, '*.png')):
        os.remove(f)
    r = {}
    shipped = os.path.join(BUILD, 'VkShaders', 'pipelines.manifest')
    r['shipped_entries'] = (os.path.getsize(shipped) - 16) // 408 if os.path.isfile(shipped) else 0

    log = run('async', 1, r)
    # Walk the log in order: pipelines built on the spot while background builds were on (the world).
    on, spot_world, spot_world_ms, map_off = False, 0, 0.0, False
    first_on = None
    for line in log.splitlines():
        if 'async pipelines on at frame' in line:
            on = True
            first_on = first_on or line
        elif 'async pipelines off at frame' in line:
            on = False
            if first_on:
                map_off = True   # a menu after the world (the map)
        m = LINE.search(line)
        if m and on:
            spot_world += int(m.group(2))
            spot_world_ms = max(spot_world_ms, float(m.group(3)))
    total = re.search(r'async pipelines: (\d+) queued, (\d+) built \(([\d.]+) ms building\), (\d+) failed, '
                      r'(\d+) draws left out, longest wait (\d+) ms', log)
    r['async_queued'] = int(total.group(1)) if total else 0
    r['async_built'] = int(total.group(2)) if total else 0
    r['async_failed'] = int(total.group(4)) if total else -1
    r['draws_left_out'] = int(total.group(5)) if total else 0
    r['longest_wait_ms'] = int(total.group(6)) if total else -1
    r['all_built'] = bool(total) and r['async_built'] == r['async_queued']
    r['world_spot_pipelines'] = spot_world
    r['world_spot_max_ms'] = round(spot_world_ms, 1)
    r['map_waits'] = map_off

    log = run('wait', 0, r)
    r['wait_left_out'] = int(m.group(1)) if (m := re.search(r'(\d+) draws left out', log)) else 0
    r['wait_spot_pipelines'] = sum(int(p) for _, p, _ in LINE.findall(log))
    print(json.dumps(r))


if __name__ == '__main__':
    main()
