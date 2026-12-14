# Moves the hand-written GLSL held in C++ constants into .glsl files under src/RHI/Vulkan/shaders/, and replaces each
# constant with a lookup (shaders::Source), so a development build can reload them while the game runs.
#
#   python3 -I toolchain/tools/extract_shaders.py [--check] [FILE.cpp ...]
#
# Without files it scans the renderer sources that hold hand-written shaders (FILES below). A constant is moved when
# it is `[static] const char kName[] =` followed by nothing but string literals (C literals, possibly over several
# lines, or one R"glsl(...)glsl" raw literal) and `;`. Anything else in the initialiser (an #include, a macro) or an
# empty literal keeps it in C++. The generated shaders (DxsoTranslator, VkFixedFunction) are not scanned.
#
# A constant at namespace scope becomes a function, `static std::string kName() { return shaders::Source("..."); }`,
# and its uses in that file become kName(); one inside a function becomes a local
# `const std::string kName = shaders::Source("...");`. The file is <group>/<name>.glsl: group from the source file
# (VkPost.cpp -> post), name from the constant (kGtaoCommon -> gtao_common). The text is written byte for byte as the
# literal held it, so the compiled shaders do not change. A second run finds nothing left to move (--check says so).
#
# Branches that still have shader strings: rebase, then run this script again; it converts their constants too.
import argparse, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
VK = os.path.join(ROOT, 'src', 'RHI', 'Vulkan')
SHADERS = os.path.join(VK, 'shaders')
FILES = ['VkContactShadows.cpp', 'VkDraw.cpp', 'VkFrameData.cpp', 'VkHeightFog.cpp', 'VkOverlay.cpp', 'VkPost.cpp',
         'VkReplacement.cpp', 'VkSSAO.cpp', 'VkSSR.cpp', 'VkSunShafts.cpp', 'VkVolumetric.cpp',
         'VkPointShadows.cpp', 'VkSkyAmbient.cpp']
INCLUDE = '#include "RHI/Vulkan/ShaderSources.h"'

DEF = re.compile(r'^(?P<indent>[ \t]*)(?P<static>static )?const char (?P<name>k\w+)\[\] =[ \t]*', re.M)
ESC = {'n': '\n', 't': '\t', 'r': '\r', '\\': '\\', '"': '"', "'": "'", '0': '\0', 'a': '\a', 'b': '\b', 'f': '\f',
       'v': '\v', '?': '?'}


def decode_c(body):
    out, i = [], 0
    while i < len(body):
        c = body[i]
        if c != '\\':
            out.append(c)
            i += 1
            continue
        n = body[i + 1]
        if n == 'x':
            m = re.match(r'[0-9a-fA-F]+', body[i + 2:])
            out.append(chr(int(m.group(0), 16)))
            i += 2 + len(m.group(0))
        elif n in '01234567' and re.match(r'[0-7]{2,3}', body[i + 1:]):
            m = re.match(r'[0-7]{1,3}', body[i + 1:])
            out.append(chr(int(m.group(0), 8)))
            i += 1 + len(m.group(0))
        elif n in ESC:
            out.append(ESC[n])
            i += 2
        else:
            raise ValueError('unknown escape \\' + n)
    return ''.join(out)


def parse_init(text, pos):
    """The literal text of the initialiser starting at pos and the end of its ';', or (None, reason)."""
    i, parts = pos, []
    while True:
        m = re.compile(r'\s*').match(text, i)
        i = m.end()
        # line comments between the literals
        if text.startswith('//', i):
            i = text.index('\n', i) + 1
            continue
        if text.startswith(';', i):
            return ''.join(parts), i + 1
        m = re.compile(r'R"(?P<d>[^(\s]*)\(').match(text, i)
        if m:
            end = text.index(')' + m.group('d') + '"', m.end())
            parts.append(text[m.end():end])
            i = end + len(m.group('d')) + 2
            continue
        m = re.compile(r'"((?:[^"\\\n]|\\.)*)"').match(text, i)
        if m:
            parts.append(decode_c(m.group(1)))
            i = m.end()
            continue
        return None, 'not only string literals: ' + text[i:i + 40].split('\n')[0]


