"""Element layouts for the oracle, read from the game's headers (src/game/GameTypes.h) instead of written by hand.

    python tools/oracle/layouts.py Ship PlayerData      # print the layouts and check them

A struct's members are taken from its declaration: `type name;` / `type name[N];` (several declarators per line,
nested structs and unions of the same header expanded with a `member.` prefix; a union takes its first member). The
result is checked against the header's own `_check_size_<Type>` size assertion; a mismatch is an error, not a guess.
Field formats are struct-module codes: b B h H i I f, and P for pointers (never compared as numbers).
"""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
HEADERS = [os.path.join(ROOT, 'src', 'game', 'GameTypes.h'), os.path.join(ROOT, 'src', 'land', 'LandBattle.h')]

SCALARS = {
    'char': 'b', 'signed char': 'b', 'unsigned char': 'B', 'bool': 'B', 'BYTE': 'B', 'uint8_t': 'B', 'int8_t': 'b',
    'short': 'h', 'signed short': 'h', 'unsigned short': 'H', 'WORD': 'H', 'int16_t': 'h', 'uint16_t': 'H',
    'wchar_t': 'H',
    'int': 'i', 'signed int': 'i', 'long': 'i', 'unsigned': 'I', 'unsigned int': 'I', 'unsigned long': 'I',
    'DWORD': 'I', 'int32_t': 'i', 'uint32_t': 'I', 'float': 'f',
}

# Types held as one pointer: the game's String is a char* to its characters.
POINTERS = {'String', 'WideString'}

_cache = {}


def _source():
    if 'src' not in _cache:
        _cache['src'] = '\n'.join(open(h, encoding='utf-8', errors='replace').read() for h in HEADERS)
    return _cache['src']


def _strip_comments(text):
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    return re.sub(r'//[^\n]*', '', text)


def _body(name):
    src = _strip_comments(_source())
    m = re.search(r'\b(struct|union|class)\s+%s\s*(?::[^{]*)?\{' % re.escape(name), src)
    if not m:
        return None, None
    depth, i = 1, m.end()
    while depth:
        c = src[i]
        depth += c == '{'
        depth -= c == '}'
        i += 1
    return m.group(1), src[m.end():i - 1]


def _enums():
    if 'enums' not in _cache:
        src = _strip_comments(_source())
        names = set(re.findall(r'\benum\s+(?:class\s+)?(\w+)', src))
        _cache['enums'] = names
    return _cache['enums']


def _constants():
    """Enumerators and static consts with a literal value, for array bounds."""
    if 'consts' not in _cache:
        src = _strip_comments(_source())
        consts = {}
        for body in re.findall(r'\benum\b[^{;]*\{([^}]*)\}', src):
            value = -1
            for item in body.split(','):
                item = item.strip()
                if not item:
                    continue
                m = re.match(r'(\w+)\s*(?:=\s*(.+))?$', item, re.S)
                if not m:
                    continue
                if m.group(2) is not None:
                    try:
                        value = _eval(m.group(2), consts)
                    except Exception:
                        continue
                else:
                    value += 1
                consts[m.group(1)] = value
        for name, expr in re.findall(r'\bstatic\s+const\s+int\s+(\w+)\s*=\s*([^;]+);', src):
            try:
                consts[name] = _eval(expr, consts)
            except Exception:
                pass
        _cache['consts'] = consts
    return _cache['consts']


def _eval(expr, consts):
    expr = re.sub(r'\b(0x[0-9a-fA-F]+|\d+)[uUlL]*\b', r'\1', expr.strip())
    expr = re.sub(r'\b[A-Za-z_]\w*\b', lambda m: str(consts[m.group(0)]), expr)
    return int(eval(expr, {'__builtins__': {}}))


