# Render benchmark runner for macOS. See README.md "Render benchmarks" and
# docs/rendering-research/09-benchmarking-methodology.md.
#
#   python3 -I toolchain/tools/bench/bench.py run --game-dir DIR [--scenes B1,B6|all] [--configs off,user]
#                                                 [--runs 3] [--set Display:iSSAOStrength=0 ...] [--label NAME]
#                                                 [--shots 20,30] [--console "30:cmd;31:cmd"]
#   python3 -I toolchain/tools/bench/bench.py run --game-dir DIR --mark NAME [--save quicksave] [--hour 16.5]
#                                                 [--start 12] [--measure 20] (instead of --scenes)
#   python3 -I toolchain/tools/bench/bench.py marks --game-dir DIR
#   python3 -I toolchain/tools/bench/bench.py summary RUN_DIR
#   python3 -I toolchain/tools/bench/bench.py compare RUN_A [RUN_B] [--a CONFIG] [--b CONFIG]
#   python3 -I toolchain/tools/bench/bench.py cost --game-dir DIR [--effects all|"Contact shadows,Sky ambient"]
#                                                 [--runs 3] [--ultrawide] [--require-mains] [--limits limits.ini]
#   python3 -I toolchain/tools/bench/bench.py restore
#
# A run applies one scene (scenes/*.ini) and one settings set (settings/*.ini, plus --set overrides) to the ini, starts
# the game with the frame profiler on, and collects VkProfile.csv, the harness log and a screenshot. The ini is copied to
# Oblivion.ini.bench-backup first and written back after every run, also when the game crashes or the runner is
# interrupted; `restore` puts it back if the runner itself was killed. Configurations alternate per run (A B A B) to
# spread thermal drift. --mark runs one spot taken in game with F10 Cheats > Teleport > Mark spot (Viblivion-marks.txt
# in the game folder): the save loads, the player goes to the mark's cell or worldspace, then to its position, heading
# and pitch, at the mark's hour; --console adds timed console commands (seconds after the harness starts) to the scene's. Statistics cover the last Measure seconds before the harness quits; frames that created
# pipelines or compiled shaders are reported separately, as are load spikes.
#
# Every run records the measurement conditions before it starts (power source, low power mode, thermal warning, load
# average) and is marked not representative when one is off; --require-mains stops instead (after waiting up to
# --idle-wait seconds for the load to settle). `cost` measures each effect of limits.ini: per scene, alternated runs
# with the effect on and off (the rest as the ini has it), a warm-up run first, and judges the effect's column (or the
# GPU difference) against its limit in a limits table.
import argparse, csv, glob, hashlib, json, os, platform, re, shutil, signal, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.dirname(HERE))
from runlock import RunLock  # noqa: E402
SPIKE_MS = 200.0
COLUMNS = ['gpu_ms', 'cpu_ms', 'gpu_water', 'gpu_offscreen', 'gpu_scene', 'gpu_post', 'gpu_other', 'gpu_fx_ao',
           'gpu_fx_post', 'gpu_fx_tonemap', 'gpu_fx_bloom', 'gpu_fx_depth', 'gpu_fx_cs', 'gpu_fx_fog', 'gpu_fx_vol', 'gpu_fx_shafts', 'gpu_fx_ssr', 'gpu_fx_dof', 'draws', 'fence_ms', 'submit_ms']
EFFECTS = ['gpu_fx_ao', 'gpu_fx_post', 'gpu_fx_tonemap', 'gpu_fx_bloom', 'gpu_fx_depth', 'gpu_fx_cs', 'gpu_fx_fog',
           'gpu_fx_vol', 'gpu_fx_shafts', 'gpu_fx_ssr', 'gpu_fx_dof']
OUTPUTS = ['VkProfile.csv', 'Harness.log', 'FPSFrames.csv', 'FPSPhases.csv', 'RHI.log']
# Other processes' CPU use (in cores, `ps` %CPU summed, the game and the runner left out) above this marks a run not
# representative. The 1-minute load average is recorded too but not judged: it still holds the previous game run (5.2
# right after one, 3.8-4.3 a minute later). With the user's apps open (Slack, Mail, an Android emulator) and no game
# running, the 18-core target Mac read 0.9-1.8 cores on 2026-12-16 (measure-render-costs design.md, "Agent check").
LOAD_LIMIT = 3.0


# ---- measurement conditions -----------------------------------------------------------------------------------------

def _cmd(args):
    try:
        return subprocess.run(args, capture_output=True, text=True, timeout=10).stdout
    except (OSError, subprocess.SubprocessError):
        return ''