def snake(name):
    s = name[1:]
    s = re.sub(r'(?<=[a-z0-9])(?=[A-Z])|(?<=[A-Z])(?=[A-Z][a-z])', '_', s)
    return s.lower()


def group_of(path):
    return re.sub(r'^vk', '', os.path.splitext(os.path.basename(path))[0].lower()) or 'misc'


def inside_function(text, pos):
    """True when pos is inside a function body: an unbalanced '{' before it that is not a namespace."""
    depth, opens = 0, []
    code = re.sub(r'//[^\n]*|"(?:[^"\\\n]|\\.)*"|R"([^(\s]*)\(.*?\)\1"', lambda m: ' ' * len(m.group(0)),
                  text[:pos], flags=re.S)
    for m in re.finditer(r'[{}]', code):
        if m.group(0) == '{':
            opens.append(m.start())
        elif opens:
            opens.pop()
    for o in opens:
        head = code[max(0, o - 120):o]
        if not re.search(r'namespace(\s+\w+)?\s*$', head) and not re.search(r'extern\s+"C"\s*$', head):
            return True
    return False


def replace_uses(text, name, start):
    """kName -> kName() in code after start (not in comments or string literals)."""
    out, i = [text[:start]], start
    pat = re.compile(r'//[^\n]*|/\*.*?\*/|R"([^(\s]*)\(.*?\)\1"|"(?:[^"\\\n]|\\.)*"|\b' + name + r'\b(?!\s*\()', re.S)
    for m in pat.finditer(text, start):
        out.append(text[i:m.start()])
        out.append(m.group(0) + '()' if m.group(0) == name else m.group(0))
        i = m.end()
    out.append(text[i:])
    return ''.join(out)


def process(path, write):
    text = open(path, encoding='utf-8', newline='').read()
    group = group_of(path)
    moved, kept = [], []
    pos = 0
    while True:
        m = DEF.search(text, pos)
        if not m:
            break
        name = m.group('name')
        body, end = parse_init(text, m.end())
        if body is None:
            kept.append((name, end))
            pos = m.end()
            continue
        if not body or ('void main' not in body and '#version' not in body and '(' not in body):
            kept.append((name, 'empty or not GLSL'))
            pos = m.end()
            continue
        rel = f'{group}/{snake(name)}'
        local = inside_function(text, m.start())
        if local:
            repl = f'{m.group("indent")}const std::string {name} = shaders::Source("{rel}");'
        else:
            repl = f'{m.group("indent")}static std::string {name}() {{ return shaders::Source("{rel}"); }}'
        moved.append((name, rel, body))
        text = text[:m.start()] + repl + text[end:]
        after = m.start() + len(repl)
        if not local:
            text = replace_uses(text, name, after)
        pos = after
    if moved and INCLUDE not in text:
        # right after the file's first #include: later ones can sit inside an initialiser (VkPost's SMAA library,
        # VkReplacement's generated table)
        first = re.search(r'^#include [^\n]*\n', text, re.M)
        at = first.end() if first else 0
        text = text[:at] + INCLUDE + '\n' + text[at:]
    if write and moved:
        for name, rel, body in moved:
            out = os.path.join(SHADERS, rel + '.glsl')
            if os.path.exists(out):
                sys.exit(f'{out} exists already ({name} in {path}): rename one of them')
            os.makedirs(os.path.dirname(out), exist_ok=True)
            with open(out, 'w', encoding='utf-8', newline='') as f:
                f.write(body)
        with open(path, 'w', encoding='utf-8', newline='') as f:
            f.write(text)
    return moved, kept


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*')
    ap.add_argument('--check', action='store_true', help='report what would move; change nothing')
    a = ap.parse_args()
    files = a.files or [os.path.join(VK, f) for f in FILES if os.path.exists(os.path.join(VK, f))]
    total = 0
    for f in files:
        moved, kept = process(f, not a.check)
        for name, rel, body in moved:
            print(f'{"would move" if a.check else "moved"} {os.path.basename(f)}:{name} -> shaders/{rel}.glsl '
                  f'({len(body)} bytes)')
        for name, why in kept:
            print(f'kept {os.path.basename(f)}:{name}: {why}')
        total += len(moved)
    print(f'{total} constant(s) {"to move" if a.check else "moved"}')


if __name__ == '__main__':
    main()
