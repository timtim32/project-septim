"""Run after python -I toolchain/build_x64.py --link on Windows x64.

python -I toolchain/tests/biped_attachments/run.py --game GAME --save SAVE.ess --work NEW_DIRECTORY
"""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
TC = HERE.parents[1]
sys.path[:0] = [str(TC), str(TC / "tools")]
import build_x64
import harness


def build_test(work):
    # Compile only a test copy of the frame harness. Link the actual release objects.
    env = build_x64.load_env()
    env.update(TEMP=str(work), TMP=str(work))
    compiler = Path(env["VCToolsInstallDir"]) / "bin/Hostx64/x64"
    inputs = (Path(build_x64.OUT) / "link.rsp").read_text().splitlines()
    unit, = build_x64.collect({"Oblivion"}, "FpsUnlock.cpp")
    original = Path(unit.src)
    source = original.read_text(encoding="utf-8-sig")
    for anchor, prefix in [
        ("void FpsUnlock::HarnessTick()", '#include "check_attachments.inl"\n'),
        ("            if (s_pLoopScript)\n", "            CheckBipedAttachments();\n"),
    ]:
        if source.count(anchor) != 1:
            raise RuntimeError(f"Frame harness changed at {anchor}")
        source = source.replace(anchor, prefix + anchor)
    inputs[inputs.index(f'"{unit.obj}"')] = '"FpsUnlock.obj"'
    unit.includes += [str(original.parent), str(HERE)]
    unit.src = str(work / original.name)
    unit.obj = str(work / "FpsUnlock.obj")
    unit.dep = str(work / "FpsUnlock.json")
    Path(unit.src).write_text(source, encoding="utf8")
    subprocess.run(unit.args(str(compiler / "cl.exe")), cwd=work, env=env, check=True)
    (work / "link.rsp").write_text("\n".join(inputs))
    delay = ["SDL2.dll", "OpenAL32.dll", "winmm.dll", "version.dll", "wsock32.dll"]
    delay += [dll.name for dll in (TC / "ffmpeg/bin").glob("*.dll")]
    subprocess.run([compiler / "link.exe", "/nologo", "/machine:x64", "/subsystem:windows",
                    "/opt:ref", "/opt:icf", "/out:Oblivion.exe", "@link.rsp",
                    *[f"/delayload:{dll}" for dll in delay]], cwd=work, env=env, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ("game", "save", "work"):
        parser.add_argument("--" + arg, required=True, type=Path)
    args = parser.parse_args()
    game, work = args.game.resolve(), args.work.resolve()
    if work.is_relative_to(game):
        parser.error("Use a new directory outside the game installation")
    work.mkdir(parents=True, exist_ok=False)
    build_test(work)
    harness.junction(str(work / "Data"), str(game / "Data"))
    (work / "Saves").mkdir()
    shutil.copy2(args.save, work / "Saves/Fixture.ess")
    cosave = args.save.with_suffix(".obse")
    if cosave.is_file():
        shutil.copy2(cosave, work / "Saves/Fixture.obse")
    for name in ("BlendSettings.ini", "DLCList.txt", "Oblivion_default.ini", "Plugins.txt"):
        if (game / name).is_file():
            shutil.copy2(game / name, work / name)
    for name in ("glyphs", "VkShaders", "viblivion"):
        for root in (game, Path(build_x64.OUT)):
            if (root / name).is_dir():
                shutil.copytree(root / name, work / name, dirs_exist_ok=True)
    for name in ("native-mods", "mod-catalog"):
        if (game / name).is_dir():
            shutil.copytree(game / name, work / name)
    for dll in (TC / "ffmpeg/bin").glob("*.dll"):
        shutil.copy2(dll, work / "viblivion")
    ini = game / "Oblivion.ini"
    shutil.copy2(ini if ini.exists() else game / "Oblivion_default.ini", work / "Oblivion.base.ini")
    harness.write_ini(str(work), "Fixture", 12, 0, "960x540", [
        "General:sLocalSavePath=Saves\\", "General:sHarnessConsole=", "General:sHarnessShots=",
        "General:sHarnessTour=", "General:sHarnessPadScript=", "General:bHarnessPadTest=0",
        "General:iHarnessCellTest=0", "General:bSaveOnTravel=0"])
    env = dict(os.environ, VIBLIVION_ALLOW_MULTI="1", VIBLIVION_USER_DIR=str(work))
    subprocess.run([work / "Oblivion.exe"], cwd=work, env=env, check=True, timeout=180)
    log = (work / "Harness.log").read_text(errors="replace")
    print(log)
    if "PASS: biped attachments" not in log or "quit" not in log:
        sys.exit("Attachment regression did not finish")


if __name__ == "__main__":
    main()
