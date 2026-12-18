# Unattended benchmark/smoke runs of the x86 FPS-unlock or x64 build in an isolated folder; the real game, ini
# and saves stay untouched.
#   python -I harness.py setup [--build x86|x64] [--save NAME]     create/refresh the run folder
#   python -I harness.py run   [--build ...] [--save NAME] [--seconds 60] [--set Section:key=value ...] (see --help)
#   python -I harness.py sweep sweep.json                          run a list of configs, print a table
# - Game folder from OBLIVION_DIR. Run folder <HARNESS_ROOT>\<build>: Data junctioned to the real Data, exe and DLLs copied in, and
#   bUseMyGamesDirectory=0 so ini, saves, Plugins.txt and logs stay there.
# - Run ini = the user's My Games ini + harness keys (src\FpsUnlock.h) + --set. The game drives itself (load, turn,
#   quit); no input simulation.
# - Stats: in-world frames after warm-up from FPSFrames.csv; physics and game-time rate from FPSUnlock.log.
# - My Games\Oblivion, %LOCALAPPDATA%\Oblivion and the game folder root must match before and after.
import argparse, csv, json, os, shutil, statistics, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
from test_ini import set_key  # noqa: E402

GAME = os.environ.get('OBLIVION_DIR', r'C:\Program Files (x86)\Steam\steamapps\common\Oblivion')
MYGAMES = os.path.join(os.environ['USERPROFILE'], 'Documents', 'My Games', 'Oblivion')
LOCALAPP = os.path.join(os.environ['LOCALAPPDATA'], 'Oblivion')
LOCK_ROOT = r'E:\OblivionHarness'


def env(name, default=None):   # VIBLIVION_<name>, or its old name TES4_<name>
    return os.environ.get('VIBLIVION_' + name) or os.environ.get('TES4_' + name, default)


# Correctness runs may use their own folder without the lock: VIBLIVION_HARNESS_ROOT=<dir> VIBLIVION_HARNESS_NOLOCK=1.
HARNESS_ROOT = env('HARNESS_ROOT', LOCK_ROOT)
NOLOCK = env('HARNESS_NOLOCK') == '1'
X64_TREE = env('X64_TREE') or os.environ.get('HARNESS_X64_TREE', REPO)   # this checkout, unless overridden
X64_OUT = env('X64_OUT') or os.path.join(   # exe folder; VIBLIVION_X64_OUT for a snapshot
    X64_TREE, 'build', 'x64-win32' if env('SDL') == '0' else 'x64')

BUILDS = {
    'x86': {'exe': os.path.join(REPO, 'build', 'vs', 'Release GOG', 'Oblivion.exe'),
            'map': os.path.join(REPO, 'build', 'vs', 'Release GOG', 'Oblivion.map'),
            'debugger': os.path.join(HERE, 'crashcatch.py'),
            'copy': ['d3d9.dll', 'dxvk.conf', 'binkw32.dll']},   # 32-bit DXVK + Bink from the game folder
    'x64': {'exe': os.path.join(X64_OUT, 'Oblivion.exe'),
            'map': os.path.join(X64_OUT, 'Oblivion.map'),
            'debugger': os.path.join(X64_TREE, 'toolchain', 'tools', 'crashcatch64.py'),
            'copy': [],                                           # Vulkan only: nothing from the game folder
            # SDL builds load DLLs only from viblivion\ next to the exe (PlatformSDL.cpp): SDL2, OpenAL, FFmpeg and
            # shaderc_shared.dll, mirrored from the build's own viblivion\ (build_x64.py fills it).
            'dll_subdir': 'viblivion'},
}
LOCK = os.path.join(LOCK_ROOT, 'run.lock')   # one game at a time across sessions (GPU contention, kills)


def exe_name(build):
    return 'OblivionHarness86.exe' if build == 'x86' else 'OblivionHarness64.exe'


def pid_alive(pid):
    out = subprocess.run(['tasklist', '/FI', f'PID eq {pid}', '/NH'], capture_output=True, text=True).stdout
    return str(pid) in out


def games_running():
    """Any Oblivion*.exe process (ours or another session's)."""
    out = subprocess.run(['tasklist', '/FO', 'CSV', '/NH'], capture_output=True, text=True).stdout
    return [l.split(',')[0].strip('"') for l in out.splitlines() if l.lower().startswith('"oblivion')]


