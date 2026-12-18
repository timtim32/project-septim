"""Lint the lines a branch changes, so older code need not be clean.

Port C/C++ (folders whose .clang-format does not turn formatting off) gets
clang-format and clang-tidy. Every file gets the old TES4_ gate names and
whitespace errors; src/Coop/core gets a check that it includes no engine
header; Python files get a syntax check; C/C++ files get their
string literals checked against MSVC's 16380-character limit.

    python -I toolchain/tools/lint.py [--base origin/main] [--fix]

The base is the merge base with --base; uncommitted changes count. On
Windows the tools come from VS 2022 and the compile commands from
build_x64.py; elsewhere pass --compdb, a CMake build folder configured with
-DCMAKE_EXPORT_COMPILE_COMMANDS=ON.
"""
import argparse
import difflib
import json
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(
    os.path.abspath(__file__))))
CPP = ('.c', '.cpp', '.h', '.hpp', '.inl')
SOURCES = ('.c', '.cpp')
VS_LLVM = (r'C:\Program Files\Microsoft Visual Studio\2022\Community'
           r'\VC\Tools\Llvm\x64\bin')
GHA = os.environ.get('GITHUB_ACTIONS') == 'true'

# TES4_ID is the game's record type, not a gate.
OLD_GATE = re.compile(r'\bTES4_(?!ID\b)[A-Z0-9_]+')
OLD_DEFINE = re.compile(r'(?:^|[\s\'"])[-/]DTES4_[A-Z0-9_]+')
HUNK = re.compile(r'@@ -\S+ \+(\d+)(?:,(\d+))? @@')
CHECK_LINE = re.compile(r'^(.+?):(\d+): (.+)$')
TIDY_LINE = re.compile(
    r'^(.*?):(\d+):\d+: (warning|error): (.*?) \[([\w.,-]+)\]$')

problems = []


def report(path, line, msg):
    problems.append((path, line, msg))
    if GHA:
        msg = msg.replace('%', '%25').replace('\r', '').replace('\n', '%0A')
        print('::error file=%s,line=%d::%s' % (path, line, msg))
    else:
        print('%s:%d: %s' % (path, line, msg))


def run(args, **kw):
    return subprocess.run(args, capture_output=True, text=True,
                          encoding='utf-8', errors='replace', **kw).stdout


def git(*args):
    return run(['git', '-C', ROOT] + list(args), check=True)


def read(path):
    with open(os.path.join(ROOT, path), 'rb') as f:
        return f.read().decode('utf-8', 'replace')


def find_tool(name, given):
    if given:
        return given
    for candidate in (name, name + '-18'):
        found = shutil.which(candidate)
        if found:
            return found
    found = os.path.join(VS_LLVM, name + '.exe')
    return found if os.path.exists(found) else None


def changed_lines(base):
    """Map each changed file to its (first, last) added line ranges."""
    ranges = {}
    path = None
    diff = git('diff', '-U0', '--no-color', '--no-ext-diff',
               '--diff-filter=ACMR', base)
    for line in diff.splitlines():
        if line.startswith('+++ '):
            path = line[6:] if line.startswith('+++ b/') else None
        elif line.startswith('@@') and path:
            m = HUNK.match(line)
            first, count = int(m.group(1)), int(m.group(2) or 1)
            if count:
                ranges.setdefault(path, []).append(
                    (first, first + count - 1))
    for path in git('ls-files', '--others',
                    '--exclude-standard').splitlines():
        ranges[path] = [(1, read(path).count('\n') + 1)]
    return ranges


def ignored_files():
    path = os.path.join(ROOT, '.clang-format-ignore')
    if not os.path.exists(path):
        return set()
    with open(path, encoding='utf-8') as f:
        return {s for s in (line.strip() for line in f)
                if s and not s.startswith('#')}


def is_port(path, ignored):
    """True for C/C++ that the nearest .clang-format formats."""
    if not path.endswith(CPP) or path in ignored:
        return False
    folder = os.path.dirname(path)
    while True:
        cfg = os.path.join(ROOT, folder, '.clang-format')
        if os.path.exists(cfg):
            with open(cfg, encoding='utf-8') as f:
                return not re.search(r'^DisableFormat:\s*true', f.read(),
                                     re.M)
        if not folder:
            return False
        folder = os.path.dirname(folder)


def code_only(line):
    return re.sub(r'"(?:\\.|[^"\\])*"', '""', line).split('//')[0]


def check_gates(ranges):
    for path, spans in ranges.items():
        lines = read(path).splitlines()
        for first, last in spans:
            for n in range(first, min(last, len(lines)) + 1):
                line = lines[n - 1]
                if (OLD_DEFINE.search(line) or path.endswith(CPP)
                        and OLD_GATE.search(code_only(line))):
                    report(path, n, 'TES4_ gates are now VIBLIVION, '
                           'VIBLIVION_OBSE and VIBLIVION_SDL')


