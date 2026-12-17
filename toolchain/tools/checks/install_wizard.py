#!/usr/bin/env python3
"""add-install-wizard agent check driver: the setup wizard and a release run from outside the game folder, on a fake
computer. Builds, in a fresh temporary folder:
  home/    a HOME with a Steam root whose libraryfolders.vdf names a second library, and a CrossOver bottle "Games"
           holding a GOG-style Oblivion (an empty Oblivion.esm, enough for the wizard)
  lib2/    that second Steam library: appmanifest_22330.acf names "Oblivion GOTY", an APFS clone of the real game
           with one save of the user's and a muted ini in its My Games (Default's user folder on macOS)
  release/ the development binary as "the release": Oblivion64, its .dylibs, Data/LUTs (toolchain/luts)
  empty/, Oblivion Remastered/, plain/Data/Oblivion.esm   folders for the wizard's checks
Then starts the release as a player (that HOME, no VIBLIVION_USER_DIR, working folder release/, no system folder
picker) and drives the launcher through VIBLIVION_LAUNCHER_CONTROL. Prints one JSON object of results, which
add-install-wizard.chk checks. Shots go to build/macos/review/add-install-wizard/.
  python3 toolchain/tools/checks/install_wizard.py [--keep]"""
import argparse, json, os, re, shutil, signal, struct, subprocess, sys, tempfile, time, zlib

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
BUILD = os.path.join(ROOT, 'build', 'macos')
REVIEW = os.path.join(BUILD, 'review', 'add-install-wizard')
sys.path.insert(0, os.path.join(ROOT, 'toolchain', 'tools', 'vibctl'))
import vibctl  # noqa: E402  (user_base, personal_dir, find_save)


def bmp2png(bmp, png, scale=2):
    """A 32-bit BMP (SDL_SaveBMP) as a PNG, downscaled by an integer factor (sips cannot read SDL's v4 BMPs)."""
    d = open(bmp, 'rb').read()
    off = struct.unpack_from('<I', d, 10)[0]
    w, h = struct.unpack_from('<ii', d, 18)
    flip = h > 0
    h = abs(h)
    rows = []
    for y in range(0, h, scale):
        base = off + ((h - 1 - y) if flip else y) * w * 4
        line = bytearray()
        for x in range(0, w, scale):
            line += bytes((d[base + x * 4 + 2], d[base + x * 4 + 1], d[base + x * 4]))
        rows.append(b'\x00' + bytes(line))
    W, H = (w + scale - 1) // scale, (h + scale - 1) // scale

    def chunk(t, data):
        return struct.pack('>I', len(data)) + t + data + struct.pack('>I', zlib.crc32(t + data) & 0xffffffff)
    open(png, 'wb').write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', W, H, 8, 2, 0, 0, 0)) +
                          chunk(b'IDAT', zlib.compress(b''.join(rows), 6)) + chunk(b'IEND', b''))


def game_source():
    d = os.environ.get('OBLIVION_DIR', '')
    if not d:
        for line in open(os.path.join(BUILD, 'CMakeCache.txt'), errors='replace'):
            if line.startswith('VIBLIVION_GAME_DIR:'):
                d = line.split('=', 1)[1].strip()
    if not d or not os.path.exists(os.path.join(d, 'Data', 'Oblivion.esm')):
        sys.exit('install_wizard: no game folder (set OBLIVION_DIR)')
    return d


def set_ini(text, section, key, value):
    m = re.search(r'(?im)^\[%s\]\s*$' % re.escape(section), text)
    if not m:
        return text + '\n[%s]\n%s=%s\n' % (section, key, value)
    nxt = re.search(r'(?m)^\[', text[m.end():])
    end = m.end() + (nxt.start() if nxt else len(text) - m.end())
    seg = text[m.end():end]
    r = re.compile(r'(?im)^%s=.*$' % re.escape(key))
    seg = r.sub('%s=%s' % (key, value), seg, count=1) if r.search(seg) else '\n%s=%s' % (key, value) + seg
    return text[:m.end()] + seg + text[end:]