def _members(body):
    """[(type, name, count)] from a struct body; nested bodies are not expected inline."""
    out = []
    for decl in body.split(';'):
        decl = ' '.join(decl.split())
        if not decl or '(' in decl or decl.startswith(('typedef', 'static', 'public', 'private',
                                                         'friend', 'using', '#')):
            continue
        decl = re.sub(r'\b(public|private|protected):\s*', '', decl)
        decl = decl.replace('const ', '').replace('volatile ', '')
        m = re.match(r'((?:struct |union |enum |unsigned |signed )*[\w:<>]+(?:\s+(?:int|char|short|long))?)\s*'
                     r'([\*\s]*)(.+)$', decl)
        if not m:
            continue
        base, first_ptr, rest = m.group(1).strip(), m.group(2), m.group(3)
        for i, d in enumerate(rest.split(',')):
            d = d.strip()
            ptr = (first_ptr if i == 0 else '').count('*') + d.count('*')
            d = d.replace('*', '').strip()
            dm = re.match(r'(\w+)((?:\s*\[[^\]]+\])*)$', d)
            if not dm:
                raise ValueError('cannot read the declaration %r' % decl)
            count = 1
            for dim in re.findall(r'\[([^\]]+)\]', dm.group(2)):
                count *= _eval(dim, _constants())
            out.append((base, dm.group(1), count, ptr > 0))
    return out


def _field_format(base):
    base = re.sub(r'^(struct|union|enum) ', '', base)
    if base in POINTERS:
        return 'P', None
    if base in SCALARS:
        return SCALARS[base], None
    if base in _enums() or base.startswith('e') and base[1:2].isupper():
        return 'i', None
    return None, base


def _size(f):
    return 4 if f == 'P' else struct.calcsize('<' + f)


def _align(name):
    """MSVC's default: a scalar aligns to its size, a struct to its largest member."""
    a = 1
    for _n, f, _c in layout(name):
        if f != 'x':
            a = max(a, _size(f))
    return a


def layout(name, prefix=''):
    """[(field, format, count)] with the compiler's padding as ('', 'x', bytes)."""
    kind, body = _body(name)
    if body is None:
        raise KeyError('no struct %s in %s' % (name, ', '.join(os.path.relpath(h, ROOT) for h in HEADERS)))
    fields = []
    offset = 0
    biggest = 1

    def pad_to(alignment):
        nonlocal offset
        gap = -offset % alignment
        if gap:
            fields.append(('', 'x', gap))
            offset += gap

    members = _members(body)
    if kind == 'union':
        members = members[:1]
    for base, member, count, is_ptr in members:
        f, nested = ('P', None) if is_ptr else _field_format(base)
        if f is not None:
            pad_to(_size(f))
            biggest = max(biggest, _size(f))
            fields.append((prefix + member, f, count))
            offset += _size(f) * count
            continue
        alignment = _align(nested)
        biggest = max(biggest, alignment)
        pad_to(alignment)
        sub = layout(nested)
        for k in range(count):
            pre = prefix + member + ('[%d].' % k if count > 1 else '.')
            fields.extend((pre + n if n else '', ff, c) for n, ff, c in sub)
            offset += sum(_size(ff) * c for _n, ff, c in sub)
    pad_to(biggest)
    return fields


def asserted_size(name):
    m = re.search(r'_check_size_%s\[[^\]]*sizeof\(%s\)\s*==\s*(0x[0-9a-fA-F]+|\d+)' % (name, name), _source())
    return int(m.group(1), 0) if m else None


def checked_layout(name):
    fields = layout(name)
    size = sum(_size(f) * n for _, f, n in fields)
    want = asserted_size(name)
    if want is not None and size != want:
        # The packed size can only be short by the padding: allow trailing / internal padding the compiler adds,
        # and name it as such.
        raise ValueError('%s: the fields add up to %d bytes, the header asserts %d (padding not named?)'
                         % (name, size, want))
    return fields


if __name__ == '__main__':
    for n in sys.argv[1:]:
        f = checked_layout(n)
        print(n, asserted_size(n), sum(_size(x) * c for _, x, c in f))
        for row in f:
            print('   ', row)