def acquire_lock(timeout=1800):
    """Wait for the shared run lock (LOCK_ROOT/run.lock holds the owner's pid)."""
    if NOLOCK:
        return
    t0 = time.time()
    while True:
        try:
            if games_running():   # someone launched without the lock
                raise FileExistsError
            fd = os.open(LOCK, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
            os.write(fd, str(os.getpid()).encode())
            os.close(fd)
            return
        except FileExistsError:
            try:
                owner = int(open(LOCK).read().strip() or 0)
            except (OSError, ValueError):
                owner = 0
            if owner and not pid_alive(owner) and not games_running():   # a dead owner's game may still run
                try:
                    os.remove(LOCK)    # stale lock
                except FileNotFoundError:
                    pass               # someone else cleared it first
                continue
            if time.time() - t0 > timeout:
                sys.exit('timed out waiting for the harness run lock')
            time.sleep(2)


def release_lock():
    if NOLOCK:
        return
    try:
        if int(open(LOCK).read().strip() or 0) == os.getpid():
            os.remove(LOCK)
    except (OSError, ValueError):
        pass


def kill_path(path):
    """Kill only processes running this exact exe (never by image name: other sessions use their own)."""
    subprocess.run(['powershell', '-NoProfile', '-Command',
                    f"Get-Process | Where-Object {{ $_.Path -eq '{path}' }} | Stop-Process -Force"], capture_output=True)


def run_dir(build):
    return os.path.join(HARNESS_ROOT, build)


def junction(link, target):
    if not os.path.exists(link):
        subprocess.run(['cmd.exe', '/c', 'mklink', '/J', link, target], check=True, capture_output=True)


def setup(build, saves):
    rd = run_dir(build)
    os.makedirs(os.path.join(rd, 'Saves'), exist_ok=True)
    junction(os.path.join(rd, 'Data'), os.path.join(GAME, 'Data'))
    b = BUILDS[build]
    if not os.path.exists(b['exe']):
        sys.exit(f'no {build} exe at {b["exe"]}')
    shutil.copy2(b['exe'], os.path.join(rd, exe_name(build)))
    pdb = os.path.splitext(b['exe'])[0] + '.pdb'
    if os.path.exists(pdb):
        shutil.copy2(pdb, os.path.join(rd, os.path.splitext(exe_name(build))[0] + '.pdb'))
    for f in b['copy'] + ['Oblivion_default.ini']:
        if os.path.exists(os.path.join(GAME, f)):
            shutil.copy2(os.path.join(GAME, f), rd)
    for f in ('Plugins.txt', 'DLCList.txt'):
        if os.path.exists(os.path.join(LOCALAPP, f)):
            shutil.copy2(os.path.join(LOCALAPP, f), rd)
    shutil.copy2(os.path.join(MYGAMES, 'Oblivion.ini'), os.path.join(rd, 'Oblivion.base.ini'))
    for s in saves:
        src = s if os.path.isabs(s) else os.path.join(MYGAMES, 'Saves', s if s.endswith('.ess') else s + '.ess')
        shutil.copy2(src, os.path.join(rd, 'Saves'))
    print(f'set up {rd} ({build}); saves: {sorted(os.listdir(os.path.join(rd, "Saves")))}')


def snapshot():
    snap = {}
    for root, recurse in ((MYGAMES, True), (LOCALAPP, True), (GAME, False)):
        for dp, dns, fns in os.walk(root):
            for fn in fns:
                p = os.path.join(dp, fn)
                try:
                    st = os.stat(p)
                    snap[p] = (st.st_size, int(st.st_mtime))
                except OSError:
                    pass
            if not recurse:
                break
    return snap


def write_ini(rd, save, seconds, turn, res, overrides):
    text = open(os.path.join(rd, 'Oblivion.base.ini'), 'rb').read().decode('latin-1')
    text = text.replace('\r\n', '\n').replace('\n', '\r\n')
    w, h = res.lower().split('x')
    keys = [('General', 'bUseMyGamesDirectory', '0'), ('General', 'SIntroSequence', ''),
            ('General', 'sHarnessLoadSave', save or ''), ('General', 'fHarnessQuitAfter', str(seconds)),
            ('General', 'bHarnessAlwaysActive', '1'), ('General', 'fHarnessTurnRate', str(turn)),
            ('General', 'bFPSLog', '1'), ('General', 'bFPSLogFrames', '1'),
            ('General', 'bDisplayMissingContentDialogue', '0'), ('General', 'bProfilePhases', '1'), ('General', 'bHarnessGodMode', '1'),
            ('Display', 'bFull Screen', '0'), ('Display', 'iSize W', w), ('Display', 'iSize H', h)]
    for o in overrides:
        sk, v = o.split('=', 1)
        s, k = sk.split(':', 1)
        keys.append((s, k, v))
    for s, k, v in keys:
        text = set_key(text, s, k, v)
    open(os.path.join(rd, 'Oblivion.ini'), 'wb').write(text.encode('latin-1'))


def frame_stats(rd, warmup):
    path = os.path.join(rd, 'FPSFrames.csv')
    if not os.path.exists(path):
        return None
    rows = list(csv.DictReader(open(path)))
    world = [r for r in rows if r['in_world'] not in ('0', '')]
    if world:
        t0 = float(world[0]['t_ms'])
        world = [r for r in world if float(r['t_ms']) - t0 >= warmup * 1000.0]
    ft = sorted(float(r['frame_ms']) for r in world)
    if not ft:
        return {'in_world_frames': 0}
    n = len(ft)
    pct = lambda p: ft[min(n - 1, int(p * n))]
    span = (float(world[-1]['t_ms']) - float(world[0]['t_ms'])) / 1000.0
    return {'in_world_frames': n, 'seconds': round(span, 1), 'avg_fps': round(n / span, 1) if span else None,
            'median_fps': round(1000.0 / statistics.median(ft), 1),
            'low_1pct_fps': round(1000.0 / pct(0.99), 1), 'low_0_1pct_fps': round(1000.0 / pct(0.999), 1),
            'max_frame_ms': round(ft[-1], 1), 'hitches_over_33ms': sum(1 for x in ft if x > 33.3)}


PHASES = ['io', 'pre', 'ai', 'trees', 'grid', 'anim', 'ui', 'render']


def tour_stats(rd, harness_log, settle=2.0):
    """Per tour stop (FPSFrames in_world = stop number): load time from Harness.log, frame stats over the whole
    stay ('all', includes the first seconds after arrival, where streaming hitches live) and after settle seconds."""
    path = os.path.join(rd, 'FPSFrames.csv')
    if not os.path.exists(path):
        return []
    import re
    stops = {}
    for line in harness_log.splitlines():
        m = re.search(r"tour '([^']+)': (loaded in ([0-9.]+) s|NOT FOUND) \(stop (\d+)\)", line)
        if m:
            stops[int(m.group(4))] = {'cell': m.group(1), 'load_s': float(m.group(3)) if m.group(3) else None}
    rows = list(csv.DictReader(open(path)))
    out = []
    for stop, info in sorted(stops.items()):
        fr = [r for r in rows if r['in_world'] == str(stop)]
        if not fr:
            continue
        t0 = float(fr[0]['t_ms'])
        def st(frames):
            ft = sorted(float(r['frame_ms']) for r in frames)
            if not ft:
                return {}
            n = len(ft)
            return {'frames': n, 'p50_ms': round(ft[n // 2], 2), 'p99_ms': round(ft[min(n - 1, int(0.99 * n))], 2),
                    'max_ms': round(ft[-1], 1), 'over_16ms': sum(1 for x in ft if x > 16.7),
                    'over_33ms': sum(1 for x in ft if x > 33.3), 'stall_ms': round(sum(x - 16.7 for x in ft if x > 16.7), 1)}
        out.append(dict(info, stop=stop, all=st(fr), settled=st([r for r in fr if float(r['t_ms']) - t0 >= settle * 1000.0])))
    return out


def tour_report(r):
    lines = [f"  {'cell':28} {'load s':>7} | {'max ms':>7} {'>16ms':>6} {'>33ms':>6} {'stall ms':>9} | settled: {'p99':>6} {'max':>6} {'>33ms':>6}"]
    tot = {'load': 0.0, 'stall': 0.0, 'h33': 0}
    for s in r.get('tour', []):
        a, b = s['all'], s['settled']
        load = s['load_s'] if s['load_s'] is not None else float('nan')
        lines.append(f"  {s['cell'][:28]:28} {load:7.2f} | {a.get('max_ms', 0):7.1f} {a.get('over_16ms', 0):6} "
                     f"{a.get('over_33ms', 0):6} {a.get('stall_ms', 0):9.1f} | settled: {b.get('p99_ms', 0):6.1f} "
                     f"{b.get('max_ms', 0):6.1f} {b.get('over_33ms', 0):6}")
        tot['load'] += s['load_s'] or 0.0
        tot['stall'] += a.get('stall_ms', 0)
        tot['h33'] += a.get('over_33ms', 0)
    lines.append(f"  TOTAL load {tot['load']:.2f} s, stall {tot['stall']:.0f} ms, frames > 33 ms: {tot['h33']}")
    return '\n'.join(lines)


def phase_stats(rd, warmup, hitch_ms=12.0):
    """Per-phase main-loop cost (FPSPhases.csv): mean and p99 ms over in-world frames, and where the time goes in
    hitch frames (phases summed over frames whose phase total exceeds hitch_ms)."""
    path = os.path.join(rd, 'FPSPhases.csv')
    if not os.path.exists(path):
        return {}
    rows = [r for r in csv.DictReader(open(path)) if r.get('in_world') not in ('0', '', None) and r.get('render')]
    if not rows:
        return {}
    t0 = float(rows[0]['t_ms'])
    rows = [r for r in rows if float(r['t_ms']) - t0 >= warmup * 1000.0]
    if not rows:
        return {}
    out = {}
    for p in PHASES:
        v = sorted(float(r[p]) for r in rows)
        out[p] = {'mean_ms': round(statistics.fmean(v), 3), 'p99_ms': round(v[min(len(v) - 1, int(0.99 * len(v)))], 3),
                  'max_ms': round(v[-1], 1)}
    hitches = [r for r in rows if sum(float(r[p]) for p in PHASES) > hitch_ms]
    blame = {p: round(sum(float(r[p]) for r in hitches), 1) for p in PHASES}
    return {'phases': out, 'hitch_frames': len(hitches),
            'hitch_blame_ms': dict(sorted(blame.items(), key=lambda kv: -kv[1]))}


def load_map(mapfile):
    import bisect, re
    syms = []
    for line in open(mapfile, errors='replace'):
        m = re.match(r'\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}(?:[0-9a-f]{8})?)\s+f\s', line)   # .text functions only
        if m:
            syms.append((int(m.group(2), 16), m.group(1)))
    syms.sort()
    keys = [a for a, _ in syms]
    end = keys[-1] + 0x10000

    def sym(addr):
        i = bisect.bisect_right(keys, addr) - 1
        return syms[i][1] if i >= 0 and addr < end else None   # None: not code (data pointer on the stack)
    return sym


def sample_stats(rd, mapfile, hitch_ms=12.0, top=15, code_range=(0x401000, 0xA00000)):
    """Main-thread stack samples (crashcatch) inside hitch frames (render phase > hitch_ms): where time goes."""
    spath, ppath = os.path.join(rd, 'samples.jsonl'), os.path.join(rd, 'FPSPhases.csv')
    if not (os.path.exists(spath) and os.path.exists(ppath)):
        return {}
    rows = list(csv.DictReader(open(ppath)))
    windows = []
    for prev, cur in zip(rows, rows[1:]):
        if cur.get('render') and sum(float(cur[p]) for p in PHASES if cur.get(p)) > hitch_ms:   # whole frame, any phase
            windows.append((float(prev['t_ms']), float(cur['t_ms'])))
    if not windows:
        return {'hitch_samples': 0}
    samples = [s for s in (json.loads(l) for l in open(spath)) if s.get('main', True)]
    sym = load_map(mapfile)
    inner, incl, n = {}, {}, 0
    wi = 0
    for smp in samples:            # both lists are in time order
        t = smp['t']
        while wi < len(windows) and windows[wi][1] < t:
            wi += 1
        if wi >= len(windows) or not (windows[wi][0] <= t <= windows[wi][1]):
            continue
        n += 1
        game = [a for a in [smp['eip']] + smp['s'] if code_range[0] <= a < code_range[1] and sym(a)]
        leaf = sym(game[0]) if game else 'external'
        if not (code_range[0] <= smp['eip'] < code_range[1] and sym(smp['eip'])):
            leaf = f'[outside game code] <- {leaf}'
        inner[leaf] = inner.get(leaf, 0) + 1
        for name in set(sym(a) for a in game):
            incl[name] = incl.get(name, 0) + 1
    pct = lambda d: [(k, round(100.0 * v / n, 1)) for k, v in sorted(d.items(), key=lambda kv: -kv[1])[:top]]
    return {'hitch_samples': n, 'hitch_innermost_pct': pct(inner), 'hitch_on_stack_pct': pct(incl)}


def steady_profile(rd, mapfile, code_range, top=40):
    """Main-thread samples in in-world frames: innermost game function and inclusive share (CPU cost ranking)."""
    import bisect
    spath, fpath = os.path.join(rd, 'samples.jsonl'), os.path.join(rd, 'FPSPhases.csv')   # QPC ms, same clock as the samples
    if not (os.path.exists(spath) and os.path.exists(fpath)):
        return {}
    frames = [(float(r['t_ms']), r['in_world']) for r in csv.DictReader(open(fpath))]
    ts = [t for t, _ in frames]
    sym = load_map(mapfile)
    inner, incl, n = {}, {}, 0
    for smp in (json.loads(l) for l in open(spath)):
        if not smp.get('main', True):
            continue
        i = bisect.bisect_left(ts, smp['t'])   # the frame that ends after this sample
        if i >= len(frames) or frames[i][1] in ('0', ''):
            continue
        n += 1
        game = [a for a in [smp['eip']] + smp['s'] if code_range[0] <= a < code_range[1] and sym(a)]
        leaf = sym(game[0]) if game else 'external'
        inner[leaf] = inner.get(leaf, 0) + 1
        for name in set(sym(a) for a in game[:12]):   # near frames only: deep raw-scan hits are mostly stale
            incl[name] = incl.get(name, 0) + 1
    pct = lambda d: [(k, round(100.0 * v / n, 1)) for k, v in sorted(d.items(), key=lambda kv: -kv[1])[:top]]
    return {'steady_samples': n, 'steady_innermost_pct': pct(inner), 'steady_inclusive_pct': pct(incl)}


def load_profile(rd, mapfile, harness_log, code_range, top=12):
    """Samples inside tour loads (coc -> loaded), split into main thread and workers: where load time goes."""
    import re
    spath = os.path.join(rd, 'samples.jsonl')
    if not os.path.exists(spath):
        return {}
    wins, start = [], None
    for line in harness_log.splitlines():
        m = re.match(r"([0-9.]+) tour '[^']+': (coc|loaded)", line)
        if m:
            t = float(m.group(1)) * 1000.0
            if m.group(2) == 'coc':
                start = t
            elif start is not None:
                wins.append((start, t))
                start = None
    if not wins:
        return {}
    sym = load_map(mapfile)
    out = {}
    for group in ('main', 'workers'):
        inner, incl, n = {}, {}, 0
        for smp in (json.loads(l) for l in open(spath)):
            if smp.get('main', True) != (group == 'main'):
                continue
            if not any(a <= smp['t'] <= b for a, b in wins):
                continue
            n += 1
            game = [a for a in [smp['eip']] + smp['s'] if code_range[0] <= a < code_range[1] and sym(a)]
            leaf = sym(game[0]) if game else 'external'
            if not (code_range[0] <= smp['eip'] < code_range[1] and sym(smp['eip'])):
                leaf = f'[outside game code] <- {leaf}'
            inner[leaf] = inner.get(leaf, 0) + 1
            for name in set(sym(a) for a in game):
                incl[name] = incl.get(name, 0) + 1
        pct = lambda d: [(k, round(100.0 * v / n, 1)) for k, v in sorted(d.items(), key=lambda kv: -kv[1])[:top]]
        out[group] = {'samples': n, 'innermost_pct': pct(inner) if n else [], 'on_stack_pct': pct(incl) if n else []}
    return {'load_profile': out}


def fps_log_stats(rd):
    path = os.path.join(rd, 'FPSUnlock.log')
    if not os.path.exists(path):
        return {}
    phys, ratio, priv, peak, heap = [], [], [], [], []
    for line in open(path):
        try:
            phys.append(float(line.split('physics')[1].split('steps/s')[0]))
            ratio.append(float(line.split('game/real time', 1)[1].split('|')[0]))
            if 'mem ' in line:
                priv.append(int(line.split('mem ')[1].split(' MB private')[0]))
                peak.append(int(line.split('private, ')[1].split(' MB peak')[0]))
        except (IndexError, ValueError):
            pass
    tail = lambda v: v[len(v) // 2:] or v   # second half: skips loading
    return {'physics_steps_per_s': round(statistics.median(tail(phys)), 1) if phys else None,
            'game_real_ratio': round(statistics.median(tail(ratio)), 3) if ratio else None,
            'mem_private_max_mb': max(priv) if priv else None, 'mem_peak_ws_mb': max(peak) if peak else None, 'mem_game_heap_mb': max(heap) if heap else None}


def sync_shaders(build, rd):
    """Build-time SPIR-V (build/x64/VkShaders) goes next to the exe; a build without it removes a stale copy."""
    src, dst = os.path.join(os.path.dirname(BUILDS[build]['exe']), 'VkShaders'), os.path.join(rd, 'VkShaders')
    stamp = lambda d: open(os.path.join(d, 'stamp.txt')).read() if os.path.exists(os.path.join(d, 'stamp.txt')) else None
    if stamp(src) == stamp(dst) and os.path.isdir(src) == os.path.isdir(dst):
        return
    shutil.rmtree(dst, ignore_errors=True)
    if os.path.isdir(src):
        shutil.copytree(src, dst)


def refresh_exe(build, rd):
    """Copy the latest build in, unless unchanged. A previous run's process can still hold the file for a moment,
    so make sure no harness game is left running and retry briefly."""
    if build == 'x64':
        sync_shaders(build, rd)
    src, dst = BUILDS[build]['exe'], os.path.join(rd, exe_name(build))
    sub = BUILDS[build].get('dll_subdir')
    sdir = os.path.join(os.path.dirname(src), sub) if sub else None
    if sdir and os.path.isdir(sdir):
        ddir = os.path.join(rd, sub)
        os.makedirs(ddir, exist_ok=True)
        for f in sorted(os.listdir(sdir)):
            p, q = os.path.join(sdir, f), os.path.join(ddir, f)
            if os.path.isfile(p) and not (os.path.exists(q) and os.path.getsize(p) == os.path.getsize(q)
                                          and int(os.path.getmtime(p)) == int(os.path.getmtime(q))):
                shutil.copy2(p, q)
    if os.path.exists(dst) and os.path.getsize(dst) == os.path.getsize(src) and \
            int(os.path.getmtime(dst)) == int(os.path.getmtime(src)):
        return
    for attempt in range(20):
        try:
            shutil.copy2(src, dst)
            return
        except PermissionError:
            if attempt == 0:
                kill_path(dst)
            time.sleep(0.5)
    sys.exit(f'{dst} is still locked')


def run(build, save, seconds, turn, res, overrides, label, warmup=5.0, timeout=None, profile=False):
    rd = run_dir(build)
    if not os.path.exists(os.path.join(rd, exe_name(build))):
        sys.exit(f'run "harness.py setup --build {build}" first')
    refresh_exe(build, rd)
    for _ in range(60):   # a game that is still exiting keeps its logs open
        if NOLOCK or not games_running():
            break
        time.sleep(1)
    for f in ('samples.jsonl', 'FPSFrames.csv', 'FPSPhases.csv', 'FPSUnlock.log', 'Harness.log', 'crash.log', 'dump_stacks.trigger'):
        if os.path.exists(os.path.join(rd, f)):
            os.remove(os.path.join(rd, f))
    write_ini(rd, save, seconds, turn, res, overrides)
    before = snapshot()
    t0 = time.time()
    dbg = BUILDS[build]['debugger']
    with open(os.path.join(rd, 'crash.log'), 'w') as crashlog:
        trigger = os.path.join(rd, 'dump_stacks.trigger')
        proc = subprocess.Popen([sys.executable, '-I', '-u', dbg, os.path.join(rd, exe_name(build)), rd, BUILDS[build]['map'],
                                 trigger, os.path.join(rd, 'samples.jsonl') if profile else ''], stdout=crashlog, stderr=subprocess.STDOUT,
                                cwd=os.environ.get('SystemRoot', 'C:\\'),
                                # normal heap under the debugger; no launcher: the run loads its save unattended
                                env=dict(os.environ, _NO_DEBUG_HEAP='1', VIBLIVION_LAUNCHER='0'))
        try:
            proc.wait(timeout=timeout or seconds + 300)
            timed_out = False
        except subprocess.TimeoutExpired:
            timed_out = True
            open(trigger, 'w').close()          # ask the debugger for every thread's stack before killing
            for _ in range(20):
                if not os.path.exists(trigger):
                    break
                time.sleep(0.5)
            subprocess.run(['taskkill', '/F', '/T', '/PID', str(proc.pid)], capture_output=True)  # debugger + its game
            proc.wait(timeout=30)
    elapsed = time.time() - t0
    crash = open(os.path.join(rd, 'crash.log'), errors='replace').read()
    harness_log = open(os.path.join(rd, 'Harness.log')).read() if os.path.exists(os.path.join(rd, 'Harness.log')) else ''
    after = snapshot()
    changed = sorted(p for p in set(before) | set(after) if before.get(p) != after.get(p))
    result = {'label': label or 'run', 'build': build, 'save': save, 'res': res, 'overrides': overrides,
              'wall_seconds': round(elapsed, 1), 'timed_out': timed_out,
              'reached_world': 'in world' in harness_log, 'clean_quit': 'quit' in harness_log, 'tour_failed': [l for l in harness_log.splitlines() if 'NOT FOUND' in l or 'timed out' in l],
              'crashed': 'EXCEPTION' in crash, 'crash': crash[max(0, crash.find('EXCEPTION') - 300):].strip()[:4000] if 'EXCEPTION' in crash else '',
              'hang_stacks': crash.split('=== stack dump on request ===', 1)[1][:6000] if 'stack dump' in crash else '',
              'user_files_changed': changed,
              'notes': [l.split(' ', 1)[1] for l in harness_log.splitlines()
                        if l.split(' ', 1)[-1].startswith(('pump ', 'audio '))]}
    result.update(frame_stats(rd, warmup) or {})
    # load time: harness log 'load ... started' -> 'in world' (QPC seconds)
    stamps = {}
    for line in harness_log.splitlines():
        parts = line.split(' ', 1)
        if len(parts) == 2:
            if parts[1].startswith('load '):
                stamps['load'] = float(parts[0])
            elif parts[1] == 'in world':
                stamps['world'] = float(parts[0])
    result['tour'] = tour_stats(rd, harness_log)
    hm = [l for l in harness_log.splitlines() if ' game heap ' in l]
    result['mem_game_heap_mb'] = int(hm[-1].split('game heap ')[1].split(' MB')[0]) if hm else None
    if 'load' in stamps and 'world' in stamps:
        result['load_seconds'] = round(stamps['world'] - stamps['load'], 2)
    result.update(fps_log_stats(rd))
    result.update(phase_stats(rd, warmup))
    if profile:
        result.update(sample_stats(rd, BUILDS[build]['map'], code_range=(0x401000, 0xA00000) if build == 'x86' else (0x140001000, 0x144000000)))
        result.update(load_profile(rd, BUILDS[build]['map'], harness_log, (0x401000, 0xA00000) if build == 'x86' else (0x140001000, 0x144000000)))
        result.update(steady_profile(rd, BUILDS[build]['map'], (0x401000, 0xA00000) if build == 'x86' else (0x140001000, 0x144000000)))
    os.makedirs(os.path.join(rd, 'results'), exist_ok=True)
    out = os.path.join(rd, 'results', time.strftime('%Y%m%d-%H%M%S') + '-' + (label or 'run') + '.json')
    json.dump(result, open(out, 'w'), indent=1)
    if changed:
        print('!!! USER FILES CHANGED:', changed)
    return result


def run_retry(*args, attempts=3, **kw):
    if not NOLOCK:   # private run folders don't share the lock
        acquire_lock()
    try:
        return _run_retry(*args, attempts=attempts, **kw)
    finally:
        release_lock()


def _run_retry(*args, attempts=3, **kw):
    """run(), retried when the game dies before reaching the world (window or surface loss at startup)."""
    for i in range(attempts):
        r = run(*args, **kw)
        if r['reached_world'] or r['timed_out'] or i == attempts - 1:
            r['attempts'] = i + 1
            return r
        print(f"  (startup failure, retrying: {r['label']})", flush=True)


def summary_line(r):
    status = 'CRASH' if r['crashed'] else ('TIMEOUT' if r['timed_out'] else ('ok' if r['clean_quit'] else 'no-quit'))
    return (f"{r['label']:<22} {status:<8} world={'y' if r['reached_world'] else 'n'}  "
            f"avg {r.get('avg_fps')}  med {r.get('median_fps')}  1%low {r.get('low_1pct_fps')}  "
            f"0.1%low {r.get('low_0_1pct_fps')}  max {r.get('max_frame_ms')}ms  hitch {r.get('hitches_over_33ms')}  "
            f"phys {r.get('physics_steps_per_s')}  time {r.get('game_real_ratio')}  load {r.get('load_seconds')}s")


def phase_report(r):
    if not r.get('phases'):
        return ''
    lines = ['  phase      mean ms   p99 ms   max ms']
    for p in PHASES:
        v = r['phases'][p]
        lines.append(f"  {p:<9} {v['mean_ms']:>8} {v['p99_ms']:>8} {v['max_ms']:>8}")
    lines.append(f"  hitch frames (>12 ms): {r['hitch_frames']}; ms spent per phase in them: {r['hitch_blame_ms']}")
    return chr(10).join(lines)


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('setup')
    s.add_argument('--build', default='x86', choices=BUILDS)
    s.add_argument('--save', action='append', default=[])
    r = sub.add_parser('run')
    r.add_argument('--build', default='x86', choices=BUILDS)
    r.add_argument('--save', default='')
    r.add_argument('--seconds', type=float, default=60)
    r.add_argument('--turn', type=float, default=20)
    r.add_argument('--res', default='1280x720')
    r.add_argument('--set', action='append', default=[])
    r.add_argument('--label', default='')
    r.add_argument('--move', type=float, default=0, help='glide forward at N units/s (streaming test)')
    r.add_argument('--celltest', type=int, default=0, help='TES::TestAllCells mode (3 = current worldspace)')
    r.add_argument('--profile', action='store_true', help='sample the main thread; report hot spots in hitch frames')
    r.add_argument('--warmup', type=float, default=5.0)
    r.add_argument('--tour', default='', help='cells to coc through, separated by ;')
    r.add_argument('--dwell', type=float, default=15.0, help='seconds at each tour stop')
    r.add_argument('--timeout', type=float, default=None, help='kill (after a stack dump) after this many seconds')
    w = sub.add_parser('sweep')
    w.add_argument('config')
    a = ap.parse_args()
    if a.cmd == 'setup':
        setup(a.build, a.save)
    elif a.cmd == 'run':
        extra = ([f'General:fHarnessMoveSpeed={a.move}'] if a.move else []) + ([f'General:iHarnessCellTest={a.celltest}'] if a.celltest else [])
        if a.tour:
            extra += [f'General:sHarnessTour={a.tour}', f'General:fHarnessTourDwell={a.dwell}']
            a.seconds = max(a.seconds, a.dwell * (a.tour.count(';') + 2) + 30 * (a.tour.count(';') + 1))
        res = run_retry(a.build, a.save, a.seconds, a.turn, a.res, a.set + extra, a.label, a.warmup, a.timeout, profile=a.profile)
        print(summary_line(res))
        if res.get('tour'):
            print(tour_report(res))
        for grp, d in res.get('load_profile', {}).items():
            print(f"  load time, {grp} ({d['samples']} samples), on the stack:")
            for k, v in d['on_stack_pct'][:10]:
                print(f'    {v:5.1f}%  {k[:110]}')
        for l in res.get('tour_failed', []):
            print('  !', l)
        print(phase_report(res))
        if res.get('hitch_samples'):
            print(f"  {res['hitch_samples']} samples in hitch frames. innermost game function:")
            for k, v in res['hitch_innermost_pct']: print(f'    {v:5.1f}%  {k}')
            print('  on the stack:')
            for k, v in res['hitch_on_stack_pct']: print(f'    {v:5.1f}%  {k}')
    else:
        cfg = json.load(open(a.config))
        base = cfg.get('base', {})
        results = []
        for case in cfg['cases']:
            c = dict(base, **case)
            c['set'] = base.get('set', []) + case.get('set', [])
            res = run_retry(c.get('build', 'x86'), c.get('save', ''), c.get('seconds', 60), c.get('turn', 20),
                      c.get('res', '1280x720'), c['set'], c.get('label', ''), c.get('warmup', 5.0))
            results.append(res)
            print(summary_line(res), flush=True)
        print('\n' + '\n'.join(summary_line(r) for r in results))


if __name__ == '__main__':
    main()