class Machine:
    def __init__(self, work):
        self.w = work
        self.home = os.path.join(work, 'home')
        self.release = os.path.join(work, 'release')
        self.ctl = os.path.join(work, 'ctl')
        self.lib2 = os.path.join(work, 'lib2')
        self.game = os.path.join(self.lib2, 'steamapps', 'common', 'Oblivion GOTY')
        self.gog = os.path.join(self.home, 'Library', 'Application Support', 'CrossOver', 'Bottles', 'Games',
                                'drive_c', 'GOG Games', 'Oblivion')
        self.launcher = os.path.join(self.home, 'Library', 'Application Support', 'Project Septim')
        self.proc = None

    def build(self, src):
        steam = os.path.join(self.home, 'Library', 'Application Support', 'Steam', 'steamapps')
        os.makedirs(steam)
        with open(os.path.join(steam, 'libraryfolders.vdf'), 'w') as f:
            f.write('"libraryfolders"\n{\n\t"0"\n\t{\n\t\t"path"\t\t"%s"\n\t}\n\t"1"\n\t{\n\t\t"path"\t\t"%s"\n\t}\n}\n'
                    % (os.path.dirname(steam), self.lib2))
        os.makedirs(os.path.join(self.lib2, 'steamapps', 'common'))
        with open(os.path.join(self.lib2, 'steamapps', 'appmanifest_22330.acf'), 'w') as f:
            f.write('"AppState"\n{\n\t"appid"\t\t"22330"\n\t"installdir"\t\t"Oblivion GOTY"\n}\n')
        subprocess.run(['cp', '-c', '-R', src, self.game], check=True)   # APFS clone: no copy of the data
        shutil.rmtree(os.path.join(self.game, 'Data', 'LUTs'), ignore_errors=True)   # only the release ships LUTs
        for n in os.listdir(self.game):   # nothing the user's runs left behind in the game folder
            if n in ('My Games', 'Local', 'RHI.log', 'obse.log', 'Harness.log', 'vibctl.port'):
                p = os.path.join(self.game, n)
                shutil.rmtree(p) if os.path.isdir(p) else os.remove(p)
        os.makedirs(os.path.join(self.gog, 'Data'))
        open(os.path.join(self.gog, 'Data', 'Oblivion.esm'), 'w').close()
        os.makedirs(os.path.join(self.w, 'empty'))
        os.makedirs(os.path.join(self.w, 'Oblivion Remastered', 'OblivionRemastered'))
        os.makedirs(os.path.join(self.w, 'plain', 'Data'))
        open(os.path.join(self.w, 'plain', 'Data', 'Oblivion.esm'), 'w').close()
        # Default's user folder on macOS is now the game folder: a save of the user's and a muted ini
        personal = os.path.join(self.game, 'My Games', 'Oblivion')
        os.makedirs(os.path.join(personal, 'Saves'))
        save = vibctl.find_save(os.path.join(vibctl.personal_dir(vibctl.user_base(BUILD)), 'Saves'), 'Save 9')
        for ext in ('.ess', '.obse'):
            p = os.path.splitext(save)[0] + ext
            if os.path.exists(p):
                shutil.copy2(p, os.path.join(personal, 'Saves'))
        ini = open(os.path.join(self.game, 'Oblivion_default.ini'), encoding='latin-1').read()
        for sec, k, v in [('Audio', 'bSoundEnabled', '0'), ('Audio', 'bMusicEnabled', '0'),
                          ('General', 'SIntroSequence', ''), ('General', 'bAlwaysActive', '1'),
                          ('Display', 'bFull Screen', '0'), ('Display', 'iSize W', '1280'),
                          ('Display', 'iSize H', '720'), ('Display', 'sColorLUT', 'LUTs\\Cyrodiil.png'),
                          ('Display', 'iFPSClamp', '60'),
                          ('General', 'sHarnessLoadSave', os.path.splitext(os.path.basename(save))[0]),
                          ('General', 'fHarnessLoadDelay', '0'), ('General', 'fHarnessMaxRunTime', '300')]:
            ini = set_ini(ini, sec, k, v)
        open(os.path.join(personal, 'Oblivion.ini'), 'w', encoding='latin-1').write(ini)
        # the release folder
        os.makedirs(os.path.join(self.release, 'Data'))
        shutil.copy2(os.path.join(BUILD, 'Oblivion'), os.path.join(self.release, 'Oblivion64'))
        for n in os.listdir(BUILD):
            if n.endswith('.dylib'):   # libshaderc, ffmpeg
                shutil.copy2(os.path.join(BUILD, n), self.release, follow_symlinks=True)
        shutil.copytree(os.path.join(ROOT, 'toolchain', 'luts'), os.path.join(self.release, 'Data', 'LUTs'))
        os.makedirs(self.ctl)

    # ---- the launcher through its control files
    def start(self):
        for f in ('launcher-state.json', 'launcher-commands.txt'):
            p = os.path.join(self.ctl, f)
            if os.path.exists(p):
                os.remove(p)
        env = {k: v for k, v in os.environ.items() if not k.startswith(('VIBLIVION_', 'TES4_'))}
        env.update(HOME=self.home, VIBLIVION_BACKGROUND='1', VIBLIVION_LAUNCHER_CONTROL=self.ctl,
                   VIBLIVION_NO_FOLDER_PICKER='1')
        self.log = open(os.path.join(self.ctl, 'stderr.log'), 'a')
        self.proc = subprocess.Popen([os.path.join(self.release, 'Oblivion64')], cwd=self.release, env=env,
                                     stdout=self.log, stderr=subprocess.STDOUT, start_new_session=True)
        return self.wait_state(0)

    def state(self):
        try:
            return json.load(open(os.path.join(self.ctl, 'launcher-state.json')))
        except (OSError, ValueError):
            return None

    def wait_state(self, newer, timeout=40):
        p = os.path.join(self.ctl, 'launcher-state.json')
        end = time.time() + timeout
        while time.time() < end:
            if os.path.exists(p) and os.path.getmtime(p) > newer:
                st = self.state()
                if st:
                    return st
            time.sleep(0.2)
        raise SystemExit('install_wizard: the launcher did not answer')

    def cmd(self, *lines):
        for line in lines:
            p = os.path.join(self.ctl, 'launcher-state.json')
            t = os.path.getmtime(p) if os.path.exists(p) else 0
            with open(os.path.join(self.ctl, 'launcher-commands.txt'), 'a') as f:
                f.write(line + '\n')
            time.sleep(0.5)
            self.wait_state(t)
        time.sleep(0.4)
        return self.rows()

    def rows(self):
        st = self.state() or {'rows': []}
        return {r['id']: r for r in st['rows']}

    def shot(self, name):
        os.makedirs(REVIEW, exist_ok=True)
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
        self.proc = None

    def ini(self):
        k = {}
        for line in open(os.path.join(self.launcher, 'launcher.ini')):
            if '=' in line:
                a, b = line.split('=', 1)
                k[a.strip()] = b.strip()
        return k


