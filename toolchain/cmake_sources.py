# Writes the CMake source lists from the .vcproj files (the same ones build_x64.py reads), so the vcprojs stay the
# one list of units. Run by CMakeLists.txt at configure time: python3 cmake_sources.py <out.cmake>
# Paths are resolved case-insensitively (the solutions name some folders in lower case).
import os, re, sys
import xml.etree.ElementTree as ET

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOLUTIONS = (('Havok.sln', 'Release|Win32'), ('Oblivion.sln', 'Release GOG|Win32'))
# Windows-only defines from the vcprojs; Win32Compat.h stands in for what they select.
WIN_ONLY = {'WIN32', '_WINDOWS', '_WIN32', 'WINDOWS'}

def resolve(path):
    """On-disk spelling of a path that exists under some case."""
    path = os.path.normpath(path.replace(chr(92), '/'))
    if os.path.exists(path):
        return path
    head, tail = os.path.split(path)
    if head and head != path:
        head = resolve(head)
    cand = os.path.join(head, tail)
    if os.path.exists(cand) or not os.path.isdir(head):
        return cand
    names = {n.lower(): n for n in os.listdir(head)}
    return os.path.join(head, names.get(tail.lower(), tail))


def truthy(v):
    return v is not None and v.lower() in ('true', '1')


def defines(t):
    return [d for d in filter(None, (t.get('PreprocessorDefinitions') or '').split(';')) if d not in WIN_ONLY]


def cmake_list(items):
    return '\n    '.join('"%s"' % i.replace('\\', '/') for i in items)


def main(out):
    lines = []
    names = []
    for sln, cfgname in SOLUTIONS:
        text = open(os.path.join(ROOT, sln), encoding='utf-8-sig').read()
        for name, rel in re.findall(r'Project\("[^"]*"\) = "([^"]+)", "([^"]+\.vcproj)"', text):
            vcproj = resolve(os.path.join(ROOT, rel))
            root = ET.parse(vcproj).getroot()
            cfg = next(c for c in root.iter('Configuration') if c.get('Name') == cfgname)
            tool = next(t for t in cfg.iter('Tool') if t.get('Name') == 'VCCLCompilerTool')
            pdir = os.path.dirname(vcproj)
            inc = [resolve(os.path.join(pdir, i))
                   for i in filter(None, (tool.get('AdditionalIncludeDirectories') or '').split(';'))
                   if 'dxsdk' not in i.lower()]
            base = defines(tool)
            eh = tool.get('ExceptionHandling', '1') in ('1', 'TRUE', 'true', '2')
            rtti = tool.get('RuntimeTypeInfo', 'true').lower() not in ('false', '0')
            srcs, props, csrcs, stds = [], [], [], []
            for fe in root.iter('File'):
                rel_src = fe.get('RelativePath')
                if not rel_src.lower().endswith(('.cpp', '.c')):
                    continue
                excluded, extra, as_c, std = False, [], tool.get('CompileAs') == '1', None
                for fc in fe.iter('FileConfiguration'):
                    if fc.get('Name') == cfgname:
                        excluded = truthy(fc.get('ExcludedFromBuild'))
                        for t in fc.iter('Tool'):
                            if t.get('Name') != 'VCCLCompilerTool':
                                continue
                            if t.get('PreprocessorDefinitions'):
                                extra = [d for d in defines(t) if d not in base]
                            if t.get('CompileAs'):
                                as_c = t.get('CompileAs') == '1'
                            m = re.search(r'/std:(c\+\+\w+)', t.get('AdditionalOptions') or '')
                            if m:
                                std = m.group(1)   # the OBSE units: c++20
                if excluded:
                    continue
                src = resolve(os.path.join(pdir, rel_src))
                srcs.append(src)
                if as_c and not src.lower().endswith('.c'):
                    csrcs.append(src)   # C under a .cpp name (zlib)
                if extra:
                    props.append((src, extra))
                if std:
                    stds.append((src, std))
            names.append(name)
            lines.append('set(%s_SOURCES\n    %s)' % (name, cmake_list(srcs)))
            lines.append('set(%s_C_SOURCES\n    %s)' % (name, cmake_list(csrcs)))
            lines.append('set(%s_INCLUDES\n    %s)' % (name, cmake_list(inc)))
            lines.append('set(%s_DEFINES %s)' % (name, ' '.join(base)))
            lines.append('set(%s_EH %d)\nset(%s_RTTI %d)' % (name, eh, name, rtti))
            for src, extra in props:
                lines.append('set_property(SOURCE "%s" APPEND PROPERTY COMPILE_DEFINITIONS %s)'
                             % (src.replace('\\', '/'), ' '.join(extra)))
            for src, std in stds:   # after the target's own -std, so it wins; GNU mode: libstdc++ takes __int128 as integral
                lines.append('set_property(SOURCE "%s" APPEND PROPERTY COMPILE_OPTIONS "$<IF:$<BOOL:${WIN32}>,/std:%s,-std=gnu%s>")'
                             % (src.replace('\\', '/'), std, std[1:]))
    lines.insert(0, 'set(VIBLIVION_PROJECTS %s)' % ' '.join(names))
    new = '\n'.join(lines) + '\n'
    if not os.path.exists(out) or open(out).read() != new:
        open(out, 'w').write(new)


if __name__ == '__main__':
    main(sys.argv[1])