def read_conditions():
    """Power source, low power mode, thermal warning and load average, from macOS tools. VIB_BENCH_CONDITIONS
    (battery, lowpower, hot or busy, comma-separated) replaces the matching reading, for testing the marks."""
    batt = _cmd(['pmset', '-g', 'batt'])
    power = 'battery' if "'Battery Power'" in batt else 'mains' if "'AC Power'" in batt else 'unknown'
    pm = _cmd(['pmset', '-g'])
    m = re.search(r'^\s*(?:powermode|lowpowermode)\s+(\d+)', pm, re.M)
    low = bool(m and int(m.group(1)) == 1)
    therm = _cmd(['pmset', '-g', 'therm'])
    # "No thermal warning level has been recorded" when cool; otherwise "... Warning Level = N" or CPU_Speed_Limit.
    hot = any(int(n) > 0 for n in re.findall(r'warning level\s*=\s*(\d+)', therm, re.I)) or \
        any(int(n) < 100 for n in re.findall(r'CPU_Speed_Limit\s*=\s*(\d+)', therm))
    try:
        load = float(_cmd(['sysctl', '-n', 'vm.loadavg']).strip('{} \n').split()[0])
    except (ValueError, IndexError):
        load = -1.0
    busy = 0.0
    for line in _cmd(['ps', '-Ao', 'pcpu=,pid=,comm=']).splitlines():
        parts = line.split(None, 2)
        if len(parts) == 3 and int(parts[1]) != os.getpid() and not parts[2].endswith('/Oblivion'):
            try:
                busy += float(parts[0]) / 100.0
            except ValueError:
                pass
    for o in filter(None, os.environ.get('VIB_BENCH_CONDITIONS', '').split(',')):
        if o == 'battery':
            power = 'battery'
        elif o == 'lowpower':
            low = True
        elif o == 'hot':
            hot = True
        elif o == 'busy':
            busy = max(busy, LOAD_LIMIT + 4.0)
    reasons = []
    if power != 'mains':
        reasons.append(f'power {power}')
    if low:
        reasons.append('low power mode')
    if hot:
        reasons.append('thermal warning')
    if busy > LOAD_LIMIT:
        reasons.append(f'other processes use {busy:.1f} cores > {LOAD_LIMIT:g}')
    return {'power': power, 'low_power': low, 'thermal_warning': hot, 'load1': round(load, 2), 'busy': round(busy, 2),
            'representative': not reasons, 'reasons': reasons}


def check_conditions(a):
    """The conditions before a run. With --require-mains: waits up to --idle-wait s for the load to settle, then
    stops the runner (SystemExit) if the run would not be representative."""
    c = read_conditions()
    if not getattr(a, 'require_mains', False) or c['representative']:
        return c
    t0 = time.time()
    while (c['busy'] > LOAD_LIMIT and c['power'] == 'mains' and not c['low_power'] and not c['thermal_warning']
           and time.time() - t0 < a.idle_wait):
        print(f"bench: waiting for other processes to settle ({c['busy']:.1f} cores > {LOAD_LIMIT:g})", flush=True)
        time.sleep(30)
        c = read_conditions()
    if not c['representative']:
        raise SystemExit(f"bench: --require-mains: not representative ({', '.join(c['reasons'])}); stopped")
    return c


def conditions_text(c):
    if not c:
        return 'conditions unknown'
    busy = f", others {c['busy']:.1f} cores" if 'busy' in c else ''
    s = f"{c['power']}, load {c['load1']:.2f}{busy}" + (', low power mode' if c['low_power'] else '') + \
        (', thermal warning' if c['thermal_warning'] else '')
    return s if c['representative'] else s + ' - NOT REPRESENTATIVE'


# ---- ini fragments --------------------------------------------------------------------------------------------------

def read_fragment(path):
    """[(section, key, value)] in file order; ';' and '#' start comments."""
    out, section = [], None
    for line in open(path, encoding='latin-1'):
        line = line.strip()
        if not line or line[0] in ';#':
            continue
        if line.startswith('[') and line.endswith(']'):
            section = line[1:-1]
            continue
        if '=' in line and section:
            k, v = line.split('=', 1)
            out.append((section, k.strip(), v.strip()))
    return out


def ini_set(text, section, key, value):
    """Sets key=value in [section] of an ini text (keeps its line endings); adds the key or section if missing."""
    nl = '\r\n' if '\r\n' in text else '\n'
    lines = text.split(nl)
    head = None
    for i, l in enumerate(lines):
        if l.strip().lower() == f'[{section.lower()}]':
            head = i
            break
    if head is None:
        if lines and lines[-1] == '':
            lines.pop()
        lines += [f'[{section}]', f'{key}={value}', '']
        return nl.join(lines)
    i = head + 1
    while i < len(lines) and not lines[i].strip().startswith('['):
        if lines[i].split('=', 1)[0].strip().lower() == key.lower() and '=' in lines[i]:
            lines[i] = f'{key}={value}'
            return nl.join(lines)
        i += 1
    lines.insert(head + 1, f'{key}={value}')
    return nl.join(lines)


def parse_set(s):
    sec_key, value = s.split('=', 1)
    section, key = sec_key.split(':', 1)
    return section, key, value


# ---- ini backup -----------------------------------------------------------------------------------------------------

class IniGuard:
    """Backs the ini up, and writes the original bytes back on every restore() and at exit or on a signal."""

    def __init__(self, ini):
        self.ini = ini
        self.backup = ini + '.bench-backup'
        if os.path.exists(self.backup):
            sys.exit(f'bench: {self.backup} exists: a previous run was killed. Run `bench.py restore` first.')
        self.original = open(ini, 'rb').read()
        self.digest = hashlib.sha256(self.original).hexdigest()
        shutil.copy2(ini, self.backup)
        for sig in (signal.SIGINT, signal.SIGTERM, signal.SIGHUP):
            signal.signal(sig, self._signal)

    def _signal(self, signum, frame):
        raise KeyboardInterrupt(f'signal {signum}')

    def write(self, data):
        with open(self.ini, 'wb') as f:
            f.write(data)

    def restore(self):
        self.write(self.original)

    def close(self):
        self.restore()
        if hashlib.sha256(open(self.ini, 'rb').read()).hexdigest() != self.digest:
            sys.exit(f'bench: the restored ini differs from the original; the backup stays at {self.backup}')
        os.remove(self.backup)
        print(f'ini restored, byte-identical (sha256 {self.digest[:12]})')


def cmd_restore(a):
    ini = a.ini or default_ini(a.exe)
    backup = ini + '.bench-backup'
    if not os.path.exists(backup):
        print('bench: no backup to restore')
        return
    shutil.copy2(backup, ini)
    os.remove(backup)
    print(f'restored {ini} from the backup')


