#!/usr/bin/env python3
"""add-loading-feedback agent check driver: one short City Isle run (Save 9, 60 fps, sound off) that starts as a
release does on a first start, and the numbers from its RHI.log:
  - VK_RHI_NO_SHIPPED_SPIRV=1 and an empty SPIR-V cache: every package shader compiles at start-up, as in a release;
  - VK_RHI_CACHE_TAG=check: the run uses a release's cache file name (pipelines-check.bin). The cache folder holds a
    copy of the user's large development cache twice: as pipelines.bin (another build's, which must not be read) and
    as pipelines-check.bin (this "release's" own, loaded in the background);
  - the shipped manifest (build/macos/VkShaders/pipelines.manifest, from toolchain/pipelines.manifest).
After the world shows: 10 s of play, a shot with the shader notice held on (iShaderNoticeMs -1), then quit.
Prints one JSON object of results, which add-loading-feedback.chk checks. Shots go to
build/macos/review/add-loading-feedback/.
  python3 -I toolchain/tools/checks/loading_feedback.py [--cache PATH]"""
import argparse, glob, json, os, re, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
BUILD = os.path.join(ROOT, 'build', 'macos')
REVIEW = os.path.join(BUILD, 'review', 'add-loading-feedback')
VIBCTL = [sys.executable, '-I', os.path.join(ROOT, 'toolchain', 'tools', 'vibctl', 'vibctl.py')]


