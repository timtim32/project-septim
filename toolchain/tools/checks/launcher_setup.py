#!/usr/bin/env python3
"""A fresh launcher folder for add-launcher.chk: Mods/ with the test mod as a folder, a zip and an OMOD
(make_test_mod.py), and a launcher.ini with the setup done. Prints {"dir": PATH}.
  python3 toolchain/tools/checks/launcher_setup.py"""
import json, os, shutil, subprocess, sys, tempfile

here = os.path.dirname(os.path.abspath(__file__))
out = tempfile.mkdtemp(prefix='septim-launcher-')
mods = os.path.join(out, 'Mods')
os.makedirs(mods)
made = json.loads(subprocess.run([sys.executable, os.path.join(here, 'make_test_mod.py'), os.path.join(out, 'made')],
                                 capture_output=True, text=True, check=True).stdout)
shutil.copytree(made['folder'], os.path.join(mods, 'SeptimTestMod'))
shutil.copy2(made['zip'], mods)
shutil.copy2(made['omod'], mods)
# setup done, so the launcher opens on its tabs and not on the setup wizard (add-install-wizard); the game folder is
# the run's working folder
with open(os.path.join(out, 'launcher.ini'), 'w') as f:
    f.write('[Launcher]\nbSetupDone=1\n')
print(json.dumps({'dir': out}))