# ---- statistics -----------------------------------------------------------------------------------------------------

def pct(values, p):
    if not values:
        return 0.0
    v = sorted(values)
    return v[min(len(v) - 1, int(p / 100.0 * len(v)))]


def analyse(csv_path, measure_s):
    """Statistics of the last measure_s seconds before the harness quit (the final second is left out)."""
    rows = []
    for r in csv.DictReader(open(csv_path)):
        try:
            rows.append({k: float(v) for k, v in r.items() if k and v not in ('', None)})
        except ValueError:
            continue
    if not rows:
        return {'error': 'empty VkProfile.csv'}
    t = 0.0
    for r in rows:
        t += r.get('cpu_ms', 0.0) / 1000.0
        r['t'] = t
    end = rows[-1]['t'] - 1.0
    win = [r for r in rows if end - measure_s <= r['t'] <= end]
    warm = [r for r in win if r.get('pipelines_created', 0) > 0 or r.get('shaders_compiled', 0) > 0]
    spikes = [r for r in win if r.get('cpu_ms', 0) > SPIKE_MS]
    skip = {id(r) for r in warm} | {id(r) for r in spikes}
    steady = [r for r in win if id(r) not in skip]
    out = {'frames': len(win), 'seconds': round(measure_s, 1), 'fps': round(len(win) / measure_s, 1) if measure_s else 0,
           'warmup_frames': len(warm), 'load_spikes': len(spikes),
           'pipelines_created': int(sum(r.get('pipelines_created', 0) for r in win)),
           'shaders_compiled': int(sum(r.get('shaders_compiled', 0) for r in win)), 'columns': {}}
    if warm:
        out['warmup_gpu_ms_mean'] = round(sum(r.get('gpu_ms', 0) for r in warm) / len(warm), 3)
        out['warmup_cpu_ms_mean'] = round(sum(r.get('cpu_ms', 0) for r in warm) / len(warm), 3)
    for c in COLUMNS:
        v = [r[c] for r in steady if c in r]
        if v:
            out['columns'][c] = {'mean': round(sum(v) / len(v), 3), 'p50': round(pct(v, 50), 3),
                                 'p95': round(pct(v, 95), 3), 'p99': round(pct(v, 99), 3)}
    return out


def aggregate(runs):
    """Mean over runs of each column's statistics, plus the spread (max - min) of the run means."""
    ok = [r for r in runs if 'columns' in r]
    if not ok:
        return {}
    agg = {'runs': len(ok), 'fps': round(sum(r['fps'] for r in ok) / len(ok), 1),
           'warmup_frames': sum(r['warmup_frames'] for r in ok), 'load_spikes': sum(r['load_spikes'] for r in ok),
           'pipelines_created': sum(r['pipelines_created'] for r in ok), 'columns': {},
           'representative': all(r.get('conditions', {}).get('representative', False) for r in ok),
           'conditions_known': all('conditions' in r for r in ok)}
    for c in COLUMNS:
        stats = [r['columns'][c] for r in ok if c in r['columns']]
        if not stats:
            continue
        agg['columns'][c] = {k: round(sum(s[k] for s in stats) / len(stats), 3) for k in ('mean', 'p50', 'p95', 'p99')}
        means = [s['mean'] for s in stats]
        agg['columns'][c]['spread'] = round(max(means) - min(means), 3)
    return agg


# ---- running --------------------------------------------------------------------------------------------------------

def default_ini(exe):
    return os.path.join(os.path.dirname(os.path.abspath(exe)), 'My Games', 'Oblivion', 'Oblivion.ini')


def resolve_save(saves_dir, prefix):
    hits = sorted(glob.glob(os.path.join(saves_dir, glob.escape(prefix) + '*.ess')))
    exact = [h for h in hits if os.path.basename(h)[len(prefix):][:1] in (' ', '.', '-')]
    if not exact:
        sys.exit(f'bench: no save starting with "{prefix}" in {saves_dir}')
    return os.path.splitext(os.path.basename(exact[0]))[0]


def scene_files(spec):
    files = sorted(glob.glob(os.path.join(HERE, 'scenes', '*.ini')))
    if spec == 'all':
        return files
    want = [s.strip().upper() for s in spec.split(',') if s.strip()]
    out = []
    for w in want:
        hit = [f for f in files if os.path.basename(f).upper().split('-')[0] == w]
        if not hit:
            sys.exit(f'bench: unknown scene {w}')
        out += hit
    return out


# ---- marks (F10 Cheats > Teleport > Mark spot) ----------------------------------------------------------------------

MARKS_FILE = 'Viblivion-marks.txt'


def read_marks(game_dir):
    """[(name, kind, place, (x, y, z), heading, pitch, hour, mode)] from the game folder's marks file (mode 0 the
    player, 1 the player with collision off, 2 the free camera)."""
    path = os.path.join(game_dir, MARKS_FILE)
    out = []
    if not os.path.exists(path):
        return out
    for line in open(path, encoding='latin-1'):
        f = [x.strip() for x in line.split('|')]
        if len(f) < 6 or line.lstrip().startswith(';'):
            continue
        kind, place = f[1].split(None, 1)
        x, y, z = (float(v) for v in f[2].split())
        heading, pitch = (float(v) for v in f[3].split())
        out.append((f[0], kind, place, (x, y, z), heading, pitch, float(f[4]), int(f[5])))
    return out


def find_mark(game_dir, name):
    marks = read_marks(game_dir)
    hits = [m for m in marks if m[0] == name] or [m for m in marks if m[0].lower().startswith(name.lower())]
    if not hits:
        sys.exit(f'bench: no mark "{name}" in {os.path.join(game_dir, MARKS_FILE)} (bench.py marks lists them)')
    return hits[-1]


