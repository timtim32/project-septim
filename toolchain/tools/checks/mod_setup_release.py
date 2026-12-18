#!/usr/bin/env python3
"""add-mod-setup agent check on a release (task 6.3): the packaged macOS release (package_release.py's zip), unzipped
outside the game folder and started as a player (a fake HOME, so the launcher folder is that HOME's Project Septim;
no VIBLIVION_USER_DIR), on an APFS clone of the game. The launcher is driven through VIBLIVION_LAUNCHER_CONTROL, which
release builds keep: the setup test packages (make_test_mod.py) and DarNified UI 1.3.2 through their options pages,
DarN's recipe read from Recipes/ beside the binary. Then Play: the harness loads Save 9 (sound off, 60 fps) and quits
after 90 s; the release's log must list DarN's font settings, and the clone's Oblivion.ini must keep the game's fonts.
Release builds have no vibctl, so the in-game values are read from the log, not asked. Prints one JSON object, which
add-mod-setup-release.chk checks. Shots in build/macos/review/add-mod-setup/release-*.png.
  python3 -I toolchain/tools/checks/mod_setup_release.py ZIP [--darn PATH] [--keep]"""
import argparse, json, os, shutil, signal, subprocess, sys, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
BUILD = os.path.join(ROOT, 'build', 'macos')
REVIEW = os.path.join(BUILD, 'review', 'add-mod-setup')
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'toolchain', 'tools', 'vibctl'))
import vibctl  # noqa: E402  (user_base, personal_dir, find_save)
from install_wizard import bmp2png, set_ini  # noqa: E402
from mod_setup import DARN, ini_lines  # noqa: E402


