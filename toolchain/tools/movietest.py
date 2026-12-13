# Builds movietest.cpp against toolchain/ffmpeg and runs it on every .bik in a folder. Not shipped.
#   python -I toolchain/tools/movietest.py <Data\Video folder> <out dir>
import glob, json, os, shutil, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
FFMPEG = os.path.join(ROOT, 'toolchain', 'ffmpeg')
OUT = os.path.join(ROOT, 'build', 'x64', 'movietest')


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__ or 'usage: movietest.py <video folder> <out dir>')
    video, dest = sys.argv[1], sys.argv[2]
    env = json.load(open(os.path.join(ROOT, 'build', 'x64', 'env.json')))
    cl = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64', 'cl.exe')
    os.makedirs(OUT, exist_ok=True)
    os.makedirs(dest, exist_ok=True)
    exe = os.path.join(OUT, 'movietest.exe')
    cmd = [cl, '/nologo', '/O2', '/MT', '/EHsc', '/std:c++17', '/I' + os.path.join(ROOT, 'src'),
           '/I' + os.path.join(FFMPEG, 'include'), '/Fo' + OUT + os.sep, '/Fe' + exe,
           os.path.join(HERE, 'movietest.cpp'), os.path.join(ROOT, 'src', 'Port', 'MovieDecoder.cpp'),
           '/link'] + [os.path.join(FFMPEG, 'lib', l + '.lib') for l in ('avformat', 'avcodec', 'avutil', 'swscale')]
    p = subprocess.run(cmd, env=env, capture_output=True, text=True, errors='replace')
    if p.returncode:
        sys.exit(p.stdout[-3000:] + p.stderr[-2000:])
    for dll in glob.glob(os.path.join(FFMPEG, 'bin', '*.dll')):
        shutil.copy2(dll, OUT)
    movies = sorted(glob.glob(os.path.join(video, '*.bik')))
    sys.exit(subprocess.run([exe, dest] + movies).returncode)


if __name__ == '__main__':
    main()