def mark_scene(a, game_dir, out):
    """Writes a scene fragment for --mark into the run folder and returns its path."""
    name, kind, place, (x, y, z), heading, pitch, hour, mode = find_mark(game_dir, a.mark)
    go = f'coc {place}' if kind == 'interior' else f'player.positionworld {x:.0f} {y:.0f} {z:.0f} {heading:.0f} {place}'
    cmds = ['1:set timescale to 1', f'2:{go}']
    if mode in (1, 2):   # with the free camera too: the player then floats at the camera instead of falling
        cmds.append('6:tcl')
    # The player there (also with the free camera: the cell around the camera loads with the player), then the camera.
    cmds += [f'7:player.setpos x {x:.0f}', f'7.2:player.setpos y {y:.0f}', f'7.4:player.setpos z {z:.0f}',
             f'7.6:player.setangle z {heading:.1f}', f'7.8:player.setangle x {pitch:.1f}']
    if mode == 2:
        cmds.append(f'8:FlyCam {x:.1f} {y:.1f} {z:.1f} {heading:.2f} {pitch:.2f}')
    path = os.path.join(out, 'M-' + ''.join(c if c.isalnum() or c in '-_' else '_' for c in name) + '.ini')
    with open(path, 'w', encoding='latin-1') as f:
        f.write(f'; Mark {name}: {kind} {place} at {x:.0f} {y:.0f} {z:.0f}, heading {heading:.1f}, pitch {pitch:.1f}\n')
        f.write(f'[Bench]\nSave={a.save}\nStart={a.start:g}\nMeasure={a.measure:g}\n')
        f.write(f'[General]\nfHarnessGameHour={a.hour if a.hour is not None else hour:g}\n')
        f.write('sHarnessConsole=' + ';'.join(cmds) + '\n')
    return path


def cmd_marks(a):
    game_dir = a.game_dir or os.environ.get('OBLIVION_DIR', '')
    for name, kind, place, pos, heading, pitch, hour, mode in read_marks(game_dir):
        print(f'{name}: {kind} {place} at {pos[0]:.0f} {pos[1]:.0f} {pos[2]:.0f}, heading {heading:.1f}, '
              f'pitch {pitch:.1f}, hour {hour:.2f}, {("player", "player, no collision", "free camera")[mode]}')


def machine_info(env):
    info = {'date': time.strftime('%Y-%m-%d %H:%M:%S'), 'macos': platform.mac_ver()[0], 'machine': platform.machine(),
            'vk_driver_files': env.get('VK_DRIVER_FILES', '') or env.get('VK_ICD_FILENAMES', '')}
    try:
        info['commit'] = subprocess.run(['git', '-C', REPO, 'describe', '--always', '--dirty'], capture_output=True,
                                        text=True).stdout.strip()
    except OSError:
        pass
    try:
        info['chip'] = subprocess.run(['sysctl', '-n', 'machdep.cpu.brand_string'], capture_output=True,
                                      text=True).stdout.strip()
    except OSError:
        pass
    return info


def run_one(a, guard, game_dir, scene, cfg_name, cfg_sets, run_dir):
    frag = read_fragment(scene)
    bench = {k.lower(): v for s, k, v in frag if s.lower() == 'bench'}
    start = float(bench.get('start', 15))
    measure = float(bench.get('measure', 30))
    saves = os.path.join(os.path.dirname(a.ini), 'Saves')
    save = resolve_save(saves, bench.get('save', 'Save 9'))
    text = guard.original.decode('latin-1')
    # Harness defaults first, so keys left in the ini by other tools cannot leak into the scene.
    for sec, k, v in [('General', 'sHarnessConsole', ''), ('General', 'sHarnessTour', ''),
                      ('General', 'fHarnessTurnRate', '0'), ('General', 'fHarnessMoveSpeed', '0'),
                      ('General', 'iHarnessCellTest', '0'), ('General', 'fHarnessGameHour', '-1'),
                      # No intro movies or missing-content dialog, as vibctl starts its runs.
                      ('General', 'SIntroSequence', ''), ('General', 'sMainMenuMovieIntro', ''),
                      ('General', 'bDisplayMissingContentDialogue', '0')]:
        text = ini_set(text, sec, k, v)
    for sec, k, v in cfg_sets:
        text = ini_set(text, sec, k, v)
    console = ''
    for sec, k, v in frag:
        if sec.lower() != 'bench':
            text = ini_set(text, sec, k, v)
            if sec == 'General' and k == 'sHarnessConsole':
                console = v
    if a.console:   # appended to the scene's console commands
        text = ini_set(text, 'General', 'sHarnessConsole', ';'.join(c for c in (console, a.console) if c))
    for s in a.set:   # --set overrides the scene too (its console commands, hour)
        text = ini_set(text, *parse_set(s))
    shot = max(start - 1, 1)
    shots = sorted({shot} | {float(t) for t in a.shots.split(',') if t.strip()})
    for sec, k, v in [('General', 'sHarnessLoadSave', save), ('General', 'fHarnessQuitAfter', f'{start + measure + 1:g}'),
                      ('General', 'sHarnessShots', ','.join(f'{t:g}' for t in shots)), ('General', 'iHarnessShotMethod', '1'),
                      ('General', 'bHarnessConsoleLog', '1'), ('General', 'bHarnessGodMode', '1'),
                      ('General', 'bHarnessAlwaysActive', '1'), ('Display', 'bVkProfile', '1')]:
        text = ini_set(text, sec, k, v)
    for f in OUTPUTS + [os.path.basename(p) for p in glob.glob(os.path.join(game_dir, 'HarnessShot_*'))]:
        p = os.path.join(game_dir, f)
        if os.path.exists(p):
            os.remove(p)
    os.makedirs(run_dir, exist_ok=True)
    cond = check_conditions(a)
    guard.write(text.encode('latin-1'))
    t0 = time.time()
    status = 'ok'
    with open(os.path.join(run_dir, 'game.log'), 'w') as log:
        # VIBLIVION_BACKGROUND: the game opens behind the user's apps and takes no focus or mouse until clicked.
        env = dict(os.environ, VIBLIVION_BACKGROUND='1')
        proc = subprocess.Popen([os.path.abspath(a.exe)], cwd=game_dir, stdout=log, stderr=subprocess.STDOUT, env=env)
        try:
            proc.wait(timeout=start + measure + a.load_timeout)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()
            status = 'timeout'
        except KeyboardInterrupt:
            proc.kill()
            proc.wait()
            raise
        finally:
            guard.restore()
    if status == 'ok' and proc.returncode != 0:
        status = f'exit {proc.returncode}'
    for f in OUTPUTS:
        p = os.path.join(game_dir, f)
        if os.path.exists(p):
            shutil.move(p, os.path.join(run_dir, f))
    for p in glob.glob(os.path.join(game_dir, 'HarnessShot_*')):
        t = os.path.splitext(os.path.basename(p))[0][len('HarnessShot_'):]
        name = 'shot' if t == f'{shot:g}' else f'shot_{t}'   # the default shot keeps its name (image diff)
        shutil.move(p, os.path.join(run_dir, name + os.path.splitext(p)[1]))
    csv_path = os.path.join(run_dir, 'VkProfile.csv')
    res = analyse(csv_path, measure) if os.path.exists(csv_path) else {'error': 'no VkProfile.csv'}
    res.update(status=status, wall_s=round(time.time() - t0, 1), save=save, conditions=cond)
    hlog = os.path.join(run_dir, 'Harness.log')
    if os.path.exists(hlog):
        res['harness'] = [l.strip() for l in open(hlog, errors='replace') if 'console' in l or 'player at' in l][-8:]
    return res