class Release:
    def __init__(self, work):
        self.w = work
        self.home = os.path.join(work, 'home')
        self.game = os.path.join(work, 'Oblivion')
        self.release = os.path.join(work, 'release')
        self.ctl = os.path.join(work, 'ctl')
        self.launcher = os.path.join(self.home, 'Library', 'Application Support', 'Project Septim')
        self.proc = None
        for d in (self.home, self.ctl, self.launcher):
            os.makedirs(d, exist_ok=True)

    def start(self):
        env = {k: v for k, v in os.environ.items() if not k.startswith(('VIBLIVION_', 'TES4_'))}
        env.update(HOME=self.home, VIBLIVION_BACKGROUND='1', VIBLIVION_LAUNCHER_CONTROL=self.ctl,
                   VIBLIVION_NO_FOLDER_PICKER='1')
        self.log = os.path.join(self.ctl, 'stderr.log')
        self.proc = subprocess.Popen([os.path.join(self.release, 'Oblivion64')], cwd=self.release, env=env,
                                     stdout=open(self.log, 'a'), stderr=subprocess.STDOUT, start_new_session=True)
        return self.wait_state(0)

    def state(self):
        try:
            return json.load(open(os.path.join(self.ctl, 'launcher-state.json')))
        except (OSError, ValueError):
            return None

    def wait_state(self, newer, timeout=60):
        p = os.path.join(self.ctl, 'launcher-state.json')
        end = time.time() + timeout
        while time.time() < end:
            if os.path.exists(p) and os.path.getmtime(p) > newer and self.state():
                return self.state()
            if self.proc.poll() is not None:
                raise SystemExit('mod_setup_release: the release exited; see ' + self.log)
            time.sleep(0.2)
        raise SystemExit('mod_setup_release: the launcher did not answer')

    def rows(self):
        st = self.state() or {'rows': []}
        return {r['id']: r for r in st['rows']}

    def cmd(self, line):
        p = os.path.join(self.ctl, 'launcher-state.json')
        t = os.path.getmtime(p) if os.path.exists(p) else 0
        with open(os.path.join(self.ctl, 'launcher-commands.txt'), 'a') as f:
            f.write(line + '\n')
        time.sleep(0.5)
        self.wait_state(t)
        time.sleep(0.4)
        return self.rows()

    def answer(self, pick):
        r = self.rows()
        if pick is not None:
            for k, v in r.items():
                if k.startswith('setup-choice:') and (v['value'] == 'On') != (k[len('setup-choice:'):] in pick):
                    r = self.cmd('click ' + k)
        return self.cmd('click setup-next')

    def shot(self, name):
        bmp = os.path.join(self.ctl, name + '.bmp')
        self.cmd('shot ' + bmp)
        for _ in range(30):
            if os.path.exists(bmp) and os.path.getsize(bmp) > 0:
                break
            time.sleep(0.2)
        time.sleep(0.5)
        bmp2png(bmp, os.path.join(REVIEW, name + '.png'))
        os.remove(bmp)

    def stop(self):
        if self.proc and self.proc.poll() is None:
            os.killpg(self.proc.pid, signal.SIGTERM)
            try:
                self.proc.wait(10)
            except subprocess.TimeoutExpired:
                os.killpg(self.proc.pid, signal.SIGKILL)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('zip')
    ap.add_argument('--darn', default=DARN)
    ap.add_argument('--keep', action='store_true')
    a = ap.parse_args()
    os.makedirs(REVIEW, exist_ok=True)
    work = os.path.realpath(tempfile.mkdtemp(prefix='septim-modsetup-release-'))
    m = Release(work)
    r = {}
    try:
        # the release, unzipped as a player would (ditto keeps the modes zipfile drops)
        subprocess.run(['ditto', '-x', '-k', a.zip, m.release], check=True)
        r['recipe_beside_binary'] = os.path.exists(
            os.path.join(m.release, 'Recipes', 'darnified-ui-1.3.2-4C61A8A9.txt'))
        # the game: an APFS clone, nothing of the user's runs in it, Save 9 and a muted ini with the harness
        src = next((l.split('=', 1)[1].strip() for l in open(os.path.join(BUILD, 'CMakeCache.txt'))
                    if l.startswith('VIBLIVION_GAME_DIR:')), os.path.expanduser('~/games/oblivion'))
        subprocess.run(['cp', '-c', '-R', src, m.game], check=True)
        for n in os.listdir(m.game):
            if n in ('My Games', 'Local', 'RHI.log', 'obse.log', 'Harness.log', 'vibctl.port', 'viblivion-run.lock'):
                p = os.path.join(m.game, n)
                shutil.rmtree(p) if os.path.isdir(p) else os.remove(p)
        shutil.rmtree(os.path.join(m.game, 'Data', 'LUTs'), ignore_errors=True)
        personal = os.path.join(m.game, 'My Games', 'Oblivion')
        os.makedirs(os.path.join(personal, 'Saves'))
        save = vibctl.find_save(os.path.join(vibctl.personal_dir(vibctl.user_base(BUILD)), 'Saves'), 'Save 9')
        for ext in ('.ess', '.obse'):
            p = os.path.splitext(save)[0] + ext
            if os.path.exists(p):
                shutil.copy2(p, os.path.join(personal, 'Saves'))
        ini = open(os.path.join(m.game, 'Oblivion_default.ini'), encoding='latin-1').read()
        for sec, k, v in [('Audio', 'bSoundEnabled', '0'), ('Audio', 'bMusicEnabled', '0'),
                          ('General', 'SIntroSequence', ''), ('General', 'bAlwaysActive', '1'),
                          ('Display', 'bFull Screen', '0'), ('Display', 'iSize W', '1280'),
                          ('Display', 'iSize H', '720'), ('Display', 'iFPSClamp', '60'),
                          ('General', 'sHarnessLoadSave', os.path.splitext(os.path.basename(save))[0]),
                          ('General', 'fHarnessLoadDelay', '0'), ('General', 'fHarnessMaxRunTime', '90')]:
            ini = set_ini(ini, sec, k, v)
        oini = os.path.join(personal, 'Oblivion.ini')
        open(oini, 'w', encoding='latin-1').write(ini)
        # the launcher folder: setup done, the clone as the game, the test packages and DarN in Mods/
        with open(os.path.join(m.launcher, 'launcher.ini'), 'w') as f:
            f.write(f'[Launcher]\nbSetupDone=1\nsGameFolder={m.game}\n')
        mods = os.path.join(m.launcher, 'Mods')
        os.makedirs(mods)
        made = json.loads(subprocess.run([sys.executable, '-I', os.path.join(HERE, 'make_test_mod.py'),
                                          os.path.join(work, 'made')], capture_output=True, text=True,
                                         check=True).stdout)
        for k in ('bain', 'script', 'csharp', 'obse'):
            shutil.copy2(made[k], mods)
        r['darn_present'] = os.path.exists(a.darn)
        if r['darn_present']:
            shutil.copy2(a.darn, os.path.join(mods, 'DarNified UI.zip'))

        # the launcher
        m.start()
        m.cmd('click tab:Mods')
        for _ in range(240):
            st = m.state()
            if st and not st.get('busy'):
                break
            time.sleep(0.25)
        time.sleep(1)
        st = m.rows()
        note = lambda n: st.get('modnote:' + n, {}).get('value', '')
        r['bain_needs_setup'] = 'needs setup' in note('SeptimTestBain')
        r['script_needs_setup'] = 'needs setup' in note('SeptimTestScript')
        r['csharp_blocked'] = 'setup cannot run here' in note('SeptimTestCSharp')
        r['obse_flagged'] = 'needs OBSE plugins' in note('SeptimTestObse')
        m.shot('release-mods-before')
        m.cmd('click mod:SeptimTestBain')
        m.answer(['Large'])
        m.cmd('click setup-install')
        size = os.path.join(mods, 'SeptimTestBain', 'textures', 'septim', 'size.dds')
        r['bain_large'] = os.path.exists(size) and open(size, 'rb').read().endswith(b'large')
        m.cmd('click mod:SeptimTestScript')
        m.answer(['Blue'])
        m.cmd('click setup-install')
        xml = os.path.join(mods, 'SeptimTestScript', 'menus', 'main', 'hud_reticle.xml')
        r['script_xml_edited'] = os.path.exists(xml) and '<menufade> 0.5 </menufade>' in open(
            xml, encoding='latin-1').read()
        if r['darn_present']:
            st = m.cmd('click mod:DarNified UI')
            for _ in range(6):
                if not st.get('setup-question'):
                    break
                st = m.answer(None)
            r['darn_ready_files'] = int(st.get('setup-files', {}).get('value', '0') or 0)
            m.cmd('click setup-install')
            d = os.path.join(mods, 'DarNified UI')
            r['darn_files'] = sum(len(f) for _, _, f in os.walk(d)) - 1
            rec = os.path.join(d, 'septim-mod.ini')
            r['darn_recipe'] = os.path.exists(rec) and 'recipe=darnified-ui-1.3.2-4C61A8A9.txt' in open(rec).read()
        r['darn_on'] = m.rows().get('mod:DarNified UI', {}).get('value') == 'On'
        m.shot('release-mods-after')

        # the game: the harness loads Save 9 and quits after 90 s
        with open(os.path.join(m.ctl, 'launcher-commands.txt'), 'a') as f:
            f.write('play\n')
        try:
            m.proc.wait(240)
        except subprocess.TimeoutExpired:
            r['timed_out'] = True
            m.stop()
        log = open(m.log, encoding='latin-1', errors='replace').read()
        hlog = os.path.join(m.game, 'Harness.log')
        hlog = open(hlog, encoding='latin-1', errors='replace').read() if os.path.exists(hlog) else ''
        r['exit_code'] = m.proc.returncode
        r['harness_quit'] = 'fHarnessMaxRunTime: quitting' in hlog or 'fHarnessMaxRunTime: quitting' in log
        r['overlay_font2_darn'] = 'mod overlay: ini sfontfile_2:fonts = Data\\Fonts\\DarN_Kingthings_Petrock_14.fnt' in log
        r['overlay_mods'] = next((l for l in log.splitlines() if l.startswith('mod overlay:') and 'files from' in l), '')
        fonts = ini_lines(oini, 'Fonts')
        r['ini_keeps_game_fonts'] = bool(fonts) and not any('darn' in v.lower() for v in fonts.values())
        r['nothing_beside_binary'] = sorted(n for n in os.listdir(m.release) if n not in (
            'Oblivion64', 'Recipes', 'Data', 'Glyphs', 'VkShaders', 'viblivion-licenses', 'VIBLIVION-README.txt')
            and not n.endswith('.dylib'))
        r['real_launcher_dir_untouched'] = not os.path.exists(os.path.join(
            os.path.expanduser('~'), 'Library', 'Application Support', 'Project Septim', 'Mods', '.source',
            'SeptimTestBain'))
    finally:
        m.stop()
        if not a.keep:
            shutil.rmtree(work, ignore_errors=True)
        else:
            r['work'] = work
    print(json.dumps(r))


if __name__ == '__main__':
    main()
