# vibctl: talks to a running development build over its control channel (src/DevTools, docs/live-control.md).
#
#   vibctl start [--save NAME] [--mark NAME] [--set Section:Key=Value ...] [--label L]   a short run of its own
#   vibctl state | get Section:Key | set Section:Key VALUE | console [--ref REF] "CMD"
#   vibctl cam X Y Z [HEADING PITCH] | cam off | mark NAME | focus REF [--angle front|side|top|45]
#   vibctl move REF X Y Z [HEADING] | move REF --to player|crosshair | move REF --to mark NAME
#   vibctl freeze REF | unfreeze REF|all | ref REF | refs [--radius R] [--all]
#     (REF: a form ID in hex, player or crosshair)
#   vibctl wait in-world | frames N | seconds S | shaders-idle | fade [--timeout S]
#   vibctl events [--since S] [--type T] | shot [X0 Y0 X1 Y1] [--scale S] | ping | quit | stop | runs
#   vibctl rows | sweep-settings [--only TEXT]
#   vibctl probe [X Y] | probe off | pick [X Y] | region NAME|X0 Y0 X1 Y1 BUFFER | line X0 Y0 X1 Y1 BUFFER
#   vibctl temporal NAME|X0 Y0 X1 Y1 BUFFER [--frames N] | draws [--max N] | coverage [NAME|X0 Y0 X1 Y1]
#   vibctl view BUFFER|off
#   vibctl check FILE.chk ...
#
# Which game: --port N, or --attach user (the user's own game), else the current run (build/<platform>/runs/
# current.json), else the only game listening. Output is compact; --json prints the raw reply.
# Exit codes: 0 ok, 1 the command failed, 2 no game, 3 a timeout.
#
# Python 3, standard library only; run with python3 -I (the vibctl wrapper does).
import argparse, datetime, fnmatch, glob, json, os, platform, re, shlex, shutil, signal, socket, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.join(HERE, '..', 'bench'))
sys.path.insert(0, os.path.join(HERE, '..'))
from bench import ini_set, parse_set  # noqa: E402
from runlock import RunLock  # noqa: E402

EXIT_OK, EXIT_FAILED, EXIT_NO_GAME, EXIT_TIMEOUT = 0, 1, 2, 3
RUN_LIMIT = 600            # seconds; the game quits itself (fHarnessMaxRunTime) and the watchdog kills it 30 s later
# Files the game writes in its working folder: never linked from the game folder, so a run writes its own.
OUTPUT_PATTERNS = ('*.log', '*.csv', 'HarnessShot_*', '*.png', '*.bmp', 'VkShaderFail_*', 'VkTrace*', 'Shots',
                   'vibctl.port', 'My Games', 'Local', 'Viblivion-reports')


class Failed(Exception):
    def __init__(self, message, code=EXIT_FAILED):
        super().__init__(message)
        self.code = code


# ---- paths ----------------------------------------------------------------------------------------------------------

def build_dir(a):
    if a.build:
        return os.path.abspath(a.build)
    name = {'Darwin': 'macos', 'Linux': 'linux', 'Windows': 'windows'}.get(platform.system(), 'macos')
    return os.path.join(REPO, 'build', name)


def exe_path(build):
    for name in ('Oblivion', 'Oblivion.exe', 'Oblivion64', 'Oblivion64.exe'):
        p = os.path.join(build, name)
        if os.path.isfile(p):
            return p
    raise Failed(f'no game binary in {build}: build it first', EXIT_NO_GAME)


def game_dir(a, build):
    d = a.game_dir or os.environ.get('OBLIVION_DIR', '')
    if not d:
        cache = os.path.join(build, 'CMakeCache.txt')
        if os.path.exists(cache):
            for line in open(cache, encoding='latin-1'):
                if line.startswith('VIBLIVION_GAME_DIR:'):
                    d = line.split('=', 1)[1].strip()
    if not d or not os.path.isdir(os.path.join(d, 'Data')):
        raise Failed('pass --game-dir (or set OBLIVION_DIR) to the folder holding the game\'s Data')
    return os.path.abspath(d)


def user_base(build):
    """The folder the game takes as its user folder without VIBLIVION_USER_DIR (FilesPosix.cpp SHGetFolderPathA)."""
    if os.environ.get('VIBLIVION_USER_DIR'):
        return os.environ['VIBLIVION_USER_DIR']
    if platform.system() == 'Darwin':
        legacy = os.path.expanduser('~/Library/Application Support/viblivion')
    else:
        legacy = os.path.join(os.environ.get('XDG_DATA_HOME', os.path.expanduser('~/.local/share')), 'viblivion')
    return legacy if os.path.isdir(legacy) else build


def personal_dir(base):
    return os.path.join(base, 'My Games', 'Oblivion')


def runs_dir(build):
    return os.path.join(build, 'runs')


def pid_alive(pid):
    if os.name == 'nt':
        # Not os.kill(pid, 0): on Windows that terminates the process.
        import ctypes
        k = ctypes.windll.kernel32
        h = k.OpenProcess(0x1000, False, int(pid))   # PROCESS_QUERY_LIMITED_INFORMATION
        if not h:
            return False
        code = ctypes.c_ulong()
        ok = k.GetExitCodeProcess(h, ctypes.byref(code))
        k.CloseHandle(h)
        return bool(ok) and code.value == 259        # STILL_ACTIVE
    try:
        os.kill(pid, 0)
        return True
    except (OSError, ValueError):
        return False