def check_game(a):
    game_dir = a.game_dir or os.environ.get('OBLIVION_DIR', '')
    if not game_dir or not os.path.isdir(os.path.join(game_dir, 'Data')):
        sys.exit('bench: pass --game-dir (or set OBLIVION_DIR) to the folder holding the game\'s Data')
    a.ini = a.ini or default_ini(a.exe)
    if not os.path.exists(a.exe) or not os.path.exists(a.ini):
        sys.exit(f'bench: missing {a.exe if not os.path.exists(a.exe) else a.ini}')
    return game_dir


def cmd_run(a):
    game_dir = check_game(a)
    configs = []
    for name in a.configs.split(','):
        path = os.path.join(HERE, 'settings', name + '.ini')
        if not os.path.exists(path):
            sys.exit(f'bench: unknown settings set {name}')
        configs.append((name, read_fragment(path) + [parse_set(s) for s in a.set]))
    out = os.path.join(a.out, time.strftime('%Y%m%d-%H%M%S') + (f'-{a.label}' if a.label else ''))
    if a.mark:
        find_mark(game_dir, a.mark)   # before the run folder exists
    os.makedirs(out)
    scenes = [mark_scene(a, game_dir, out)] if a.mark else scene_files(a.scenes)
    results = run_suite(a, game_dir, scenes, configs, out)
    write_summary(out, results)
    print(f'results: {out}')


def run_suite(a, game_dir, scenes, configs, out, extra_meta=None):
    """Runs every scene with the configurations alternated (A B A B), a warm-up run first with --warmup; writes and
    returns results.json's content."""
    meta = machine_info(os.environ)
    meta.update(scenes=[os.path.basename(s) for s in scenes], configs=[c[0] for c in configs], runs=a.runs, set=a.set,
                exe=os.path.abspath(a.exe), conditions_before=read_conditions(), load_limit=LOAD_LIMIT)
    meta.update(extra_meta or {})
    results = {'meta': meta, 'scenes': {}}
    # The run lock shared with vibctl (toolchain/tools/runlock.py): one run at a time on this game folder.
    lock = RunLock(game_dir)
    if not lock.take(wait=not a.no_wait, on_wait=lambda h: print(f'bench: waiting for the run lock ({h})', flush=True)):
        shutil.rmtree(out, ignore_errors=True)
        sys.exit(f'bench: another run holds the lock ({lock.holder()})')
    lock.write(tool='bench', run=out)
    guard = IniGuard(a.ini)
    try:
        for scene in scenes:
            sid = os.path.splitext(os.path.basename(scene))[0]
            results['scenes'][sid] = {c[0]: {'runs': []} for c in configs}
            if a.warmup:
                print(f'{sid}: warm-up run', flush=True)
                run_one(a, guard, game_dir, scene, configs[0][0], configs[0][1], os.path.join(out, sid, 'warmup'))
            for k in range(a.runs):
                for name, sets in configs:
                    rd = os.path.join(out, sid, name, f'run{k + 1}')
                    r = run_one(a, guard, game_dir, scene, name, sets, rd)
                    results['scenes'][sid][name]['runs'].append(r)
                    g = r.get('columns', {}).get('gpu_ms', {})
                    print(f"{sid} {name} run{k + 1}: {r['status']}  gpu {g.get('mean', 0):.2f} ms (p95 {g.get('p95', 0):.2f})  "
                          f"fps {r.get('fps', 0)}  warm-up {r.get('warmup_frames', '-')}  spikes {r.get('load_spikes', '-')}"
                          f"  [{conditions_text(r.get('conditions'))}]"
                          + (f"  ERROR {r['error']}" if 'error' in r else ''), flush=True)
            for name, _ in configs:
                results['scenes'][sid][name]['summary'] = aggregate(results['scenes'][sid][name]['runs'])
            json.dump(results, open(os.path.join(out, 'results.json'), 'w'), indent=1)
    finally:
        guard.close()
        lock.release()
    return results