# The co-op core links into the unit tests without the game (openspec: coop-transport, design D1).
COOP_CORE = 'src/Coop/core/'
ENGINE_INCLUDE = re.compile(r'#\s*include\s*[<"](?:\.\./)*(?:Oblivion|TESShared|Gamebryo2\.0|BSShader|BSShared|BSHavok|'
                            r'Havok|SpeedTree|RHI|Port|DevTools|OBSE|Launcher)/')


def check_coop_core(ranges):
    for path, spans in ranges.items():
        if not (path.startswith(COOP_CORE) and path.endswith(CPP)):
            continue
        lines = read(path).splitlines()
        for first, last in spans:
            for n in range(first, min(last, len(lines)) + 1):
                if ENGINE_INCLUDE.search(lines[n - 1]):
                    report(path, n, 'src/Coop/core must not include engine headers '
                           '(put engine code in src/Coop/engine)')


def check_whitespace(base):
    out = run(['git', '-C', ROOT, 'diff', '--check', '--no-color', base,
               '--', '.', ':(exclude)*.md'])
    for line in out.splitlines():
        m = CHECK_LINE.match(line)
        if m:
            report(m.group(1), int(m.group(2)), m.group(3))


def string_literals(src):
    """Yield (first line, last line, length) of each C/C++ string literal
    piece; adjacent pieces are separate. The length is the source text
    between the quotes (escapes uncounted, so it errs long)."""
    i, n, line = 0, len(src), 1
    while i < n:
        c = src[i]
        if c == '\n':
            line += 1
            i += 1
        elif src.startswith('//', i):
            i = src.find('\n', i)
            i = n if i < 0 else i
        elif src.startswith('/*', i):
            end = src.find('*/', i + 2)
            end = n if end < 0 else end + 2
            line += src.count('\n', i, end)
            i = end
        elif c == "'" and not (i and (src[i - 1].isalnum())):
            m = re.compile(r"'(?:\\.|[^'\\\n])*'").match(src, i)
            i = m.end() if m else i + 1
        elif c == '"' or (c == 'R' and src.startswith('R"', i)):
            raw = re.compile(r'R"([^()\\\s]{0,16})\(').match(src, i)
            if raw:
                close = ')' + raw.group(1) + '"'
                end = src.find(close, raw.end())
                end = n if end < 0 else end
                text, i = src[raw.end():end], end + len(close)
            else:
                m = re.compile(r'"(?:\\.|[^"\\\n])*"?').match(src, i)
                text, i = m.group(0)[1:-1], m.end()
            yield line, line + text.count('\n'), len(text.encode())
            line += text.count('\n')
        else:
            i += 1


def check_literals(ranges):
    """MSVC rejects one string literal over 16380 single-byte characters
    (C2026), which clang and GCC accept: split long ones into adjacent
    literals."""
    for path, spans in ranges.items():
        if not path.endswith(CPP):
            continue
        for first, last, size in string_literals(read(path)):
            if size > 16380 and any(a <= last and first <= b
                                    for a, b in spans):
                report(path, first, 'string literal of %d characters: '
                       'MSVC allows 16380 (C2026); split it into adjacent '
                       'literals' % size)


def check_python(ranges):
    for path in ranges:
        if path.endswith('.py'):
            try:
                compile(read(path), path, 'exec')
            except SyntaxError as e:
                report(path, e.lineno or 1, 'syntax error: %s' % e.msg)


def check_format(port, tool, fix):
    for path, spans in sorted(port.items()):
        src = read(path)
        args = [tool, '--style=file',
                '--assume-filename=' + os.path.join(ROOT, path)]
        args += ['--lines=%d:%d' % span for span in spans]
        out = subprocess.run(args, input=src.encode('utf-8'),
                             capture_output=True, check=True)
        formatted = out.stdout.decode('utf-8')
        if formatted == src:
            continue
        if fix:
            with open(os.path.join(ROOT, path), 'wb') as f:
                f.write(formatted.encode('utf-8'))
            print('formatted %s' % path)
            continue
        old, new = src.splitlines(), formatted.splitlines()
        matcher = difflib.SequenceMatcher(None, old, new, autojunk=False)
        for tag, i1, _, j1, j2 in matcher.get_opcodes():
            if tag != 'equal':
                want = '\n'.join(new[j1:j2]) or '(delete these lines)'
                report(path, i1 + 1, 'clang-format wants:\n' + want)