def kill_pid(pid):
    if os.name == 'nt':
        subprocess.call(['taskkill', '/F', '/PID', str(pid)], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    else:
        os.kill(pid, signal.SIGKILL)


def link(src, dst):
    """A link to src at dst; on Windows without the symlink right, a junction for a folder or a copy for a file."""
    try:
        os.symlink(src, dst, target_is_directory=os.path.isdir(src))
    except OSError:
        if os.name != 'nt':
            raise
        if os.path.isdir(src):
            subprocess.check_call(['cmd', '/c', 'mklink', '/J', dst, src], stdout=subprocess.DEVNULL)
        else:
            shutil.copy2(src, dst)


def read_port_file(path):
    try:
        d = json.load(open(path))
        return d if pid_alive(int(d['pid'])) else None
    except (OSError, ValueError, KeyError):
        return None


def current_run(build):
    p = os.path.join(runs_dir(build), 'current.json')
    try:
        return json.load(open(p))
    except (OSError, ValueError):
        return None


def find_target(a):
    """(port, description) of the game to talk to."""
    if a.port:
        return a.port, f'port {a.port}'
    build = build_dir(a)
    if a.attach == 'user':
        d = read_port_file(os.path.join(personal_dir(user_base(build)), 'vibctl.port'))
        if not d:
            raise Failed('the user\'s game is not running (no live vibctl.port in its user folder)', EXIT_NO_GAME)
        return d['port'], 'user game'
    run = current_run(build)
    if run:
        d = read_port_file(os.path.join(personal_dir(run['run']), 'vibctl.port'))
        if d:
            return d['port'], 'run ' + os.path.basename(run['run'])
    d = read_port_file(os.path.join(personal_dir(user_base(build)), 'vibctl.port'))
    if d:
        return d['port'], 'user game'
    raise Failed('no game is running: `vibctl start` starts a run, `--attach user` talks to your own game', EXIT_NO_GAME)


# ---- the channel ----------------------------------------------------------------------------------------------------

def request(port, cmd, args=None, timeout=60.0):
    """Sends one command and returns the reply object."""
    try:
        s = socket.create_connection(('127.0.0.1', port), timeout=5)
    except OSError as e:
        raise Failed(f'cannot connect to 127.0.0.1:{port}: {e}', EXIT_NO_GAME)
    s.settimeout(timeout)
    with s:
        s.sendall((json.dumps({'id': '1', 'cmd': cmd, 'args': args or {}}) + '\n').encode())
        buf = b''
        try:
            while b'\n' not in buf:
                chunk = s.recv(65536)
                if not chunk:
                    raise Failed('the game closed the connection (did it quit?)', EXIT_NO_GAME)
                buf += chunk
        except socket.timeout:
            raise Failed(f'{cmd}: no reply in {timeout:g} s', EXIT_TIMEOUT)
    # The game's own strings may be Windows-1252 rather than UTF-8 (names, console output): never fail on them.
    return json.loads(buf.split(b'\n', 1)[0].decode('utf-8', errors='replace'))


def request_ref(port, cmd, args, timeout):
    """request, after resolving `pick X Y` (args['_pick']) to the reference behind that pixel."""
    if args and '_pick' in args:
        args = dict(args)
        x, y = args.pop('_pick')
        r = request(port, 'pick', {'x': x, 'y': y}, 45.0)
        if not r.get('ok'):
            return r
        d = r['result'].get('draw')
        ref = d.get('reference', {}).get('ref') if isinstance(d, dict) else None
        if (not ref or ref == '00000000') and cmd == 'casters' and isinstance(d, dict):
            # No reference: the sky and the water are roots the passes hide; name the root from the draw.
            text = (json.dumps(d.get('shader', {})) + ' ' + d.get('geometry', '') + ' ' + d.get('ps', '')).lower()
            pick_root = 'water' if 'water' in text else 'sky' if any(
                k in text for k in ('cloud', 'sky', 'star', 'moon', 'sun')) else None
            if pick_root:
                args['root'] = pick_root
                return request(port, cmd, args, timeout)
        if not ref or ref == '00000000':
            what = d.get('geometry') if isinstance(d, dict) else r['result'].get('reason', 'nothing')
            return {'ok': False, 'code': 'not-found', 'error': f'no reference at {x},{y} (the draw there: {what})'}
        args['ref'] = ref
    return request(port, cmd, args, timeout)


def call(port, cmd, args=None, timeout=60.0):
    """The result of a command; raises Failed with the reply's error."""
    r = request(port, cmd, args, timeout)
    if not r.get('ok'):
        raise Failed(f'{cmd}: {r.get("error", "failed")}', EXIT_TIMEOUT if r.get('code') == 'timeout' else EXIT_FAILED)
    return r


# ---- compact output -------------------------------------------------------------------------------------------------

def f1(v):
    return f'{v:.1f}' if isinstance(v, (int, float)) else str(v)


def fmt_cam(c):
    return (f'cam {c["x"]:.0f} {c["y"]:.0f} {c["z"]:.0f} {c["heading"]:.1f} {c["pitch"]:.1f} fov {c["fov"]:.0f}'
            + (' free' if c.get('free') else ''))


def fmt_menus(r):
    if not r.get('menus'):
        return ''
    focus = f' focus {r["focus"]}' + (f' "{r["focus_text"]}"' if r.get('focus_text') else '') if r.get('focus') else ''
    return f' | menus {",".join(r["menus"])}{focus}'


def fmt_tile(t):
    label = f'"{t["text"]}"' if t['text'] else '-'
    extra = (f' alpha {t["alpha"]:g}' if t.get('alpha') else '') + (f' user0 {t["user0"]:g}' if t.get('user0') else '')
    return f'#{t["id"]:<4} {t["name"] or "-":<28} {label:<30} at {t["cx"]},{t["cy"]} ({t["w"]}x{t["h"]}){extra}'


def fmt_ui(r):
    if 'tiles' in r:
        lines = [f'{r["menu"]}: {len(r["tiles"])} tiles'] + ['  ' + fmt_tile(t) for t in r['tiles']]
        return '\n'.join(lines)
    menus = f' | now {",".join(r["menus"]) or "no menu"}' if 'menus' in r else ''
    if 'x' in r and 'tile' not in r:
        return f'mouse click {r["x"]:.0f} {r["y"]:.0f}'
    if 'tile' in r and 'matches' in r and 'menus' not in r and 'menu' in r:
        return f'{r["menu"]}: ' + fmt_tile(r['tile']) + (f' ({r["matches"]} matches)' if r['matches'] > 1 else '')
    if r.get('hover'):
        return 'over ' + fmt_tile(r['tile'])
    if 'tile' in r:
        return 'clicked ' + fmt_tile(r['tile']) + menus
    if 'menu' in r:
        return f'opened {r["menu"]}' + menus
    return 'closed' + menus


def fmt_state(r):
    if not r.get('in_world'):
        return f'not in the world ({"loading" if r.get("loading") else "menu" if r.get("menu") else "starting"})' \
               f' | {r["fps"]:.1f} fps' + fmt_menus(r)
    place = f'interior {r["cell"]}' if r['interior'] else f'{r["worldspace"]} {r["cell"]}'
    p = r['player']
    return (f'{place} | player {p["x"]:.0f} {p["y"]:.0f} {p["z"]:.0f} {p["heading"]:.1f} | {fmt_cam(r["camera"])} | '
            f'{r["hour"]:.2f}h {r["weather"]} | {r["fps"]:.1f} fps {r["frame_ms"]:.2f} ms'
            + (' | world frozen' if r.get('world_frozen') else '') + fmt_menus(r))


def fmt_inactive(r):
    return '' if r.get('active', True) else f' (inactive: needs {r.get("needs", "?")})'


def fmt_row(row):
    if row['kind'] == 'int':
        rng = f'{row["min"]}..{row["max"]}'
    elif row['kind'] == 'choice':
        rng = '|'.join(row['choices'])
    else:
        rng = 'off|on'
    return f'{row["section"]} / {row["label"]}: {row["name"]} {row["kind"]} {rng} = {row["value"]}{fmt_inactive(row)}'


def fmt_value(v):
    if 'absent' in v:
        return f'- ({v["absent"]})'
    if 'slots' in v:
        return f'{v["value"]:g} (slots {" ".join(f"{s:g}" for s in v["slots"])})'
    if isinstance(v.get('value'), list):
        return ' '.join(f'{c:.4g}' for c in v['value']) + f' (luminance {v["luminance"]:.4g})'
    return f'{v["value"]:g}'


def fmt_ref(r):
    name = r['name'] or r['base']['editor_id'] or r['editor_id']
    where = r['cell'] if r['interior'] else f'{r["worldspace"]} {r["cell"]}'
    state = ''
    if r.get('actor'):
        state = ' | frozen' if r.get('frozen') else (' | processing off' if not r.get('processing') else '')
    if r.get('disabled'):
        state += ' | disabled'
    scene = ''
    if r.get('model'):
        scene = f' | {r["model"]}'
    if r.get('bound'):
        scene += f' r {r["bound"]["radius"]:.0f}'
    if r.get('root'):
        scene += f' | under {r["root"]}' + (' | vwd' if r.get('vwd') else '') + (' | hidden' if r.get('hidden') else '')
    return (f'{r["ref"]} {name} (base {r["base"]["id"]}) {r["x"]:.1f} {r["y"]:.1f} {r["z"]:.1f} '
            f'h {r["heading"]:.1f} | {where}{state}{scene}')


def fmt_draw(d):
    s = d['shader']
    name = s['name'] or f'ps {d["ps"]}'
    row = d['replacement']
    how = d['drawn_with'] + (f' ({row["class"]} row, {row["source"]})' if row['row'] else ' (no row)')
    line = f'draw {d["id"]} {d["pass"] or "-"}: {name} {s["family"]} {s["macros"]}'.rstrip() + f' | {how}'
    if d['blend']['on']:
        line += f' | blend {d["blend"]["src"]}/{d["blend"]["dst"]}'
    if 'reference' in d:
        ref = d['reference']
        name = f' "{ref["name"]}"' if ref.get('name') else ''
        line += f' | ref {ref["ref"]}{name} base {ref["base"]} {ref["base_editor_id"]} {ref["model"]}'
    if d.get('geometry'):
        line += f' | {d["geometry"]}'
    return line


def fmt_probe(cmd, r):
    if cmd == 'probe' and 'probe_mode' in r:
        return 'probe mode off' + ('' if r.get('was_on') else ' (was off)')
    head = f'frame {r["frame"]}' + (' (probe mode turned on)' if r.get('turned_on') else '')
    if cmd == 'probe':
        lines = [f'probe {r["x"]},{r["y"]} {head}']
        for k in ('world', 'final', 'depth', 'distance', 'ao', 'contact', 'sunVis', 'sunRecord', 'sunShare', 'cascade',
                  'sky', 'point', 'fog', 'heightFog', 'draw'):
            lines.append(f'  {k:<10} {fmt_value(r[k])}')
        return '\n'.join(lines)
    if cmd in ('region', 'temporal'):
        box = ' '.join(str(v) for v in r['region'])
        if cmd == 'region':
            if not r.get('with_value'):
                return f'region {box} {r["buffer"]}: no values ({r.get("absent_reason", "")}) | {head}'
            line = (f'region {box} {r["buffer"]}: mean {r["mean"]:.4g} min {r["min"]:.4g} max {r["max"]:.4g} '
                    f'p5 {r["p5"]:.4g} p50 {r["p50"]:.4g} p95 {r["p95"]:.4g} | {r["with_value"]}/{r["pixels"]} px')
            if 'mean_rgb' in r:
                line += ' | rgb ' + ' '.join(f'{c:.3f}' for c in r['mean_rgb']) + f' b/r {r["blue_red"]}'
            if 'clipped_pct' in r:
                line += f' | clipped {r["clipped_pct"]}%'
            if r.get('where'):
                line += f' | where {r["where"]} ({r["excluded"]} left out)'
            if r.get('absent'):
                line += f' | {r["absent"]} absent: {r["absent_reason"]}'
            return line + f' | {head}'
        v = r.get('variance')
        if not v:
            return f'temporal {box} {r["buffer"]}: no values over {r["frames"]} frames | {head}'
        return (f'temporal {box} {r["buffer"]} over {r["frames"]} frames: variance mean {v["mean"]:.3g} '
                f'p95 {v["p95"]:.3g} max {v["max"]:.3g} | changed {r["changed_pct"]}% ({r.get("changed", 0)}) of '
                f'{r["with_value"]} px'
                + (f' in {" ".join(str(v) for v in r["changed_bbox"])}, e.g. '
                   + ' '.join(f'{x},{y}' for x, y in r['changed_samples']) if r.get('changed') else '')
                + f' | {head}'
                + ('\n  series ' + ' '.join('-' if v is None else f'{v:.6g}' for v in r['series'])
                   if 'series' in r else ''))
    if cmd == 'line':
        vals = [f'{p["value"]:.3g}' if 'value' in p else '-' for p in r['points']]
        return f'line {r["buffer"]} ({r["count"]} px): ' + ' '.join(vals) + f' | {head}'
    if cmd == 'pick':
        d = r['draw']
        top = fmt_draw(d) if isinstance(d, dict) else f'no draw: {r.get("reason", d)}'
        terms = ' | '.join(f'{k} {fmt_value(v)}' for k, v in r['terms'].items())
        return f'pick {r["x"]},{r["y"]} {head}\n  {top}\n  {terms}'
    if cmd == 'draws':
        lines = [fmt_draw(d) for d in r['draws']]
        lines.append(f'{r["count"]} draws recorded, {r["world_draws"]} on the world target | {head}')
        return '\n'.join(lines)
    if cmd == 'coverage':
        lines = [f'coverage {" ".join(str(v) for v in r["region"])}: replacement {r["replacement_pct"]}%, original lit '
                 f'{r["original_lit_pct"]}%, no draw {r["no_draw_pct"]}% | {head}']
        lines += [f'  replacement {e["class"]}/{e["family"]}: {e["pct"]}%' for e in r['replacement']]
        lines += [f'  original {e["shader"]} {e["family"]}{" (lit)" if e["lit"] else ""}'
                  f'{" row " + e["row_class"] if e.get("row_class") else ""}: {e["pct"]}%' for e in r['original']]
        return '\n'.join(lines)
    return json.dumps(r)


def fmt_ab(r):
    st = r['settle']
    side = lambda k: (f'{st[k]["settle_frames"]} frames' + ('' if st[k]['settled'] else ' (not settled)')
                      + (' (still building)' if st[k].get('still_building') else ''))
    lines = [f'ab {r["setting"]} {r["a"]} -> {r["b"]} over {" ".join(str(v) for v in r["region"])}: '
             f'settled A {side("a")}, B {side("b")}']
    for name, b in r['buffers'].items():
        line = (f'  {name:<10} changed {b["changed_pct"]:g}% ({b["changed"]} of {b["compared"]} px) '
                f'mean {b["mean_abs"]:.3g} max {b["max_abs"]:.3g}')
        if b['bbox']:
            line += ' in ' + ' '.join(str(v) for v in b['bbox'])
        if b['unstable']:
            line += f' | {b["unstable"]} unstable'
        if b['absent_a'] or b['absent_b']:
            line += f' | absent A {b["absent_a"]}' + (f' ({b["absent_a_reason"]})' if b['absent_a'] else '') + \
                    f' B {b["absent_b"]}' + (f' ({b["absent_b_reason"]})' if b['absent_b'] else '')
        lines.append(line)
    g = r['gpu']
    if isinstance(g, dict):
        lines.append(f'  gpu ms (median of {g["rows_a"]} and {g["rows_b"]} frames, A -> B):')
        lines += [f'    {k:<16} {v["a"]:.3f} -> {v["b"]:.3f} ({v["diff"]:+.3f})' for k, v in g['buckets'].items()
                  if v['a'] or v['b']]
    else:
        lines.append(f'  gpu {g}')
    if r.get('composite'):
        lines.append(f'  composite {r["composite"]}')
    return '\n'.join(lines)


def ab_composite(reply):
    """Writes the A | B | difference composite next to the ab shots and names it in the reply."""
    r = reply.get('result') or {}
    a, b = r.get('shot_a'), r.get('shot_b')
    if not reply.get('ok') or not a or not b:
        return
    out = os.path.join(os.path.dirname(a), os.path.basename(a)[:-len('-a.png')] + '.png')
    import imagediff   # toolchain/tools/bench, on the path
    try:
        imagediff.composite(a, b, out)
        r['composite'] = out
    except (ValueError, OSError, subprocess.CalledProcessError) as e:
        r['composite_error'] = str(e)


def fmt_result(cmd, reply):
    r = reply.get('result', {})
    if cmd == 'state':
        return fmt_state(r) + f' | frame {reply["frame"]}'
    if cmd == 'get':
        held = f', live {r["live"]} while Original Oblivion is on' if 'live' in r else ''
        return f'{r["name"]} = {r["value"]} ({r["applies"]}{held}){fmt_inactive(r)}'
    if cmd == 'set':
        tail = '' if r['applies'] == 'live' else f' (needs {"Apply" if r["applies"] == "apply" else "restart"})'
        tail += fmt_inactive(r)
        if 'applied_frame' in r:
            tail += f', drawn in frame {r["applied_frame"]}' + (' (still building after 1 s)'
                                                                 if r.get('still_building') else '')
        return f'{r["name"]} {r["old"]} -> {r["value"]}{tail}'
    if cmd == 'rows':
        lines = [fmt_row(row) for row in r['rows']]
        lines.append(f'{r["count"]} setting rows')
        lines += [f'not an ini setting: {u}' for u in r.get('unnamed', [])]
        return '\n'.join(lines)
    if cmd == 'console':
        out = '\n'.join(r['lines']) if r['lines'] else '(no output)'
        return (f'[ref {r["ref"]}] ' if r.get('ref') else '') + out
    if cmd in ('freeze', 'unfreeze') and r.get('target') == 'world':
        word = 'frozen' if r['world_frozen'] else 'released'
        return (f'world {word}' + ('' if r['changed'] else ' (already)') + f' (frame {r["frame"]})'
                + (f' | {r["frozen_actors"]} actors frozen' if r['frozen_actors'] else ''))
    if cmd in ('ref', 'move', 'freeze'):
        line = fmt_ref(r)
        if cmd == 'ref' and 'head' in r:
            h = r['head']
            bone = '' if h.get('bone', 'Bip01 Head') == 'Bip01 Head' else f' ({h["bone"]})'
            line += f' | head{bone} {h["x"]:.2f} {h["y"]:.2f} {h["z"]:.2f}'
        if cmd == 'move':
            line = f'moved to {r["to"]}: ' + line + (f' | {r["note"]}' if r.get('note') else '')
        if cmd == 'freeze':
            line = 'frozen: ' + line + f' | {r["frozen_count"]} frozen'
        return line
    if cmd == 'casters':
        lines = [f'casters frame {r["frame"]:.0f}' + (f' {r["ref"]} {r["editor_id"]}' if 'editor_id' in r else '')
                 + (f' root {r["root"]}' if 'root' in r and 'editor_id' not in r else '')]
        for m in r.get('maps', []):
            extra = f', light {m["light"]} range {m["range"]:.0f}' if m['kind'] == 'point' else ''
            kept = '' if m['redrawn'] else f' (kept from frame {m["drawn_frame"]:.0f})'
            parts = f' ({m["parts"]} of {m["parts_shown"]} shapes)' if m['drawn'] and 'parts' in m else ''
            lines.append(f'  {m["map"]:<10} {m["reason"]}{parts}' + (f': {m["detail"]}' if m['detail'] and not m['drawn'] else '')
                         + f'  [{m["casters"]} casters{extra}]{kept if m["drawn"] else ""}')
        if not r['map_count']:
            lines.append(f'  no shadow maps this frame (sun: {r["sun"]}; point lights: {r["point_lights"]})')
        if r.get('dump'):
            lines.append(f'  dump {r["dump"]}')
        return '\n'.join(lines)
    if cmd == 'refs':
        lines = [f'{e["distance"]:7.0f}  ' + fmt_ref(e) for e in r['refs']]
        lines.append(f'{r["count"]} within {r["radius"]:.0f}' + (f' ({r["skipped"]} not shown)' if r['skipped'] else ''))
        return '\n'.join(lines)
    if cmd == 'unfreeze':
        names = ', '.join(f'{e["ref"]} {e["name"]}'.strip() for e in r['released'])
        return f'released {len(r["released"])}: {names or "none"}'
    if cmd == 'quit':
        return 'quitting' + (f', released {r["released"]} frozen' if r.get('released') else '')
    if cmd == 'cam':
        return fmt_cam(r['camera']) if 'camera' in r else 'camera back to the player'
    if cmd == 'mark':
        where = fmt_cam(r['camera']) if 'camera' in r else \
            f'player {r["x"]:.0f} {r["y"]:.0f} {r["z"]:.0f} {r["heading"]:.1f}'
        return f'mark {r["name"]}: {r["kind"]} {r["place"]} {r["hour"]:.2f}h | {where}'
    if cmd == 'focus':
        b = r['base']
        name = b['name'] or b['editor_id']
        return (f'focus {r["ref"]} {name} ({b["id"]}) {r["angle"]} | model {r["model"] or "-"} | '
                f'radius {r["bound"]["radius"]:.0f} | {fmt_cam(r["camera"])}')
    if cmd == 'wait':
        return f'{r["what"]} after {r["frames"]} frames, {r["seconds"]:.2f} s (frame {reply["frame"]})'
    if cmd == 'events':
        lines = [f'{e["t"]:8.2f} {e["frame"]:7d} {e["type"]:<10} {e["text"]}' for e in r['events']]
        if r.get('dropped'):
            lines.append(f'({r["dropped"]} older events were overwritten)')
        if r.get('skipped'):
            lines.append(f'({r["skipped"]} more; --max or --since)')
        return '\n'.join(lines) if lines else '(no events)'
    if cmd == 'shot':
        return f'{r["path"]} {r["width"]}x{r["height"]}'
    if cmd == 'overlay':
        return f'overlay {"on" if r["visible"] else "off"}'
    if cmd == 'key':
        return 'key ' + ('+'.join([m for b, m in ((1, 'shift'), (2, 'ctrl'), (4, 'alt')) if r['mods'] & b] + [r['key']]))
    if cmd == 'pad':
        return f'pad {r["button"]}'
    if cmd == 'click':
        return f'click {r["x"]:.0f} {r["y"]:.0f} {r["button"]}'
    if cmd == 'ui':
        return fmt_ui(r)
    if cmd in ('probe', 'region', 'line', 'temporal', 'pick', 'draws', 'coverage'):
        return fmt_probe(cmd, r)
    if cmd == 'ab':
        return fmt_ab(r)
    if cmd == 'view':
        return f'view {r["view"]}' + (' (probe mode on)' if r['probe_mode'] else '')
    if cmd == 'ping':
        return f'ok, frame {reply["frame"]}, {"in the world" if r["in_world"] else "not in the world"}'
    if cmd == 'reload-shaders':
        if not r['files']:
            return 'no shader file changed'
        line = (f'reloaded {r["names"]}: {r["passes"]} passes, {r["replacements"]} replacements, '
                f'{r["modules"]} modules compiled, {r["ms"]:.1f} ms')
        if r['restart']:
            line += f'\nneeds a restart: {r["restart"]}'
        return line + ''.join(f'\nfailed {e}' for e in r['errors'])
    return json.dumps(r)


# ---- commands as words ----------------------------------------------------------------------------------------------

def parse_command(words):
    """(cmd, args, timeout) from the words after vibctl, for the channel."""
    if not words:
        raise Failed('no command')
    cmd, rest = words[0], words[1:]
    p = argparse.ArgumentParser(prog='vibctl ' + cmd, add_help=False)
    timeout = 60.0
    if cmd in ('state', 'ping', 'quit'):
        return cmd, {}, timeout
    if cmd == 'get':
        if len(rest) != 1:
            raise Failed('vibctl get Section:Key')
        return cmd, {'name': rest[0]}, timeout
    if cmd == 'set':
        if len(rest) != 2:
            raise Failed('vibctl set Section:Key VALUE')
        return cmd, {'name': rest[0], 'value': rest[1]}, timeout
    if cmd == 'console':
        args = {}
        if len(rest) >= 2 and rest[0] == '--ref':
            args['ref'], rest = rest[1], rest[2:]
        if not rest:
            raise Failed('vibctl console [--ref REF] "COMMAND"')
        args['command'] = ' '.join(rest)
        return cmd, args, timeout
    if cmd == 'move':
        usage = 'vibctl move REF X Y Z [HEADING] | move REF --to player|crosshair | move REF --to mark NAME'
        if len(rest) >= 3 and rest[1] == '--to':
            if rest[2] == 'mark' and len(rest) == 4:
                return cmd, {'ref': rest[0], 'to': 'mark', 'mark': rest[3]}, timeout
            if rest[2] in ('player', 'crosshair') and len(rest) == 3:
                return cmd, {'ref': rest[0], 'to': rest[2]}, timeout
            raise Failed(usage)
        if len(rest) not in (4, 5):
            raise Failed(usage)
        try:
            nums = [float(v) for v in rest[1:]]
        except ValueError:
            raise Failed(usage)
        return cmd, dict(ref=rest[0], **dict(zip(('x', 'y', 'z', 'heading'), nums))), timeout
    # `ref pick X Y` and `casters pick X Y`: the reference behind a pixel, through the probe draw table (request_ref).
    if cmd in ('ref', 'casters') and rest[:1] == ['pick']:
        if len(rest) < 3:
            raise Failed(f'vibctl {cmd} pick X Y')
        try:
            x, y = int(rest[1]), int(rest[2])
        except ValueError:
            raise Failed(f'vibctl {cmd} pick X Y')
        rest = ['__pick__'] + rest[3:]
        pick = {'_pick': [x, y]}
    else:
        pick = {}
    if cmd == 'casters':
        p.add_argument('ref', nargs='?')
        p.add_argument('--dump')
        p.add_argument('--root')
        o = parse_args(p, rest)
        if not o.ref and not o.dump and not o.root:
            raise Failed('vibctl casters REF|crosshair|pick X Y|--root sky|water|... [--dump FILE] | casters --dump FILE')
        args = dict(pick)
        if o.ref and o.ref != '__pick__':
            args['ref'] = o.ref
        if o.root:
            args['root'] = o.root
        if o.dump:
            args['dump'] = os.path.abspath(o.dump)
        return cmd, args, 30.0
    if cmd == 'ref' and pick:
        return cmd, pick, 45.0
    if cmd in ('freeze', 'unfreeze', 'ref'):
        if len(rest) != 1:
            raise Failed({'freeze': 'vibctl freeze REF|world', 'unfreeze': 'vibctl unfreeze REF|all|world',
                          'ref': 'vibctl ref REF|crosshair|pick X Y'}[cmd])
        return cmd, {'ref': rest[0]}, timeout
    if cmd == 'refs':
        p.add_argument('--radius', type=float)
        p.add_argument('--all', action='store_true')
        p.add_argument('--model')
        o = parse_args(p, rest)
        args = {'all': 1} if o.all else {}
        if o.model:
            args['model'] = o.model
        if o.radius is not None:
            args['radius'] = o.radius
        return cmd, args, timeout
    if cmd == 'cam':
        if rest == ['off']:
            return cmd, {'off': 1}, timeout
        if len(rest) not in (3, 5):
            raise Failed('vibctl cam X Y Z [HEADING PITCH] | cam off')
        args = dict(zip(('x', 'y', 'z', 'heading', 'pitch'), (float(v) for v in rest)))
        return cmd, args, timeout
    if cmd == 'mark':
        if len(rest) != 1:
            raise Failed('vibctl mark NAME')
        return cmd, {'name': rest[0]}, 90.0
    if cmd == 'focus':
        p.add_argument('ref')
        p.add_argument('--angle', default='45', choices=['front', 'side', 'top', '45'])
        o = parse_args(p, rest)
        return cmd, {'ref': o.ref, 'angle': o.angle}, timeout
    if cmd == 'wait':
        p.add_argument('what', choices=['in-world', 'frames', 'seconds', 'shaders-idle', 'fade'])
        p.add_argument('n', nargs='?', type=float)
        p.add_argument('--timeout', type=float, default=60.0)
        o = parse_args(p, rest)
        args = {'what': o.what, 'timeout': o.timeout}
        if o.what in ('frames', 'seconds'):
            if o.n is None:
                raise Failed(f'vibctl wait {o.what} N')
            args[o.what] = o.n
            # The default timeout is for the wait itself; a long count gets room for it (frames: at 30 fps or more).
            need = o.n if o.what == 'seconds' else o.n / 30.0
            args['timeout'] = max(o.timeout, need + 5)
        return cmd, args, args['timeout'] + 15
    if cmd == 'events':
        p.add_argument('--since', type=float)
        p.add_argument('--type')
        p.add_argument('--after', type=int)
        p.add_argument('--max', type=int)
        o = parse_args(p, rest)
        return cmd, {k: v for k, v in vars(o).items() if v is not None}, timeout
    if cmd == 'shot':
        p.add_argument('box', nargs='*', type=int)
        p.add_argument('--scale', type=float)
        p.add_argument('--out')
        o = parse_args(p, rest)
        args = {}
        if o.box:
            if len(o.box) != 4:
                raise Failed('vibctl shot [X0 Y0 X1 Y1] [--scale S]')
            args.update(zip(('x0', 'y0', 'x1', 'y1'), o.box))
        if o.scale is not None:
            args['scale'] = o.scale
        if o.out:
            args['path'] = os.path.abspath(o.out)
        return cmd, args, 30.0
    if cmd == 'reload-shaders':
        return cmd, {}, 120.0
    if cmd == 'overlay':
        if rest not in (['on'], ['off']):
            raise Failed('vibctl overlay on|off')
        return cmd, {'state': rest[0]}, timeout
    # Input for self-tests: a press, held, then released; the reply comes once the game has seen the release.
    if cmd == 'key':
        p.add_argument('key', nargs='+')
        p.add_argument('--mod', default='')
        p.add_argument('--hold', type=float)
        o = parse_args(p, rest)
        args = {'key': ' '.join(o.key), 'mod': o.mod}
        if o.hold is not None:
            args['hold'] = o.hold
        return cmd, args, timeout
    if cmd == 'pad':
        p.add_argument('button')
        p.add_argument('--hold', type=float)
        o = parse_args(p, rest)
        return cmd, {k: v for k, v in (('button', o.button), ('hold', o.hold)) if v is not None}, timeout
    if cmd == 'click':
        p.add_argument('x', type=float)
        p.add_argument('y', type=float)
        p.add_argument('--right', action='store_true')
        p.add_argument('--hold', type=float)
        o = parse_args(p, rest)
        args = {'x': o.x, 'y': o.y}
        if o.right:
            args['right'] = 1
        if o.hold is not None:
            args['hold'] = o.hold
        return cmd, args, timeout
    # Menus as tiles (docs/live-control.md "Input"): list, find and click by id, name or text; open a menu by the player's route.
    if cmd == 'ui':
        if not rest or rest[0] not in ('list', 'find', 'click', 'hover', 'open', 'close'):
            raise Failed('vibctl ui list|find|click|hover|open|close ...')
        p.add_argument('verb')
        p.add_argument('arg', nargs='*')
        p.add_argument('--menu')
        p.add_argument('--all', action='store_true')
        p.add_argument('--mouse', action='store_true')
        o = parse_args(p, rest)
        args = {'verb': o.verb}
        if o.arg:
            args['arg'] = ' '.join(o.arg)
        if o.menu:
            args['menu'] = o.menu
        if o.all:
            args['all'] = 1
        if o.mouse:
            args['mouse'] = 1
        return cmd, args, max(timeout, 15.0)
    # Render probes (docs/live-control.md "Render probes"): the first query turns probe mode on and may wait for its shaders.
    probe_timeout = 45.0
    if cmd in ('probe', 'pick'):
        if cmd == 'probe' and rest == ['off']:
            return cmd, {'state': 'off'}, timeout
        if len(rest) not in (0, 2):
            raise Failed(f'vibctl {cmd} [X Y]' + (' | probe off' if cmd == 'probe' else ''))
        return cmd, dict(zip(('x', 'y'), (int(v) for v in rest))), probe_timeout
    if cmd in ('region', 'temporal', 'coverage'):
        p.add_argument('where', nargs='*')
        if cmd == 'temporal':
            p.add_argument('--frames', type=int, default=30)
        if cmd == 'region':
            p.add_argument('--where', dest='filter')
        o = parse_args(p, rest)
        words = list(o.where)
        args = {}
        if getattr(o, 'filter', None):
            args['where'] = o.filter
        if cmd != 'coverage':
            if not words:
                raise Failed(f'vibctl {cmd} NAME|X0 Y0 X1 Y1 BUFFER' + (' --frames N' if cmd == 'temporal' else ''))
            args['buffer'] = words.pop()
        if len(words) == 1:
            args['region'] = words[0]
        elif len(words) == 4:
            args.update(zip(('x0', 'y0', 'x1', 'y1'), (int(v) for v in words)))
        elif words or cmd != 'coverage':
            raise Failed(f'vibctl {cmd}: a region is a name (full, center, crosshair) or X0 Y0 X1 Y1')
        if cmd == 'temporal':
            args['frames'] = o.frames
            return cmd, args, probe_timeout + o.frames / 10.0
        return cmd, args, probe_timeout
    if cmd == 'line':
        if len(rest) != 5:
            raise Failed('vibctl line X0 Y0 X1 Y1 BUFFER')
        args = dict(zip(('x0', 'y0', 'x1', 'y1'), (int(v) for v in rest[:4])))
        args['buffer'] = rest[4]
        return cmd, args, probe_timeout
    if cmd == 'view':
        if len(rest) != 1:
            raise Failed('vibctl view BUFFER|off')
        return cmd, {'buffer': rest[0]}, probe_timeout
    if cmd == 'ab':
        p.add_argument('name')
        p.add_argument('a')
        p.add_argument('b')
        p.add_argument('--region', nargs='+')
        p.add_argument('--buffers')
        p.add_argument('--eps', type=float)
        o = parse_args(p, rest)
        args = {'name': o.name, 'a': o.a, 'b': o.b}
        if o.region and len(o.region) == 1:
            args['region'] = o.region[0]
        elif o.region and len(o.region) == 4:
            args.update(zip(('x0', 'y0', 'x1', 'y1'), (int(v) for v in o.region)))
        elif o.region:
            raise Failed('vibctl ab: --region NAME or --region X0 Y0 X1 Y1')
        if o.buffers:
            args['buffers'] = o.buffers
        if o.eps is not None:
            args['eps'] = o.eps
        return cmd, args, 660.0
    if cmd == 'draws':
        p.add_argument('--max', type=int)
        o = parse_args(p, rest)
        return cmd, ({'max': o.max} if o.max is not None else {}), probe_timeout
    # Unknown here: the game answers with its list.
    return cmd, {}, timeout


def parse_args(p, words):
    try:
        return p.parse_args(words)
    except SystemExit:
        raise Failed(p.format_usage().strip())


# ---- runs -----------------------------------------------------------------------------------------------------------

def newest_save(saves):
    files = [f for f in glob.glob(os.path.join(saves, '*.ess'))
             if not os.path.basename(f).lower().startswith(('quicksave', 'autosave'))]
    if not files:
        raise Failed(f'no saves in {saves}')
    return max(files, key=os.path.getmtime)


def find_save(saves, name):
    if not name:
        return newest_save(saves)
    hits = sorted(glob.glob(os.path.join(saves, glob.escape(name) + '*.ess')))
    exact = [h for h in hits if os.path.basename(h)[len(name):][:1] in (' ', '.', '-')] or hits
    if not exact:
        raise Failed(f'no save starting with "{name}" in {saves}')
    return exact[0]


def make_run(a, build, exe, gdir):
    label = ''.join(c if c.isalnum() or c in '-_' else '_' for c in (a.label or 'run'))
    run = os.path.join(runs_dir(build), datetime.datetime.now().strftime('%Y%m%d-%H%M%S') + '-' + label)
    os.makedirs(run)
    # The game folder's entries as links (Data, Oblivion_default.ini, the shader cache, the marks file), never the
    # files the game writes in its working folder.
    for name in os.listdir(gdir):
        if any(fnmatch.fnmatch(name, pat) for pat in OUTPUT_PATTERNS):
            continue
        link(os.path.join(gdir, name), os.path.join(run, name))
    user = user_base(build)
    src_personal = personal_dir(user)
    dst_personal = personal_dir(run)
    os.makedirs(os.path.join(dst_personal, 'Saves'))
    for f in os.listdir(src_personal):   # BlendSettings.ini, RendererInfo.txt, ...: copies, not links
        p = os.path.join(src_personal, f)
        if os.path.isfile(p) and f not in ('Oblivion.ini', 'vibctl.port') and not f.endswith('.bak'):
            shutil.copy2(p, os.path.join(dst_personal, f))
    if os.path.isdir(os.path.join(user, 'Local')):
        # Plugins.txt as a copy: a run of the launcher (VIBLIVION_LAUNCHER=1) writes Plugins.txt and Mods.txt here,
        # which must never reach the user's own folder.
        shutil.copytree(os.path.join(user, 'Local'), os.path.join(run, 'Local'), symlinks=False)
    report = getattr(a, 'report_dir', '')
    save = glob.glob(os.path.join(report, '*.ess'))[0] if report else find_save(os.path.join(src_personal, 'Saves'), a.save)
    for ext in ('.ess', '.obse'):
        p = os.path.splitext(save)[0] + ext
        if os.path.exists(p):
            shutil.copy2(p, os.path.join(dst_personal, 'Saves'))
    # A report's own Oblivion.ini: its settings as they were.
    ini = os.path.join(report, 'Oblivion.ini') if report else os.path.join(src_personal, 'Oblivion.ini')
    text = open(ini, 'rb').read().decode('latin-1')
    # Harness keys other tools may have left, then the run defaults, the fast load, the harness, then --set.
    keys = [('General', 'sHarnessConsole', ''), ('General', 'sHarnessTour', ''), ('General', 'fHarnessTurnRate', '0'),
            ('General', 'fHarnessMoveSpeed', '0'), ('General', 'iHarnessCellTest', '0'),
            ('General', 'fHarnessGameHour', '-1'), ('General', 'fHarnessQuitAfter', '0'),
            ('General', 'sHarnessShots', ''),
            ('Audio', 'bSoundEnabled', '0'), ('Audio', 'bMusicEnabled', '0'), ('Display', 'iMaxFPS', '60'),
            ('General', 'bHarnessAlwaysActive', '1'), ('General', 'fHarnessMaxRunTime', str(RUN_LIMIT)),
            ('General', 'SIntroSequence', ''), ('General', 'sMainMenuMovieIntro', ''),
            ('General', 'bDisplayMissingContentDialogue', '0'),
            ('General', 'fHarnessLoadDelay', '0'),
            ('General', 'sHarnessLoadSave', os.path.splitext(os.path.basename(save))[0]),
            ('General', 'bHarnessGodMode', '1'), ('General', 'bHarnessConsoleLog', '1')]
    for sec, k, v in keys:
        text = ini_set(text, sec, k, v)
    for s in a.set:
        text = ini_set(text, *parse_set(s))
    open(os.path.join(dst_personal, 'Oblivion.ini'), 'wb').write(text.encode('latin-1'))
    json.dump({'exe': exe, 'game_dir': gdir, 'save': os.path.basename(save), 'sets': a.set,
               'started': time.time(), 'limit': RUN_LIMIT, 'launcher': getattr(a, 'launcher', False),
               'launcher_dir': os.path.abspath(a.launcher_dir) if getattr(a, 'launcher_dir', '') else ''},
              open(os.path.join(run, 'run.json'), 'w'), indent=1)
    return run, os.path.basename(save)


def watchdog(run):
    """The detached helper: takes the run lock, starts the game in the run folder, kills it 30 s past the limit."""
    info = json.load(open(os.path.join(run, 'run.json')))
    status = os.path.join(run, 'watchdog.json')

    def say(**k):
        json.dump(k, open(status, 'w'))

    lock = RunLock(info['game_dir'])
    lock.take(wait=True, on_wait=lambda h: say(state='waiting for the run lock', holder=h))
    lock.write(tool='vibctl', run=run)
    # VIBLIVION_BACKGROUND: the game opens behind the user's apps and takes no focus or mouse until clicked.
    env = dict(os.environ, VIBLIVION_USER_DIR=run, VIBLIVION_BACKGROUND='1', VIBLIVION_LAUNCHER_CONTROL=run)
    # The launcher stays off in runs (openspec: launcher) unless --launcher asks for it, to test it.
    if info.get('launcher'):
        env['VIBLIVION_LAUNCHER'] = '1'
        if info.get('launcher_dir'):
            env['VIBLIVION_LAUNCHER_DIR'] = info['launcher_dir']
    with open(os.path.join(run, 'game.log'), 'w') as log:
        proc = subprocess.Popen([info['exe']], cwd=run, env=env, stdout=log, stderr=subprocess.STDOUT,
                                stdin=subprocess.DEVNULL)
        say(state='running', pid=proc.pid)
        killed = False
        try:
            proc.wait(timeout=info['limit'] + 30)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()
            killed = True
    lock.release()
    say(state='exited', pid=proc.pid, code=proc.returncode, killed=killed)


def report_dirs(build, gdir):
    """Every report bundle: the user's game folder's Viblivion-reports, then each run's, oldest first."""
    dirs = glob.glob(os.path.join(gdir, 'Viblivion-reports', '*-*'))
    dirs += glob.glob(os.path.join(runs_dir(build), '*', 'Viblivion-reports', '*-*'))
    return sorted((d for d in dirs if os.path.isfile(os.path.join(d, 'report.json'))), key=os.path.basename)


def find_report(build, gdir, name):
    if os.path.isfile(os.path.join(name, 'report.json')):
        return os.path.abspath(name)
    hits = [d for d in report_dirs(build, gdir) if os.path.basename(d).startswith(name) or name in os.path.basename(d)]
    if not hits:
        raise Failed(f'no report "{name}" (vibctl reports lists them)')
    return hits[-1]


def cmd_reports(a):
    build = build_dir(a)
    gdir = game_dir(a, build)
    found = report_dirs(build, gdir)
    for d in found[-20:]:
        try:
            r = json.load(open(os.path.join(d, 'report.json')))
        except (OSError, ValueError):
            continue
        st = r.get('state', {})
        cam = st.get('camera', {})
        draw = r.get('pick', {}).get('draw', {})
        ref = draw.get('reference', {}).get('ref', '') if isinstance(draw, dict) else ''
        where = 'user' if os.path.dirname(os.path.dirname(d)) == gdir else 'run'
        print(f'{os.path.basename(d):<44} {where:<4} {st.get("worldspace") or st.get("cell", "")} '
              f'{st.get("hour", 0):.2f}h cam {cam.get("x", 0):.0f} {cam.get("y", 0):.0f} {cam.get("z", 0):.0f}'
              f'{" free" if cam.get("free") else ""}' + (f' | crosshair {ref}' if ref else '') + f'\n    {d}')
    if not found:
        print('(no reports)')


def cmd_start(a):
    build = build_dir(a)
    exe = exe_path(build)
    gdir = game_dir(a, build)
    a.report_dir = find_report(build, gdir, a.report) if getattr(a, 'report', '') else ''
    probe = RunLock(gdir)
    if probe.try_take():
        probe.release()
    elif a.no_wait:
        raise Failed(f'another run holds the run lock: {probe.holder()}')
    else:
        print(f'waiting for the run lock: {probe.holder()}', flush=True)
    run, save = make_run(a, build, exe, gdir)
    kw = dict(start_new_session=True) if os.name != 'nt' else dict(creationflags=0x00000008 | 0x00000200)
    subprocess.Popen([sys.executable, '-I', os.path.abspath(__file__), '_watchdog', run], stdin=subprocess.DEVNULL,
                     stdout=open(os.path.join(run, 'watchdog.log'), 'w'), stderr=subprocess.STDOUT, **kw)
    json.dump({'run': run, 'started': time.time()}, open(os.path.join(runs_dir(build), 'current.json'), 'w'))
    print(f'run {run}\nsave {save}')
    t0 = time.time()
    if getattr(a, 'launcher', False):
        launcher_wait(run, 120)
        print(f'launcher shown after {time.time() - t0:.1f} s')
        return
    port_file = os.path.join(personal_dir(run), 'vibctl.port')
    status = os.path.join(run, 'watchdog.json')
    shown = ''
    while True:
        d = read_port_file(port_file)
        if d:
            break
        try:
            st = json.load(open(status))
        except (OSError, ValueError):
            st = {}
        if st.get('state') == 'exited':
            raise Failed(f'the game exited (code {st.get("code")}) before listening; see {run}/game.log')
        if st.get('state') == 'running' and shown != 'running':
            t0 = time.time()   # the wait for the lock does not count
        shown = st.get('state', '')
        if shown == 'running' and time.time() - t0 > 120:
            raise Failed('the game did not open its channel in 120 s', EXIT_TIMEOUT)
        time.sleep(0.25)
    port = d['port']
    print(f'port {port} (pid {d["pid"]}), {time.time() - t0:.1f} s')
    if a.menu:
        return
    r = call(port, 'wait', {'what': 'in-world', 'timeout': 180}, timeout=200)
    print(f'in the world after {time.time() - t0:.1f} s')
    if a.mark:
        r = call(port, 'mark', {'name': a.mark}, timeout=90)
        print(fmt_result('mark', r))
    if a.report_dir:
        # The save puts the player, weather and NPCs back; the free camera and the hour are put back from the state.
        st = json.load(open(os.path.join(a.report_dir, 'report.json'))).get('state', {})
        cam = st.get('camera', {})
        call(port, 'console', {'command': f'set gamehour to {st.get("hour", 12):.3f}'})
        if cam.get('free'):
            call(port, 'cam', {k: cam[k] for k in ('x', 'y', 'z', 'heading', 'pitch')})
        call(port, 'wait', {'what': 'frames', 'frames': 10, 'timeout': 30}, timeout=40)
        print(f'report {os.path.basename(a.report_dir)}: {st.get("worldspace") or st.get("cell")} '
              f'{st.get("hour", 0):.2f}h' + (' free camera' if cam.get('free') else ''))
    ev = call(port, 'events', {'type': 'load'})['result']['events']
    print('load: ' + '; '.join(e['text'] for e in ev))


def cmd_quit(a):
    """Quits the game; for the current run also waits for the process to end and the run lock to be free."""
    build = build_dir(a)
    run = None if a.port or a.attach == 'user' else current_run(build)
    try:
        port, _ = find_target(a)
        request(port, 'quit', timeout=10)
    except Failed as e:
        if not run:
            raise
        print(f'vibctl: {e}', file=sys.stderr)
    if not run:
        print('quit sent')
        return
    status = os.path.join(run['run'], 'watchdog.json')
    t0 = time.time()
    while time.time() - t0 < 30:
        try:
            st = json.load(open(status))
            if st.get('state') == 'exited':
                print(f'exited (code {st.get("code")}) after {time.time() - t0:.1f} s; run folder {run["run"]}')
                return
        except (OSError, ValueError):
            pass
        time.sleep(0.25)
    try:
        pid = json.load(open(status)).get('pid')
        if pid and pid_alive(pid):
            kill_pid(pid)
            print(f'killed after 30 s; run folder {run["run"]}')
    except (OSError, ValueError):
        pass


def cmd_runs(a):
    build = build_dir(a)
    cur = current_run(build)
    for d in sorted(glob.glob(os.path.join(runs_dir(build), '*-*')))[-15:]:
        try:
            st = json.load(open(os.path.join(d, 'watchdog.json')))
        except (OSError, ValueError):
            st = {}
        mark = '*' if cur and cur['run'] == d else ' '
        print(f'{mark} {os.path.basename(d)}  {st.get("state", "?")}' +
              (f' code {st["code"]}' if 'code' in st else ''))


# ---- settings sweep -------------------------------------------------------------------------------------------------

def sweep_values(row):
    """The values a row is set to, in order, ending with its original value (docs/live-control.md "Settings sweep")."""
    v = int(row['value'])
    if row['kind'] == 'bool':
        return [1 - v, v]
    if row['kind'] == 'int':
        return [row['min'], row['max'], v]
    return [i for i in range(len(row['choices'])) if i != v] + [v]


def step_failures(events):
    """The events of a step that fail it: validation, warning, or a shader that failed to compile."""
    return [e for e in events if e['type'] in ('validation', 'warning') or
            (e['type'] == 'shader' and e['text'].lower().startswith('failed'))]


def sweep_settings(port, only='', progress=None):
    """Sets every overlay setting row to its extremes and back, one row at a time; returns the report."""
    t0 = time.time()
    rows = call(port, 'rows')['result']['rows']
    if only:
        rows = [r for r in rows if only.lower() in f'{r["section"]} / {r["label"]} {r["name"]}'.lower()]
    seq = call(port, 'events', {'max': 1})['result']['last']
    steps, failures, inactive = 0, [], []
    for row in rows:
        where = f'{row["section"]} / {row["label"]}'
        if not row.get('active', True):
            inactive.append(f'{where} (needs {row.get("needs", "?")})')
        values = sweep_values(row)
        i = 0
        while i < len(values):
            value = values[i]
            steps += 1
            problems = []
            r = request(port, 'set', {'name': row['name'], 'value': str(value)}, timeout=30)
            if not r.get('ok'):
                problems.append(f'set failed: {r.get("error")}')
            else:
                g = request(port, 'get', {'name': row['name']})
                if not g.get('ok'):
                    problems.append(f'get failed: {g.get("error")}')
                elif str(g['result']['value']) != str(value):
                    problems.append(f'reads back {g["result"]["value"]}')
            ev = call(port, 'events', {'after': seq})['result']
            seq = ev['last']
            problems += [f'{e["type"]} {e["text"]}' for e in step_failures(ev['events'])]
            for text in problems:
                failures.append(f'{where} = {value}: {text}')
            if progress:
                progress(row, value, problems)
            # A failed step goes straight to the original value, so the next row starts from a known state.
            i = len(values) - 1 if problems and i < len(values) - 1 else i + 1
    return {'rows': len(rows), 'steps': steps, 'failures': failures, 'inactive': inactive,
            'seconds': round(time.time() - t0, 2)}


def fmt_sweep(r):
    lines = [f'FAIL {f}' for f in r['failures']]
    lines += [f'inactive {x}' for x in r['inactive']]
    lines.append(f'swept {r["rows"]} rows in {r["steps"]} steps, {r["seconds"]:.1f} s: '
                 f'{len(r["failures"])} failures')
    return '\n'.join(lines)


def cmd_sweep(a, words):
    p = argparse.ArgumentParser(prog='vibctl sweep-settings', add_help=False)
    p.add_argument('--only', default='', help='only rows whose section, label or name contains this text')
    p.add_argument('--verbose', action='store_true', help='a line per step')
    o = parse_args(p, words)
    port, _ = find_target(a)

    def show(row, value, problems):
        print(f'{row["section"]} / {row["label"]} = {value}' + (f': {"; ".join(problems)}' if problems else ''),
              flush=True)
    r = sweep_settings(port, o.only, show if o.verbose else None)
    print(json.dumps(r) if a.json else fmt_sweep(r))
    return r


# ---- check files ----------------------------------------------------------------------------------------------------

def get_path(obj, path):
    for part in path.split('.'):
        if isinstance(obj, list):
            obj = obj[int(part)]
        elif isinstance(obj, dict) and part in obj:
            obj = obj[part]
        else:
            raise KeyError(path)
    return obj


def compare(actual, op, expected):
    def num(v):
        return float(v)
    if op == 'contains':
        return expected in (actual if isinstance(actual, str) else json.dumps(actual))
    if op == '~=':
        value, tol = expected.split('±') if '±' in expected else expected.split('+-')
        return abs(num(actual) - num(value)) <= num(tol)
    if op in ('==', '!='):
        try:
            same = num(actual) == num(expected)
        except (TypeError, ValueError):
            same = str(actual).lower() == expected.lower() if isinstance(actual, bool) else str(actual) == expected
        return same if op == '==' else not same
    a, e = num(actual), num(expected)
    return {'<': a < e, '<=': a <= e, '>': a > e, '>=': a >= e}[op]


def run_check(a, path):
    started = [False]
    try:
        return check_lines(a, path, started)
    finally:
        if started[0]:   # the game the check started quits at the end, also after a failure
            try:
                cmd_quit(a)
            except Failed as e:
                print(f'vibctl: {e}', file=sys.stderr)


def check_lines(a, path, started):
    print(f'== {path}')
    fails = 0
    last_cmd, last = None, None
    kept = {}   # keep NAME: a result to compare later ones with, as ${NAME.path}
    port = None

    def substitute(text):
        def value(m):   # ${NAME.path} or ${NAME.path*FACTOR}
            ref, _, factor = m.group(1).partition('*')
            name, _, key = ref.partition('.')
            if name not in kept:
                raise Failed(f'{path}:{n}: ${{{m.group(1)}}}: nothing kept as {name}')
            try:
                v = get_path(kept[name], key) if key else kept[name]
            except (KeyError, IndexError):
                raise Failed(f'{path}:{n}: ${{{m.group(1)}}}: no such field')
            if factor:
                try:
                    v = round(float(v) * float(factor), 6)
                except (TypeError, ValueError):
                    raise Failed(f'{path}:{n}: ${{{m.group(1)}}}: not a number')
            return v if isinstance(v, str) else json.dumps(v)
        return re.sub(r'\$\{([^}]+)\}', value, text)

    for n, raw in enumerate(open(path, encoding='utf-8'), 1):
        line = raw.strip()
        if not line or line.startswith('#'):
            continue
        line = substitute(line)
        words = shlex.split(line)
        if words[0] == 'keep':
            if len(words) != 2 or last is None:
                raise Failed(f'{path}:{n}: keep NAME (after a command)')
            kept[words[1]] = last.get('result', {})
            continue
        if words[0] == 'sh':   # a shell command from the folder vibctl runs in; a non-zero exit fails the check
            p = subprocess.run(line[2:].strip(), shell=True, capture_output=True, text=True)   # the line as written
            res = {'exit': p.returncode, 'out': p.stdout.strip()}
            try:   # a command that prints one JSON object: its fields, for expect
                parsed = json.loads(res['out'].splitlines()[-1]) if res['out'] else None
                if isinstance(parsed, dict):
                    res.update(parsed)
            except ValueError:
                pass
            last_cmd, last = 'sh', {'ok': p.returncode == 0, 'result': res}
            port = None   # a shell command may have restarted the game (vibctl launcher play): find it again
            if p.returncode:
                print(f'FAIL {path}:{n}: {line}: exit {p.returncode} {p.stderr.strip()}')
                return fails + 1
            print(f'ok   {line}')
            continue
        if words[0] == 'start':
            sub = argparse.Namespace(**vars(a))
            o = start_parser().parse_args(words[1:])
            for k, v in vars(o).items():
                setattr(sub, k, v)
            cmd_start(sub)
            started[0] = True
            port = None
            continue
        if words[0] in ('quit', 'stop'):
            cmd_quit(a)
            started[0] = False
            port = None
            print(f'ok   {line}')
            continue
        if words[0] == 'expect':
            if len(words) < 4:
                raise Failed(f'{path}:{n}: expect PATH OP VALUE')
            p, op, expected = words[1], words[2], ' '.join(words[3:])
            if last is None:
                raise Failed(f'{path}:{n}: expect before any command')
            key = p.split('.', 1)[1] if p.split('.', 1)[0] == last_cmd and '.' in p else p
            try:
                actual = get_path(last.get('result', {}), key)
                ok = compare(actual, op, expected)
            except (KeyError, IndexError):
                actual, ok = '<missing>', False
            except (ValueError, TypeError) as e:
                actual, ok = f'<not comparable: {e}>', False
            if ok:
                shown = json.dumps(actual)
                print(f'PASS {p} {op} {expected}' + (f' ({shown})' if shown != json.dumps(expected) and len(shown) < 80
                                                     else ''))
            else:
                fails += 1
                print(f'FAIL {p}: {actual if isinstance(actual, str) and actual.startswith("<") else json.dumps(actual)}'
                      f' ({op} {expected})')
            continue
        if port is None:
            port, _ = find_target(a)
        if words[0] == 'sweep-settings':   # runs here, as a series of commands; its report is the result
            o = argparse.Namespace(**vars(a))
            o.json = False
            r = cmd_sweep(o, words[1:])
            last_cmd, last = 'sweep-settings', {'ok': True, 'result': r}
            print(f'ok   {line}')
            continue
        cmd, args, timeout = parse_command(words)
        r = request_ref(port, cmd, args, timeout)
        if cmd == 'ab':
            ab_composite(r)
        last_cmd, last = cmd, r
        if not r.get('ok'):
            print(f'FAIL {path}:{n}: {line}: {r.get("error")}')
            return fails + 1
        print(f'ok   {line}')
    print(f'{"PASS" if not fails else "FAIL"} {path}' + (f' ({fails} failed)' if fails else ''))
    return fails


# ---- main -----------------------------------------------------------------------------------------------------------

def start_parser():
    p = argparse.ArgumentParser(prog='vibctl start', add_help=False)
    p.add_argument('--save', default='')
    p.add_argument('--report', default='', help='start from an issue report bundle (vibctl reports): its save, '
                   'settings, camera and hour')
    p.add_argument('--mark', default='')
    p.add_argument('--set', action='append', default=[])
    p.add_argument('--label', default='')
    p.add_argument('--no-wait', action='store_true', help='fail at once if another run holds the run lock')
    p.add_argument('--menu', action='store_true', help='return once the game listens, without waiting for the world')
    p.add_argument('--launcher', action='store_true', help='show the launcher (off in runs otherwise) and return once '
                   'it shows; drive it with `vibctl launcher`')
    p.add_argument('--launcher-dir', default='', help='with --launcher: a prepared launcher folder (Mods/, Profiles/)')
    return p


# ---- the launcher (openspec: live-control) ----------------------------------------------------------------------------
# In a run the launcher writes <run>/launcher-state.json (its rows) and runs the lines vibctl appends to
# <run>/launcher-commands.txt: click ID, play, quit, shot PATH.

def launcher_state(run):
    try:
        return json.load(open(os.path.join(run, 'launcher-state.json')))
    except (OSError, ValueError):
        return None


def launcher_wait(run, timeout):
    t0 = time.time()
    st = os.path.join(run, 'launcher-state.json')
    mtime = os.path.getmtime(st) if os.path.exists(st) else 0
    while time.time() - t0 < timeout:
        if os.path.exists(st) and os.path.getmtime(st) > mtime and launcher_state(run):
            return launcher_state(run)
        try:
            if json.load(open(os.path.join(run, 'watchdog.json'))).get('state') == 'exited':
                raise Failed(f'the game exited before the launcher showed; see {run}/game.log')
        except (OSError, ValueError):
            pass
        time.sleep(0.25)
    raise Failed(f'the launcher did not show in {timeout} s', EXIT_TIMEOUT)


def cmd_launcher(a, words):
    """vibctl launcher state | wait | click ID | play | quit | shot PATH: JSON replies, for check files."""
    cur = current_run(build_dir(a))
    if not cur:
        raise Failed('no run')
    run = cur['run']
    what = words[0] if words else 'state'
    if what in ('key', 'type'):   # key enter|escape|selectall, type TEXT: into the focused field
        with open(os.path.join(run, 'launcher-commands.txt'), 'a') as f:
            f.write(f'{what} {" ".join(words[1:])}\n')
        time.sleep(0.4)
        launcher_wait(run, 10)
        what = 'state'
    if what in ('click', 'play', 'quit', 'shot', 'size'):
        line = what if what in ('play', 'quit') else f'{what} {" ".join(words[1:])}'
        if what == 'shot':
            path = os.path.abspath(words[1])
            os.makedirs(os.path.dirname(path), exist_ok=True)
            bmp = os.path.splitext(path)[0] + '.bmp'
            line = f'shot {bmp}'
        with open(os.path.join(run, 'launcher-commands.txt'), 'a') as f:
            f.write(line + '\n')
        if what == 'click':
            time.sleep(0.4)   # down and up take two frames, the state is written every fifth
            launcher_wait(run, 10)
        if what == 'shot':
            for _ in range(40):
                if os.path.exists(bmp):
                    break
                time.sleep(0.1)
            time.sleep(0.2)
            if path.lower().endswith('.png') and sys.platform == 'darwin':
                subprocess.run(['sips', '-s', 'format', 'png', bmp, '--out', path], capture_output=True)
                os.remove(bmp)
            print(json.dumps({'shot': path}))
            return
        if what == 'size':
            time.sleep(0.5)
            print(json.dumps({'size': words[1:]}))
            return
        if what == 'play':   # back once the game listens
            port_file = os.path.join(personal_dir(run), 'vibctl.port')
            t0 = time.time()
            while time.time() - t0 < 120:
                d = read_port_file(port_file)
                if d and os.path.getmtime(port_file) > t0 - 1:
                    print(json.dumps({'sent': 'play', 'port': d['port'], 'seconds': round(time.time() - t0, 1)}))
                    return
                time.sleep(0.25)
            raise Failed('the game did not listen 120 s after Play', EXIT_TIMEOUT)
        if what == 'quit':   # back once the process is gone
            for _ in range(120):
                try:
                    if json.load(open(os.path.join(run, 'watchdog.json'))).get('state') == 'exited':
                        print(json.dumps({'sent': 'quit', 'exited': True}))
                        return
                except (OSError, ValueError):
                    pass
                time.sleep(0.25)
            raise Failed('the game did not exit after quit', EXIT_TIMEOUT)
    if what == 'files':   # what the launcher wrote for the Default profile of this run
        local = os.path.join(run, 'Local', 'Oblivion')
        def lines(name):
            try:
                return [l.strip() for l in open(os.path.join(local, name), encoding='latin-1')
                        if l.strip() and not l.startswith('#')]
            except OSError:
                return []
        print(json.dumps({'plugins': lines('Plugins.txt'), 'mods': [os.path.basename(m) for m in lines('Mods.txt')]}))
        return
    if what == 'wait-unpacked':
        for _ in range(240):
            st = launcher_state(run)
            if st and not st.get('busy'):
                break
            time.sleep(0.25)
        time.sleep(0.5)   # the rescan after the last job
        what = 'state'
    st = launcher_wait(run, 60) if what == 'wait' else launcher_state(run)
    if not st:
        raise Failed('the launcher is not showing')
    rows = {r['id']: r for r in st['rows']}
    out = {'rows': len(st['rows']), 'busy': st.get('busy', False), 'profile': st.get('profile', ''), 'focused': next((r['id'] for r in st['rows'] if r['focused']), ''),
           'tab': next((r['label'] for r in st['rows'] if r['id'].startswith('tab:') and r['value'] == 'open'), ''),
           'values': {k.replace('.', '_').replace(' ', '_'): r['value'] for k, r in rows.items()}}   # path-safe keys
    print(json.dumps(out))


def main(argv):
    p = argparse.ArgumentParser(prog='vibctl', description=__doc__ and __doc__.split('\n')[0])
    p.add_argument('--json', action='store_true', help='print the raw reply')
    p.add_argument('--port', type=int, help='talk to the game on this port')
    p.add_argument('--attach', choices=['user', 'run'], help='user: the user\'s own game')
    p.add_argument('--build', help='the build folder (default build/<platform> of this checkout)')
    p.add_argument('--game-dir', help='the folder holding the game\'s Data (default: CMake\'s VIBLIVION_GAME_DIR)')
    p.add_argument('words', nargs=argparse.REMAINDER)
    a = p.parse_args(argv)
    if not a.words:
        p.print_help()
        return EXIT_FAILED
    try:
        if a.words[0] == '_watchdog':
            watchdog(a.words[1])
            return EXIT_OK
        if a.words[0] == 'start':
            o = start_parser().parse_args(a.words[1:])
            for k, v in vars(o).items():
                setattr(a, k, v)
            cmd_start(a)
            return EXIT_OK
        if a.words[0] in ('quit', 'stop'):
            cmd_quit(a)
            return EXIT_OK
        if a.words[0] == 'launcher':
            cmd_launcher(a, a.words[1:])
            return EXIT_OK
        if a.words[0] == 'runs':
            cmd_runs(a)
            return EXIT_OK
        if a.words[0] == 'reports':
            cmd_reports(a)
            return EXIT_OK
        if a.words[0] == 'sweep-settings':
            return EXIT_OK if not cmd_sweep(a, a.words[1:])['failures'] else EXIT_FAILED
        if a.words[0] == 'check':
            fails = sum(run_check(a, f) for f in a.words[1:])
            return EXIT_OK if not fails else EXIT_FAILED
        cmd, args, timeout = parse_command(a.words)
        port, _ = find_target(a)
        r = request_ref(port, cmd, args, timeout)
        if cmd == 'ab':
            ab_composite(r)
        if a.json:
            print(json.dumps(r))
        elif r.get('ok'):
            print(fmt_result(cmd, r))
        else:
            print(f'{cmd}: {r.get("error")}', file=sys.stderr)
        if r.get('ok'):
            # A reload whose new text did not compile kept the old shaders: report it as a failure.
            return EXIT_FAILED if cmd == 'reload-shaders' and r['result'].get('errors') else EXIT_OK
        return EXIT_TIMEOUT if r.get('code') == 'timeout' else EXIT_FAILED
    except Failed as e:
        print(f'vibctl: {e}', file=sys.stderr)
        return e.code


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