# ---- cost mode ------------------------------------------------------------------------------------------------------

def read_limits(path):
    """limits.ini as [{name, column, shared, scenes, on, off, limit, source}] in file order."""
    rows, cur = [], None
    for sec, k, v in read_fragment(path):
        if cur is None or cur['name'] != sec:
            cur = {'name': sec, 'column': '', 'shared': [], 'scenes': [], 'on': [], 'off': [], 'limit': None,
                   'source': ''}
            rows.append(cur)
        k = k.lower()
        if k in ('on', 'off'):
            cur[k] = [parse_set(x.strip()) for x in v.split(';') if x.strip()]
        elif k in ('scenes', 'shared'):
            cur[k] = [x.strip() for x in v.split(',') if x.strip()]
        elif k == 'limit':
            cur['limit'] = float(v)
        else:
            cur[k] = v
    return rows


def slug(name):
    return re.sub(r'[^a-z0-9]+', '-', name.lower()).strip('-')


def pair_cost(off, on, column):
    """The effect's cost from alternated off/on runs: per pair (run k off, run k on) the column's mean on minus off;
    the mean of those, their spread (max - min), and the same for the total GPU time."""
    def diffs(c):
        out = []
        for a, b in zip(off['runs'], on['runs']):
            ca, cb = a.get('columns', {}).get(c), b.get('columns', {}).get(c)
            if ca and cb:
                out.append(cb['mean'] - ca['mean'])
        return out
    d, g = diffs(column), diffs('gpu_ms')
    res = {'pairs': len(d)}
    if d:
        res.update(cost=round(sum(d) / len(d), 3), spread=round(max(d) - min(d), 3), costs=[round(x, 3) for x in d])
    if g:
        res.update(gpu_diff=round(sum(g) / len(g), 3), gpu_diff_spread=round(max(g) - min(g), 3))
    return res


def cmd_cost(a):
    game_dir = check_game(a)
    rows = read_limits(a.limits)
    if a.effects != 'all':
        want = [e.strip().lower() for e in a.effects.split(',')]
        rows = [r for r in rows if r['name'].lower() in want or slug(r['name']) in want]
        if not rows:
            sys.exit(f'bench: no effect {a.effects} in {a.limits}')
    for r in rows:
        if r['limit'] is not None and a.limit_scale != 1.0:
            r['limit'] = round(r['limit'] * a.limit_scale, 4)
    sets = [parse_set(x) for x in a.set]
    if a.ultrawide:
        sets += [('Display', 'iSize W', '3440'), ('Display', 'iSize H', '1378')]
    user = read_fragment(os.path.join(HERE, 'settings', 'user.ini'))
    out = os.path.join(a.out, time.strftime('%Y%m%d-%H%M%S') + '-cost' + ('-ultrawide' if a.ultrawide else '') +
                       (f'-{a.label}' if a.label else ''))
    os.makedirs(out)
    a.warmup = True
    combined = {'meta': {}, 'scenes': {}, 'cost': {}}
    for r in rows:
        if r['column'] not in COLUMNS:
            print(f"bench: {r['name']}: column {r['column']} is not in the profiler; skipped", flush=True)
            combined['cost'][r['name']] = {'skipped': f"column {r['column']} not in the profiler", 'row': r}
            continue
        scenes = scene_files(','.join(r['scenes']))
        configs = [('off', user + sets + r['off']), ('on', user + sets + r['on'])]
        print(f"== {r['name']}: {', '.join(r['scenes'])}, {a.runs} run(s) per side, limit {r['limit']} ms", flush=True)
        res = run_suite(a, game_dir, scenes, configs, os.path.join(out, slug(r['name'])),
                        {'effect': r['name'], 'ultrawide': a.ultrawide})
        combined['meta'] = dict(res['meta'], effect=None, configs=['off', 'on'])
        entry = {'row': r, 'scenes': {}}
        for sid, cfgs in res['scenes'].items():
            combined['scenes'][f"{slug(r['name'])}/{sid}"] = cfgs
            c = pair_cost(cfgs['off'], cfgs['on'], r['column'])
            c['representative'] = bool(cfgs['off'].get('summary', {}).get('representative')
                                       and cfgs['on'].get('summary', {}).get('representative'))
            c['shared'] = {x: cfgs['on'].get('summary', {}).get('columns', {}).get(x, {}).get('mean') for x in r['shared']}
            entry['scenes'][sid] = c
        combined['cost'][r['name']] = entry
        json.dump(combined, open(os.path.join(out, 'results.json'), 'w'), indent=1)
    combined['meta']['ultrawide'] = a.ultrawide
    json.dump(combined, open(os.path.join(out, 'results.json'), 'w'), indent=1)
    write_summary(out, combined)
    print(f'results: {out}')
    fails = [(e, sid) for e, d in combined['cost'].items() for sid, c in d.get('scenes', {}).items()
             if verdict(d['row'], c, a.ultrawide) == 'FAIL']
    return 1 if fails else 0


def verdict(row, c, ultrawide):
    if 'cost' not in c:
        return 'no data'
    if ultrawide:
        return 'no verdict (ultrawide)'
    if not c.get('representative'):
        return 'no verdict (not representative)'
    if row.get('limit') is None:
        return 'no limit'
    return 'pass' if c['cost'] <= row['limit'] else 'FAIL'


