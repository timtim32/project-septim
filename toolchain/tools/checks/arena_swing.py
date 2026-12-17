#!/usr/bin/env python3
"""Melee timing in the Arena as numbers, for check files (openspec: player-options, gameplay-settings-menu). In a run
already in the world: the player goes to the Arena floor, a Blue Team Combatant stands restrained 60 units in front,
and the player swings their own weapon N times (plain clicks). Prints one JSON object:
  press_to_hit   ms from each press to the third-person Hit phase of that swing
  mean           their mean
  hitstop        ms of each landed hit's hit-stop (the feel pack's "feel" event; absent with the pack off)
  windup         the wind-up speed factor logged with each hit
  melee, camera  the Melee Feel and Camera Punch strengths logged with each hit
  shakes         hits that added camera trauma (the camera still shakes)
  hits           landed hits
Use: `sh python3 toolchain/tools/checks/arena_swing.py --swings 4` in a check file,
or `--setup-only` once and then `--swings N --no-setup` for later batches in the same run."""
import json, os, subprocess, sys

V = os.environ.get('VIBCTL') or os.path.join(os.path.dirname(__file__), '..', 'vibctl', 'vibctl')


def vib(*args, ok=False):
    p = subprocess.run([V, '--json'] + list(args), capture_output=True, text=True)
    if p.returncode and not ok:
        sys.exit(f'vibctl {" ".join(args)}: {p.stdout.strip()} {p.stderr.strip()}')
    try:
        return json.loads(p.stdout).get('result', {})
    except ValueError:
        return {}


def setup():
    vib('console', 'player.PositionCell 314.6 344.2 -14 135 ICArena')
    vib('wait', 'in-world')
    vib('wait', 'seconds', '1')
    vib('console', 'player.placeatme 0002ACD2 1 60 0')
    vib('wait', 'seconds', '2')   # the leveled gear is handed out after about 2 s
    refs = vib('refs', '--radius', '1000').get('refs', [])
    ref = next((r for r in refs if r.get('base', {}).get('id') == '0002ACD2'), None)
    if not ref:
        sys.exit('arena_swing: no Blue Team Combatant placed')
    rid = ref['ref']
    vib('console', '--ref', rid, 'SetRestrained 1')
    vib('console', '--ref', rid, 'SetActorValue Health 100000')
    vib('move', rid, '315', '284', '-20')
    vib('console', 'player.setangle z 180')
    vib('console', 'player.setangle x 8')
    vib('wait', 'frames', '10')
    return rid


def opponent():
    refs = vib('refs', '--radius', '2000').get('refs', [])
    return next((r['ref'] for r in refs if r.get('base', {}).get('id') == '0002ACD2'), None)


def swings(n):
    start = vib('events', '--type', 'combat', '--since', '0').get('now', 0.0)
    rid = opponent()
    for _ in range(n):
        if rid:   # back in front before every swing: a vanilla knockback pushes it out of reach
            vib('move', rid, '315', '284', '-20')
            vib('wait', 'frames', '5')
        vib('click', '1512', '917')
        vib('wait', 'seconds', '2')
    evs = vib('events', '--type', 'combat', '--since', '120').get('events', [])
    evs = [e for e in evs if e['t'] >= start]
    out = {'press_to_hit': [], 'hitstop': [], 'windup': [], 'melee': [], 'camera': [], 'shakes': 0, 'hits': 0}
    press = None
    for e in evs:
        t = e['text']
        if t == 'press':
            press = e['t']
        elif t.startswith('phase ref=00000014 view=3rd') and 'action=1' in t and press is not None:
            out['press_to_hit'].append(round((e['t'] - press) * 1000))
            press = None
        elif t.startswith('damage ref=00000014'):
            out['hits'] += 1
        elif t.startswith('feel hitstop='):
            kv = dict(x.split('=', 1) for x in t[5:].split() if '=' in x)
            out['hitstop'].append(float(kv['hitstop'].rstrip('ms')))
            out['windup'].append(float(kv.get('windup', 'nan')))
            out['melee'].append(float(kv.get('melee', 'nan')))
            out['camera'].append(float(kv.get('camera', 'nan')))
            out['shakes'] += float(kv.get('trauma', '0')) > 0
    p = out['press_to_hit']
    out['mean'] = round(sum(p) / len(p)) if p else -1
    return out


if __name__ == '__main__':
    n = int(sys.argv[sys.argv.index('--swings') + 1]) if '--swings' in sys.argv else 4
    if '--no-setup' not in sys.argv:
        setup()
    if '--setup-only' in sys.argv:
        print(json.dumps({'setup': True}))
    else:
        print(json.dumps(swings(n)))
