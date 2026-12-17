#!/usr/bin/env python3
"""Original Oblivion as numbers, for check files (openspec: player-options). Modes, each printing one JSON object:
  --image-ab REF   in a held world: the final image with Original Oblivion on against the same frame with it off and
                   every setting of REF at its off value, and that frame against itself (the noise):
                   {"diff": D, "noise": N, "keys": K}. REF is
                     registry  the members of src/Oblivion/Misc/PlayerOptions.cpp at their vanilla values
                     upstream  every [Display] setting the fork adds against upstream (git diff upstream/main...HEAD),
                               an independent list: bools off, ints at 0 but the fine values (radius, length, water,
                               grading ...), which keep their code defaults; a member missing from the registry shows
                               up here as a difference
                   Every value is put back afterwards, and Original Oblivion is left off.
  --report-from-run  a report bundle (bundle folder with the newest run's Oblivion.ini and save) for `start --report`:
                     {"dir": PATH}
  python3 toolchain/tools/checks/player_options.py --image-ab registry"""
import json, os, re, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
V = os.environ.get('VIBCTL') or os.path.join(HERE, '..', 'vibctl', 'vibctl')
FINE = re.compile(r'(Radius|Distance|Softness|Length|Thickness|Samples|Falloff|Base|Sky|Anisotropy|Scattering|'
                  r'LocalLights|Exposure|White|Threshold|Intensity|Aperture|DialogueRange|FadeDistance|Interior|Bounce|'
                  r'Contrast|Slice|Level|Amount)$|^iWater(?!Style)|^iGrade|^iVignetteRadius|^iDOFStrength')
DEBUG = re.compile(r'Debug|Log$|Compare|ProbeView')


def vib(*args):
    p = subprocess.run([V, '--json'] + list(args), capture_output=True, text=True)
    if p.returncode:
        sys.exit(f'vibctl {" ".join(args)}: {p.stdout.strip()} {p.stderr.strip()}')
    return json.loads(p.stdout).get('result', {})


def outside(key):   # "iSSAOStrength:Display" -> "Display:iSSAOStrength"
    k, s = key.split(':')
    return f'{s}:{k}'


def registry():
    src = open(os.path.join(ROOT, 'src', 'Oblivion', 'Misc', 'PlayerOptions.cpp')).read()
    out = {}
    for k, v in re.findall(r'\{ "([a-zA-Z]+:[A-Za-z]+)", (-?\d+) \}', src):
        out[outside(k)] = int(v)
    return out


def upstream():
    diff = subprocess.run(['git', '-C', ROOT, 'diff', 'upstream/main...HEAD', '--', 'src'],
                          capture_output=True).stdout.decode('latin-1')
    out = {}
    for key in re.findall(r'^\+SettingT<INISettingCollection> +[a-zA-Z]+\("([a-zA-Z]+:Display)"', diff, re.M):
        name = key.split(':')[0]
        if name[0] == 'b':
            out[outside(key)] = 0
        elif name[0] == 'i' and (DEBUG.search(name) or not FINE.search(name)):
            out[outside(key)] = 0
    if not out:
        sys.exit('player_options: no fork settings in the upstream diff (git fetch upstream?)')
    out['GameFeel:iGFEnabled'] = 0
    return out


def shot(path):
    vib('wait', 'frames', '45')
    vib('shot', '--scale', '0.25', '--out', path)


def diff(a, b):
    p = subprocess.run([sys.executable, os.path.join(HERE, 'shot_diff.py'), a, b], capture_output=True, text=True)
    return json.loads(p.stdout)['diff']


def image_ab(ref):
    keys = registry() if ref == 'registry' else upstream()
    before = {k: vib('get', k)['value'] for k in keys}
    with tempfile.TemporaryDirectory() as d:
        vib('set', 'General:bOriginalOblivion', '1')
        shot(os.path.join(d, 'on.png'))
        vib('set', 'General:bOriginalOblivion', '0')
        vib('wait', 'frames', '3')
        for k, v in keys.items():
            vib('set', k, str(v))
        shot(os.path.join(d, 'off.png'))
        shot(os.path.join(d, 'off2.png'))
        result = {'diff': diff(os.path.join(d, 'on.png'), os.path.join(d, 'off.png')),
                  'noise': diff(os.path.join(d, 'off.png'), os.path.join(d, 'off2.png')), 'keys': len(keys)}
    for k, v in before.items():
        vib('set', k, v)
    return result


def report_from_run():
    runs = os.path.join(ROOT, 'build', 'macos', 'runs')
    run = max((os.path.join(runs, r) for r in os.listdir(runs) if os.path.isdir(os.path.join(runs, r))),
              key=os.path.getmtime)
    personal = os.path.join(run, 'My Games', 'Oblivion')
    out = tempfile.mkdtemp(prefix='player-options-report-')
    shutil.copy2(os.path.join(personal, 'Oblivion.ini'), out)
    for f in os.listdir(os.path.join(personal, 'Saves')):
        if f.endswith('.ess'):
            shutil.copy2(os.path.join(personal, 'Saves', f), out)
    json.dump({}, open(os.path.join(out, 'report.json'), 'w'))
    return {'dir': out, 'from': os.path.basename(run)}


if __name__ == '__main__':
    if '--image-ab' in sys.argv:
        print(json.dumps(image_ab(sys.argv[sys.argv.index('--image-ab') + 1])))
    elif '--report-from-run' in sys.argv:
        print(json.dumps(report_from_run()))
    else:
        sys.exit(__doc__)