def limits_table(results):
    uw = results.get('meta', {}).get('ultrawide')
    lines = ['## Limits' + (' (ultrawide 3440x1378: reported without a verdict)' if uw else ''), '',
             'Cost: the mean over the off/on run pairs of the effect\'s column on minus off (for `gpu_ms` effects the '
             'GPU time difference); spread: max - min of the pair differences. GPU diff: the total GPU time on minus off, '
             'as a check that the column holds the whole cost.', '',
             '| effect | scene | column | cost ms | spread | GPU diff | shared | limit | verdict | source |',
             '|---|---|---|---|---|---|---|---|---|---|']
    for name, d in results['cost'].items():
        if 'skipped' in d:
            lines.append(f"| {name} | | {d['row']['column']} | | | | | {d['row']['limit']} | skipped: {d['skipped']} | "
                         f"{d['row']['source']} |")
            continue
        r = d['row']
        for sid, c in d['scenes'].items():
            shared = ', '.join(f"{k} {v:.2f}" for k, v in c.get('shared', {}).items() if v is not None)
            lines.append(f"| {name} | {sid} | {r['column']} | {c.get('cost', float('nan')):.2f} | "
                         f"{c.get('spread', float('nan')):.2f} | {c.get('gpu_diff', float('nan')):+.2f} | {shared} | "
                         f"{r['limit']} | {verdict(r, c, uw)} | {r['source']} |")
    return lines + ['']


# ---- reports --------------------------------------------------------------------------------------------------------

def first_shot(run_root, sid, cfg):
    shots = sorted(glob.glob(os.path.join(run_root, sid, cfg, 'run*', 'shot.*')))
    return shots[0] if shots else None


def fmt(c, key='mean'):
    return f"{c[key]:.2f}" if c else '-'


def write_summary(out, results):
    sys.path.insert(0, HERE)
    import imagediff
    m = results['meta']
    lines = [f"# Benchmark {os.path.basename(out)}", '',
             f"Commit {m.get('commit', '?')}, macOS {m.get('macos', '?')}, {m.get('chip', '?')}, driver "
             f"{m.get('vk_driver_files') or 'default (MoltenVK)'}, {m.get('runs')} run(s) per configuration. "
             f"GPU and CPU in ms; statistics leave out warm-up frames and load spikes. Label: measured.", '',
             f"Conditions before the runs: {conditions_text(m.get('conditions_before'))}.", '']
    for sid, cfgs in results['scenes'].items():
        lines += [f'## {sid}', '',
                  '| config | runs | fps | GPU mean | p50 | p95 | p99 | spread | CPU mean | CPU p99 | draws | AO | post | tonemap | bloom | depth pyramid | contact shadows | height fog | volumetric lighting | sun shafts | reflections | depth of field | scene | warm-up | spikes |',
                  '|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|']
        base = None
        for name, d in cfgs.items():
            s = d.get('summary') or {}
            c = s.get('columns', {})
            g, cpu = c.get('gpu_ms'), c.get('cpu_ms')
            if not s:
                lines.append(f'| {name} | 0 | failed | | | | | | | | | | | | | | | | | | | | | | |')
                continue
            lines.append(f"| {name} | {s['runs']} | {s['fps']} | {fmt(g)} | {fmt(g, 'p50')} | {fmt(g, 'p95')} | {fmt(g, 'p99')} | "
                         f"{fmt(g, 'spread')} | {fmt(cpu)} | {fmt(cpu, 'p99')} | {fmt(c.get('draws'))} | "
                         + ' | '.join(fmt(c.get(e)) for e in EFFECTS) + f" | {fmt(c.get('gpu_scene'))} | "
                         f"{s['warmup_frames']} | {s['load_spikes']} |")
            if base is None:
                base = (name, g)
            elif g and base[1]:
                lines.append(f"| {name} vs {base[0]} | | | {g['mean'] - base[1]['mean']:+.2f} | | {g['p95'] - base[1]['p95']:+.2f} | | | | | | | | | | | | | | | | | | | |")
        names = list(cfgs)
        shot_a = first_shot(out, sid, names[0])
        for name in names[1:]:
            shot_b = first_shot(out, sid, name)
            if shot_a and shot_b:
                try:
                    lines += ['', f'Image {names[0]} → {name}:', '```', imagediff.describe(imagediff.stats(shot_a, shot_b, 2, 0.85)), '```']
                except Exception as e:  # a missing or odd screenshot must not lose the timing summary
                    lines += ['', f'Image {names[0]} → {name}: {e}']
        for name in names:
            for k, r in enumerate(cfgs[name]['runs']):
                c = r.get('conditions')
                if not c or not c.get('representative'):
                    lines.append(f"- {name} run{k + 1}: {conditions_text(c)}")
                if r.get('status') != 'ok' or 'error' in r or r.get('load_spikes') or r.get('pipelines_created'):
                    lines.append(f"- {name} run{k + 1}: {r.get('status')} {r.get('error', '')} spikes {r.get('load_spikes')} "
                                 f"pipelines {r.get('pipelines_created')}".rstrip())
        lines.append('')
    if 'cost' in results:
        lines += limits_table(results)
    open(os.path.join(out, 'summary.md'), 'w').write('\n'.join(lines))
    print('\n'.join(lines))


def cmd_summary(a):
    write_summary(a.run, json.load(open(os.path.join(a.run, 'results.json'))))


