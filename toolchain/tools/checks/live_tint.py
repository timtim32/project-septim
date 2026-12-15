#!/usr/bin/env python3
"""Live shader edit for checks: tints a replacement shader magenta through the file watcher, measures a region of the
running game before, while tinted and after the revert, and prints the three results as one JSON line.

The shader file is always put back, also when a step fails or the script is stopped.

    live_tint.py SHADER X0 Y0 X1 Y1 [--timeout S]
    live_tint.py replacement/skin_ps 1440 360 1560 470

Used from check files with `sh` (vibctl reads the JSON line as the step's result):
    sh python3 toolchain/tools/checks/live_tint.py replacement/skin_ps 1440 360 1560 470
    expect sh.drop > 0.1
"""
import argparse, json, os, subprocess, sys, time

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
VIBCTL = os.path.join(ROOT, 'toolchain', 'tools', 'vibctl', 'vibctl')
MARK = '  // live_tint.py'


def vibctl(*words):
    p = subprocess.run([VIBCTL, '--json', *words], capture_output=True, text=True)
    if p.returncode:
        raise SystemExit(f'vibctl {" ".join(words)}: {p.stderr.strip() or p.stdout.strip()}')
    return json.loads(p.stdout)['result']


def wait_reload(shader, timeout):
    """Waits until the status line names the watcher's reload of the shader (each command replaces the status line,
    so a reload after the last command is the newest text); returns it, or the last text after the time-out."""
    end = time.time() + timeout
    status = ''
    while time.time() < end:
        status = vibctl('state')['status']
        if f'reload {shader}' in status:
            return status
        time.sleep(0.25)
    return status


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('shader')
    ap.add_argument('box', nargs=4, type=int)
    ap.add_argument('--timeout', type=float, default=20.0, help='seconds to wait for each reload')
    a = ap.parse_args()
    path = os.path.join(ROOT, 'src', 'RHI', 'Vulkan', 'shaders', a.shader + '.glsl')
    original = open(path, encoding='utf-8').read()
    lines = original.split('\n')
    # The last `return vec4(color` of the file: the shader's output.
    at = max((i for i, l in enumerate(lines) if l.strip().startswith('return vec4(color')), default=None)
    if at is None:
        raise SystemExit(f'{path}: no "return vec4(color" line to tint before')
    indent = lines[at][:len(lines[at]) - len(lines[at].lstrip())]
    tinted = '\n'.join(lines[:at] + [indent + 'color *= vec3(1.0, 0.0, 1.0);' + MARK] + lines[at:])
    box = [str(v) for v in a.box]
    result = {'shader': a.shader}
    try:
        result['before'] = vibctl('region', *box, 'final')
        t = time.time()
        open(path, 'w', encoding='utf-8').write(tinted)
        result['status'] = wait_reload(a.shader, a.timeout)
        result['reload_s'] = round(time.time() - t, 2)
        vibctl('wait', 'frames', '5')
        result['tinted'] = vibctl('region', *box, 'final')
    finally:
        open(path, 'w', encoding='utf-8').write(original)
    result['status_after'] = wait_reload(a.shader, a.timeout)
    vibctl('wait', 'frames', '5')
    result['after'] = vibctl('region', *box, 'final')
    # Relative to the mean before: how much darker the tint made the region, and how close the revert came back.
    before = result['before']['mean'] or 1e-6
    result['drop'] = round(1.0 - result['tinted']['mean'] / before, 4)
    result['restored'] = round(result['after']['mean'] / before, 4)
    print(json.dumps(result))


if __name__ == '__main__':
    sys.exit(main())