def windows_compdb(ignored):
    """Write compile commands for the port's units from build_x64.py."""
    sys.path.insert(0, os.path.join(ROOT, 'toolchain'))
    import build_x64
    db = []
    for u in build_x64.collect(set(), ''):
        rel = os.path.relpath(u.src, ROOT).replace('\\', '/')
        if is_port(rel, ignored):
            args = (['cl.exe', '/nologo', '/c'] + u.flags
                    + ['/D' + d for d in build_x64.EXTRA_DEFINES]
                    + ['/I' + i for i in u.includes] + [u.src])
            db.append({'directory': u.pdir, 'file': u.src,
                       'arguments': args})
    out = os.path.join(ROOT, 'build', 'x64', 'lint')
    os.makedirs(out, exist_ok=True)
    with open(os.path.join(out, 'compile_commands.json'), 'w') as f:
        json.dump(db, f, indent=0)
    return out, dict(build_x64.load_env())


def tidy_units(port, compdb):
    """Sources to run clang-tidy on; a header goes through its .cpp."""
    with open(os.path.join(compdb, 'compile_commands.json')) as f:
        entries = json.load(f)
    units = {}
    for e in entries:
        full = os.path.join(e['directory'], e['file'])
        units[os.path.normcase(os.path.relpath(full, ROOT))] = e['file']
    todo = set()
    for path in port:
        stem, ext = os.path.splitext(os.path.normcase(os.path.normpath(path)))
        exts = [ext] if path.endswith(SOURCES) else SOURCES
        src = next((units[stem + e] for e in exts if stem + e in units),
                   None)
        if src:
            todo.add(src)
        else:
            print('clang-tidy: %s is not built here, skipped' % path)
    return sorted(todo)


def line_filter(port):
    # clang-tidy matches the end of a file's name as the unit spells it
    # (src\RHI/Vulkan/X.h), so give every suffix, longest first.
    entries = []
    for path, spans in port.items():
        parts = path.split('/')
        names = {'\\'.join(parts)}
        names.update('/'.join(parts[i:]) for i in range(len(parts)))
        for name in names:
            entries.append({'name': name, 'lines': [list(s) for s in spans]})
    entries.sort(key=lambda e: len(e['name']), reverse=True)
    return json.dumps(entries)


def check_tidy(port, tool, compdb, env):
    filt = line_filter(port)
    seen = set()
    for src in tidy_units(port, compdb):
        out = run([tool, '-p', compdb, '--quiet', '--line-filter=' + filt,
                   src], env=env)
        unparsed = False
        for line in out.splitlines():
            m = TIDY_LINE.match(line)
            if not m:
                continue
            path, n, kind, msg, check = m.groups()
            if check.startswith('clang-diagnostic'):
                if kind == 'error' and not unparsed:
                    unparsed = True
                    print('clang-tidy: %s did not fully parse (%s)'
                          % (os.path.relpath(src, ROOT), msg))
                continue
            path = os.path.relpath(path, ROOT).replace('\\', '/')
            if (path, n, check) not in seen:
                seen.add((path, n, check))
                report(path, int(n), '%s [%s]' % (msg, check))


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--base', default='origin/main')
    ap.add_argument('--fix', action='store_true',
                    help="apply clang-format's changes")
    ap.add_argument('--compdb', default='',
                    help='folder with compile_commands.json')
    ap.add_argument('--no-tidy', action='store_true')
    ap.add_argument('--clang-format', default='')
    ap.add_argument('--clang-tidy', default='')
    a = ap.parse_args()

    base = git('merge-base', a.base, 'HEAD').strip()
    ranges = changed_lines(base)
    ignored = ignored_files()
    port = {p: s for p, s in ranges.items() if is_port(p, ignored)}
    check_gates(ranges)
    check_coop_core(ranges)
    check_whitespace(base)
    check_python(ranges)
    check_literals(ranges)
    if port:
        fmt = find_tool('clang-format', a.clang_format)
        if not fmt:
            sys.exit('lint: clang-format 18 not found')
        check_format(port, fmt, a.fix)
    if port and not a.no_tidy:
        tidy = find_tool('clang-tidy', a.clang_tidy)
        if not tidy:
            sys.exit('lint: clang-tidy 18 not found; or pass --no-tidy')
        if a.compdb:
            compdb, env = a.compdb, None
        elif os.name == 'nt':
            compdb, env = windows_compdb(ignored)
        else:
            sys.exit('lint: pass --compdb or --no-tidy')
        check_tidy(port, tidy, compdb, env)
    print('lint: %d problem(s) in %d changed file(s)'
          % (len(problems), len(ranges)))
    sys.exit(1 if problems else 0)


if __name__ == '__main__':
    main()