def cmd_compare(a):
    sys.path.insert(0, HERE)
    import imagediff
    ra = json.load(open(os.path.join(a.run_a, 'results.json')))
    run_b = a.run_b or a.run_a
    rb = json.load(open(os.path.join(run_b, 'results.json')))
    print(f'A = {a.run_a} {a.a or ""}\nB = {run_b} {a.b or ""}\n')
    for sid, cfgs in ra['scenes'].items():
        if sid not in rb['scenes']:
            continue
        pairs = [(a.a, a.b)] if a.a or a.b else [(c, c) for c in cfgs if c in rb['scenes'][sid]]
        for ca, cb in pairs:
            ca, cb = ca or list(cfgs)[0], cb or list(rb['scenes'][sid])[0]
            sa = cfgs.get(ca, {}).get('summary', {}).get('columns', {})
            sb = rb['scenes'][sid].get(cb, {}).get('summary', {}).get('columns', {})
            if not sa or not sb:
                continue
            print(f'{sid}  {ca} → {cb}')
            for c in COLUMNS:
                if c in sa and c in sb and (sa[c]['mean'] or sb[c]['mean']):
                    print(f"  {c:15s} {sa[c]['mean']:8.2f} → {sb[c]['mean']:8.2f}  ({sb[c]['mean'] - sa[c]['mean']:+.2f}; "
                          f"p95 {sb[c]['p95'] - sa[c]['p95']:+.2f}; spread {sa[c]['spread']:.2f}/{sb[c]['spread']:.2f})")
            shot_a, shot_b = first_shot(a.run_a, sid, ca), first_shot(run_b, sid, cb)
            if shot_a and shot_b:
                print('  ' + imagediff.describe(imagediff.stats(shot_a, shot_b, 2, 0.85)).replace('\n', '\n  '))
            print()


def main():
    ap = argparse.ArgumentParser(description='Render benchmark runner (macOS).')
    ap.add_argument('--exe', default=os.path.join(REPO, 'build', 'macos', 'Oblivion'))
    ap.add_argument('--ini', default='', help='default: <exe dir>/My Games/Oblivion/Oblivion.ini')
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('--game-dir', default='')
    r.add_argument('--scenes', default='all', help='comma-separated IDs (B1,B6) or all')
    r.add_argument('--configs', default='off,user', help='settings sets from settings/, alternated per run')
    r.add_argument('--runs', type=int, default=1)
    r.add_argument('--set', action='append', default=[],
                   help='Section:Key=Value, applied to every configuration, after the scene (it overrides the scene)')
    r.add_argument('--shots', default='', help='extra screenshot times in s after the harness starts, kept as shot_<t>.png')
    r.add_argument('--warmup', action='store_true', help='one discarded run per scene first (fills the caches)')
    r.add_argument('--label', default='')
    r.add_argument('--no-wait', action='store_true', help='fail at once if another run holds the run lock')
    r.add_argument('--out', default=os.path.join(REPO, 'build', 'macos', 'bench'))
    r.add_argument('--load-timeout', type=float, default=240.0, help='seconds allowed beyond the scene for loading')
    r.add_argument('--console', default='', help='"T:command;T:command" (s after the harness starts), added to the scene\'s')
    r.add_argument('--mark', default='', help='run at a spot from Viblivion-marks.txt (name or prefix) instead of --scenes')
    r.add_argument('--save', default='quicksave', help='with --mark: the save to load first')
    r.add_argument('--hour', type=float, default=None, help='with --mark: the game hour (default: the mark\'s)')
    r.add_argument('--start', type=float, default=12.0, help='with --mark: seconds before the measurement')
    r.add_argument('--measure', type=float, default=20.0, help='with --mark: seconds measured')
    m = sub.add_parser('marks')
    m.add_argument('--game-dir', default='')
    s = sub.add_parser('summary')
    s.add_argument('run')
    c = sub.add_parser('compare')
    c.add_argument('run_a')
    c.add_argument('run_b', nargs='?')
    c.add_argument('--a', default='', help='configuration of A (default: same names in both)')
    c.add_argument('--b', default='')
    k = sub.add_parser('cost')
    k.add_argument('--game-dir', default='')
    k.add_argument('--effects', default='all', help='comma-separated effect names from limits.ini (or all)')
    k.add_argument('--runs', type=int, default=3, help='measured runs per side (a warm-up run comes first)')
    k.add_argument('--limits', default=os.path.join(HERE, 'limits.ini'))
    k.add_argument('--limit-scale', type=float, default=1.0, help='multiply every limit (a test of the FAIL verdict)')
    k.add_argument('--ultrawide', action='store_true', help='the 3440x1378 window instead of the ini\'s size')
    k.add_argument('--set', action='append', default=[], help='Section:Key=Value for both sides')
    k.add_argument('--shots', default='')
    k.add_argument('--console', default='')
    k.add_argument('--label', default='')
    k.add_argument('--no-wait', action='store_true')
    k.add_argument('--out', default=os.path.join(REPO, 'build', 'macos', 'bench'))
    k.add_argument('--load-timeout', type=float, default=240.0)
    for p in (r, k):
        p.add_argument('--require-mains', action='store_true',
                       help='stop instead of running when the run would not be representative')
        p.add_argument('--idle-wait', type=float, default=600.0,
                       help='with --require-mains: seconds to wait for the load average to settle before stopping')
    sub.add_parser('restore')
    a = ap.parse_args()
    try:
        rc = {'run': cmd_run, 'summary': cmd_summary, 'compare': cmd_compare, 'restore': cmd_restore, 'marks': cmd_marks,
              'cost': cmd_cost}[a.cmd](a)
        if rc:
            sys.exit(rc)
    except KeyboardInterrupt as e:
        sys.exit(f'bench: interrupted ({e or "Ctrl+C"}); the game was stopped and the ini restored')


if __name__ == '__main__':
    main()