def vibctl(*args, env=None, check=True):
    p = subprocess.run(VIBCTL + list(args), cwd=ROOT, env=env, capture_output=True, text=True)
    if check and p.returncode:
        sys.exit(f'vibctl {" ".join(args)} failed: {p.stdout[-1500:]}{p.stderr[-1500:]}')
    return p.stdout


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--cache', default=os.path.expanduser('~/games/oblivion/VkShaderCache/pipelines.bin'),
                    help='the large development pipeline cache to start with')
    a = ap.parse_args()
    if not os.path.isfile(os.path.join(BUILD, 'VkShaders', 'pipelines.manifest')):
        sys.exit('no shipped manifest in build/macos/VkShaders: build first')
    os.makedirs(REVIEW, exist_ok=True)
    tmp = tempfile.mkdtemp(prefix='loading-check-')
    cache = os.path.join(tmp, 'VkShaderCache')
    os.makedirs(cache)
    big = os.path.getsize(a.cache) if os.path.isfile(a.cache) else 0
    if big:
        shutil.copyfile(a.cache, os.path.join(cache, 'pipelines.bin'))
        shutil.copyfile(a.cache, os.path.join(cache, 'pipelines-check.bin'))
    env = dict(os.environ, VK_RHI_SHADER_CACHE=cache, VK_RHI_NO_SHIPPED_SPIRV='1', VK_RHI_CACHE_TAG='check',
               VK_RHI_BOOT_TRACE='1', VK_RHI_NOTICE_IN_SHOTS='1', VK_RHI_BOOT_SHOT=os.path.join(REVIEW, 'boot'))
    for f in glob.glob(os.path.join(REVIEW, 'boot-*.png')):
        os.remove(f)
    out = vibctl('start', '--save', 'Save 9', '--label', 'loading-check', '--set', 'Audio:bSoundEnabled=0',
                 '--set', 'Audio:bMusicEnabled=0', '--set', 'Display:iMaxFPS=60', env=env)
    menu = re.search(r'main menu at ([\d.]+) s', out)
    world = re.search(r'in world at ([\d.]+) s', out)
    vibctl('wait', 'seconds', '10')
    vibctl('set', 'Display:iShaderNoticeMs', '-1')
    shot = vibctl('shot')
    vibctl('set', 'Display:iShaderNoticeMs', '250')
    vibctl('quit', check=False)
    run = sorted(glob.glob(os.path.join(BUILD, 'runs', '*-loading-check')))[-1]
    log = open(os.path.join(run, 'RHI.log'), encoding='latin-1').read()
    m = re.search(r'(\S+\.png) \d+x\d+', shot)
    if m and os.path.isfile(m.group(1)):
        subprocess.run(['sips', '-Z', '1400', m.group(1), '--out', os.path.join(REVIEW, 'notice.png')],
                       capture_output=True)
    for f in glob.glob(os.path.join(REVIEW, 'boot-*.png')):
        if not f.endswith('-small.png'):
            subprocess.run(['sips', '-Z', '1400', f, '--out', f[:-4] + '-small.png'], capture_output=True)

    r = {'run': run, 'big_cache_mb': big >> 20}
    first = re.search(r'boot screen: first frame (\d+) ms after the device', log)
    r['first_boot_ms'] = int(first.group(1)) if first else -1
    end = re.search(r'boot screen ended .*?: (\d+) boot frames over (\d+) ms, longest gap (\d+) ms', log)
    r['boot_frames'] = int(end.group(1)) if end else 0
    r['boot_ms'] = int(end.group(2)) if end else 0
    r['longest_gap_ms'] = int(end.group(3)) if end else -1
    steps = []
    for s in re.findall(r'boot frame \d+ at \d+ ms: ([^,]+), shaders', log):
        if not steps or steps[-1] != s:
            steps.append(s)
    r['steps'] = ' > '.join(steps)
    r['step_game_data'] = 'Loading game data' in steps
    counts = re.findall(r'boot frame \d+ at \d+ ms: [^,]+, shaders (\d+) of (\d+)', log)
    r['count_grows'] = len(counts) > 2 and int(counts[-1][0]) > int(counts[0][0])
    wait = re.search(r'boot: waited (\d+) ms for (\d+) of (\d+) shaders', log)
    r['shaders_done'] = int(wait.group(2)) if wait else 0
    r['shaders_total'] = int(wait.group(3)) if wait else -1
    r['shader_wait_ms'] = int(wait.group(1)) if wait else -1
    r['shaders_all_done'] = r['shaders_done'] == r['shaders_total']
    cache_line = re.search(r'pipeline cache (\S+): ([^(]+) \((\d+) KB\) in (\d+) ms', log)
    r['cache_file'] = os.path.basename(cache_line.group(1)) if cache_line else ''
    r['cache_result'] = cache_line.group(2).strip() if cache_line else ''
    r['cache_ms'] = int(cache_line.group(4)) if cache_line else -1
    r['other_cache_read'] = bool(re.search(r'pipeline cache \S*/pipelines\.bin', log))
    pre = re.search(r'prewarm: (\d+) manifest entries \((\d+) shipped\), (\d+) pipelines built, (\d+) failed', log)
    r['shipped_entries'] = int(pre.group(2)) if pre else 0
    r['prewarm_entries'] = int(pre.group(1)) if pre else -1   # the shipped ones no draw had built already
    r['prewarm_built'] = int(pre.group(3)) if pre else 0
    r['prewarm_all_built'] = r['prewarm_built'] == r['prewarm_entries']
    # Render-thread compiles after the boot screen ended, in the frames the player sees.
    after = log.split('boot screen ended', 1)[1] if 'boot screen ended' in log else ''
    frames = [(float(p) + float(s)) for p, s in
              re.findall(r'render-thread compile in frame \d+: \d+ pipelines \(([\d.]+) ms\), \d+ shaders \(([\d.]+) ms\)', after)]
    r['world_compile_max_ms'] = round(max(frames), 1) if frames else 0.0
    r['main_menu_s'] = float(menu.group(1)) if menu else -1
    r['in_world_s'] = float(world.group(1)) if world else -1
    r['shot_count'] = os.path.isfile(os.path.join(REVIEW, 'boot-count.png'))
    r['shot_notice'] = os.path.isfile(os.path.join(REVIEW, 'notice.png'))
    shutil.rmtree(tmp, ignore_errors=True)
    print(json.dumps(r))


if __name__ == '__main__':
    main()