def installs(rows):
    return [(rows[k]['label'], rows[k]['value']) for k in sorted(r for r in rows if r.startswith('install:'))]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--keep', action='store_true', help='keep the temporary folder')
    a = ap.parse_args()
    work = os.path.realpath(tempfile.mkdtemp(prefix='septim-wizard-'))   # the system volume: the clone is free
    m = Machine(work)
    r = {}
    try:
        m.build(game_source())
        # 1. first start: the wizard lists both installs, the Steam one first
        m.start()
        rows = m.rows()
        found = installs(rows)
        r['first_installs'] = len(found)
        r['first_steam'] = any(s == 'Steam' and p == m.game for s, p in found)
        r['first_crossover'] = any(s == 'CrossOver (Games)' and p == m.gog for s, p in found)
        r['first_no_tabs'] = 'tab:Play' not in rows
        r['first_focus'] = next((k for k, v in rows.items() if v.get('focused')), '')
        m.shot('wizard-installs')
        # 2. the folder page: empty, Remastered and a Data folder
        m.cmd('click setup-other')
        Type = lambda path: m.cmd('click folder-path', 'key selectall', 'type ' + path, 'key enter')
        Type(os.path.join(work, 'empty'))
        r['msg_empty'] = m.rows().get('setup-message', {}).get('value', '')
        Type(os.path.join(work, 'Oblivion Remastered'))
        r['msg_remastered'] = m.rows().get('setup-message', {}).get('value', '')
        m.shot('wizard-folder')
        rows = Type(os.path.join(work, 'plain', 'Data'))
        r['data_parent_tabs'] = 'tab:Play' in rows
        r['data_parent_folder'] = m.ini().get('sGameFolder', '') == os.path.join(work, 'plain')
        r['setup_done'] = m.ini().get('bSetupDone', '')
        # 3. About -> Game folder… -> the own folder browser to the Steam install
        m.cmd('click tab:About', 'click about-game-folder')
        r['about_reopens'] = 'install:0' in m.rows()
        m.cmd('click setup-other')
        m.cmd('click folder-path', 'key selectall', 'type ' + work, 'click folder-own-browser')
        r['browser_at'] = m.rows().get('browse-folder', {}).get('value', '')
        m.shot('wizard-browser')
        for step in ('lib2', 'steamapps', 'common', 'Oblivion GOTY'):
            m.cmd('click browse:' + step)
        r['browser_walked'] = m.rows().get('browse-folder', {}).get('value', '')
        rows = m.cmd('click browse-use')
        r['browser_tabs'] = 'tab:Play' in rows
        r['browser_folder'] = m.ini().get('sGameFolder', '') == m.game
        # Default's saves come from the game folder
        rows = m.cmd('click tab:Profiles')
        r['default_saves'] = rows.get('profile:Default', {}).get('value', '')
        m.shot('launcher-after-wizard')
        for t in ('Play', 'Expansions', 'Mods', 'About'):   # every button drawn once, for the label check below
            m.cmd('click tab:' + t)
        m.cmd('click tab:Profiles', 'click profile-rename')
        m.shot('rename-field')
        m.cmd('key escape')
        m.stop()
        # 4. the next start skips the wizard
        rows = {x['id']: x for x in m.start()['rows']}
        time.sleep(1)
        rows = m.rows()
        r['second_tabs'] = 'tab:Play' in rows and 'install:0' not in rows
        r['second_focus'] = next((k for k, v in rows.items() if v.get('focused')), '')
        # 5. Play from outside the game folder: main menu, the LUT beside the binary, nothing written beside it
        personal = os.path.join(m.game, 'My Games', 'Oblivion')
        port_file = os.path.join(personal, 'vibctl.port')
        with open(os.path.join(m.ctl, 'launcher-commands.txt'), 'a') as f:
            f.write('play\n')
        end = time.time() + 120
        while time.time() < end and not os.path.exists(port_file):
            time.sleep(1)
        port = json.load(open(port_file))['port'] if os.path.exists(port_file) else 0
        r['game_port'] = bool(port)
        V = [sys.executable, '-I', os.path.join(ROOT, 'toolchain', 'tools', 'vibctl', 'vibctl.py'), '--port',
             str(port), '--json']
        lut = ''
        # the save loads (harness): the game runs from outside its folder, into the world, where the LUT loads
        r['in_world'] = False
        end = time.time() + 150
        while port and time.time() < end and not r['in_world']:
            try:
                st = subprocess.run(V[:-1] + ['state'], capture_output=True, text=True, timeout=20).stdout
                r['in_world'] = bool(st) and not st.startswith(('not in the world', 'vibctl'))
            except subprocess.TimeoutExpired:
                pass
            time.sleep(1)
        if port:
            time.sleep(2)
            subprocess.run(V + ['quit'], capture_output=True, timeout=20)
        for line in open(os.path.join(m.game, 'RHI.log'), errors='replace') if os.path.exists(
                os.path.join(m.game, 'RHI.log')) else []:
            if 'Color grading: LUT' in line:
                lut = line.strip()
        r['lut'] = lut
        r['lut_beside'] = 'loaded from beside the binary' in lut
        for _ in range(30):
            if m.proc.poll() is not None:
                break
            time.sleep(1)
        m.stop()
        r['nothing_beside'] = not any(os.path.exists(os.path.join(m.release, n)) for n in ('My Games', 'Local'))
        r['plugins_in_game'] = os.path.exists(os.path.join(m.game, 'Local', 'Oblivion', 'Plugins.txt'))
        # 6. the game folder moved: the wizard opens and names it
        os.rename(m.game, m.game + ' moved')
        m.start()
        time.sleep(1)
        rows = m.rows()
        r['gone_wizard'] = 'tab:Play' not in rows
        r['gone_named'] = rows.get('setup-gone', {}).get('value', '') == m.game
        r['gone_installs'] = len(installs(rows))
        m.shot('wizard-gone')
        m.stop()
        os.rename(m.game + ' moved', m.game)
        # every button label fits its button (GoldButton logs the ones it had to draw smaller)
        too_wide = [l.strip() for l in open(os.path.join(m.ctl, 'stderr.log'), errors='replace')
                    if 'launcher: label of' in l]
        r['labels_too_wide'] = len(too_wide)
        r['labels_too_wide_list'] = sorted(set(too_wide))[:10]
    finally:
        m.stop()
        if a.keep:
            r['work'] = work
        else:
            shutil.rmtree(work, ignore_errors=True)
    print(json.dumps(r))


if __name__ == '__main__':
    main()
