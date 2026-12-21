#!/usr/bin/env python3
"""Find one original variable under two names in our source (an alias), and our data the original does not have.

    python tools/modern/audit_aliases.py [--no-compile] [-j N] [--orphans] [--gate]

The bug class (NOTES 2026-11-13 "aliases"): in the original a datum lives at one address; in our tree two symbols
stand for it (a free global, and a member of a global object or an element of a global array), each written or read
by different functions, so a value written through one name is never seen through the other.

1. Every source of pirates.vcxproj is compiled with the original's compiler (cl 13.10, /Od) into
   build/tmp_alias/obj/; each data symbol of each object (globals, class statics, file statics, function-local
   statics) gets its gog rva from the names tables (tools/modern/audit_globals.py's lookup) and its size IN THE
   ORIGINAL'S LAYOUT (sizeof under cl 13.10, not the modern compiler: VC7.1's std::vector is 16 bytes, std::string 28).
2. Every pair where one symbol's address lies inside another's extent [rva, rva + size), or two symbols share an
   address, is an overlap. For an interior overlap the member / element of the container at that offset is found
   with the 13.10 compiler (types and offsets read back through error messages) and the original functions that
   reach the address (absolute operands, the image's disassembly) are listed.
3. --orphans: addresses in .data the original's code names (absolute operands) that lie inside none of our symbols,
   with the functions that use them, claimed ones first (a claimed function reaching data we have no variable for
   uses something else in our transcription). Written to build/tmp_alias/orphans.tsv.
4. --gate: results/gate/*.tsv rows whose globals column has a `-X +Y` pair at different addresses neither inside
   the other (a function of ours on a different variable than its original). Written to build/tmp_alias/gate_pairs.tsv.

checks/alias_audit.tsv (name, name, verdict, reason; either order, * patterns) lists overlaps checked and kept:
shown as `known`. Two internal-linkage definitions of one name at one address (a const in a header) are known too.
Exit code 1 when an overlap is neither known nor explained. Output: build/tmp_alias/aliases.tsv and a summary.
"""
import argparse
import bisect
import fnmatch
import os
import re
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT / 'tools' / 'toolchain'))
sys.path.insert(0, str(ROOT / 'tools' / 'pirlib'))
import audit_globals as ag  # noqa: E402
import paths  # noqa: E402
import vc71  # noqa: E402

OUT = ROOT / 'build' / 'tmp_alias'
OBJ = OUT / 'obj'
KNOWN = ROOT / 'checks' / 'alias_audit.tsv'
BASE = 0x400000
CFLAGS = ['/nologo', '/c', '/Od', '/MD', '/GR-', '/W0', '/EHsc', '/DWIN32', '/DNDEBUG', '/D_WINDOWS', '/D_DX9']
INC = ['/I' + os.path.join(paths.BUILD, 'idb'), '/I' + paths.SRC]
SKIP_NAMES = re.compile(r'(Ni\w+(registerloaderreturn|SDMObject)|_ehfuncinfo\$|_tryblocktable\$|_unwindtable\$|'
                        r'_catchsym\$|CLSID_|IID_|_Avx2|\?_OptionsStorage@|s_g_)')


def obj_of(src):
    return OBJ / (src.replace('\\', '/').replace('/', '__').rsplit('.', 1)[0] + '.obj')


def cl13(src_text, name, keep_obj=False):
    """Compile a wrapper with cl 13.10; (returncode, output, obj path)."""
    p = OUT / 'q' / (name + '.cpp')
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(src_text, encoding='utf-8')
    o = p.with_suffix('.obj')
    if o.exists():
        o.unlink()
    r = vc71.run(['cl'] + CFLAGS + INC + ['/Fo' + str(o), str(p)], cwd=str(p.parent), check=False, capture=True)
    return r.returncode, r.stdout, o


# ------------------------------------------------------------------------------------------------- queries

PRELUDE = ('#define private public\n#define protected public\n#include "{src}"\n#include <stddef.h>\n'
           'template<class T> struct AliasType;\ntemplate<class T> AliasType<T>* alias_type(const T&);\n'
           'template<unsigned N> struct AliasValue;\n')


class Queries:
    """Constant and type questions about expressions in one source's context, answered by cl 13.10's errors
    (`AliasValue<N>` with N=..., `AliasType<T>` with T=...). Cached per source."""

    def __init__(self, src):
        self.src = src
        self.cache = {}
        self.n = 0

    def ask(self, items):
        """items: [('v' | 't', expr)] -> {item: value (int) / type (str) / None}"""
        todo = [it for it in dict.fromkeys(items) if it not in self.cache]
        for i in range(0, len(todo), 80):
            chunk = todo[i:i + 80]
            head = PRELUDE.format(src=(ROOT / self.src).as_posix())
            first = head.count('\n') + 1
            lines = []
            for k, (kind, e) in enumerate(chunk):
                lines.append(f'AliasValue<(unsigned)({e})> alias_q{k};' if kind == 'v' else
                             f'int alias_q{k} = sizeof(*alias_type({e}));')
            self.n += 1
            _rc, out, _o = cl13(head + '\n'.join(lines) + '\n', f'{Path(self.src).stem}_{self.n}')
            got = {}
            cur = None
            for l in out.splitlines():
                m = re.match(r'.*\.cpp\((\d+)\) : error C(\d+)', l)
                if m:
                    ln = int(m.group(1)) - first
                    cur = ln if 0 <= ln < len(chunk) and m.group(2) in ('2079', '2027') else None
                    continue
                if cur is not None and cur not in got:
                    m = re.match(r'\s+(N|T)=(.*)$', l)
                    if m:
                        got[cur] = m.group(2).strip()
            for k, it in enumerate(chunk):
                v = got.get(k)
                if v is not None and it[0] == 'v':
                    v = int(v) if re.fullmatch(r'\d+', v) else None
                self.cache[it] = v
        return {it: self.cache[it] for it in items}


_members_cache = {}


def members_of(cls, src):
    """Member names of a class, in order (bases' included), from the modern compiler's layout report."""
    if cls in _members_cache:
        return _members_cache[cls]
    exe, flags, inc = (ROOT / 'build' / 'modern' / 'flags.Win32.txt').read_text(encoding='utf-8').splitlines()[:3]
    env = dict(os.environ)
    env['INCLUDE'] = inc[len('INCLUDE='):]
    log = (ROOT / 'build' / 'modern' / 'probe_Win32.log').read_text(encoding='utf-8', errors='replace')
    m = re.search(r'^\s*ExternalIncludePath = (.*)$', log, re.M)
    env['EXTERNAL_INCLUDE'] = m.group(1) if m else ''
    fl = [f for f in flags.split(' ') if f and f not in ('/O2', '/Ob2', '/Ob3', '/Oi', '/Oy', '/Gw', '/W4')]
    simple = re.sub(r'<.*', '', cls).split('::')[-1]
    r = subprocess.run(f'"{exe}" /c ' + ' '.join(fl) + f' /W0 /Zs /d1reportSingleClassLayout{simple} "{src}"',
                       cwd=ROOT, env=env, capture_output=True, text=True, errors='replace')
    names = []
    on = False
    for l in r.stdout.splitlines():
        if re.match(r'^(class|struct|union) ' + re.escape(simple) + r'\b.*size\(', l):
            on = not names
            continue
        if on:
            if l.strip() == '' and names:
                break
            m = re.match(r'^\s*\d+\s*\|\s*(?:\| )*(?:[^|]*\s)?(\w+)\s*$', l)
            if m and m.group(1) not in names and not l.strip().endswith('}'):
                names.append(m.group(1))
    _members_cache[cls] = names
    return names


def resolve(q, top, k):
    """The member path at byte offset k inside the object named by expression `top`."""
    expr, path, off = top, '', k
    for _depth in range(8):
        t = q.ask([('t', expr)])[('t', expr)]
        if t is None:
            return path + (f' +{off:#x}' if off else ''), None
        arr = re.match(r'^(.*?)\s*((?:\[\d+\])+)$', t)
        if arr:
            es = q.ask([('v', f'sizeof({expr}[0])')])[('v', f'sizeof({expr}[0])')]
            if not es:
                return path + f' +{off:#x}', t
            i = off // es
            expr, path, off = f'{expr}[{i}]', path + f'[{i}]', off % es
            continue
        if re.fullmatch(r'(unsigned |signed )?(char|short|int|long|__int64|float|double|bool|wchar_t)|.*\*|enum .*', t) \
                or not re.match(r'^(class |struct |union )?[A-Za-z_][\w:<>, *]*$', t):
            return path + (f' +{off:#x}' if off else ''), t
        cls = re.sub(r'^(class |struct |union )', '', t)
        names = members_of(cls, ROOT / q.src)
        if not names:
            return path + (f' +{off:#x}' if off else ''), t
        qs = [('v', f'offsetof({cls}, {n})') for n in names] + [('v', f'sizeof((({cls}*)0)->{n})') for n in names]
        a = q.ask(qs)
        best = None
        for n in names:
            o, s = a[('v', f'offsetof({cls}, {n})')], a[('v', f'sizeof((({cls}*)0)->{n})')]
            if o is not None and s and o <= off < o + s and (best is None or o >= best[1]):
                best = (n, o)
        if best is None:
            return path + f' +{off:#x} (in {cls}: no member)', t
        expr, path, off = f'{expr}.{best[0]}', path + f'.{best[0]}', off - best[1]
    return path, None


# ------------------------------------------------------------------------------------------------- compile

def compile_all(files, jobs):
    OBJ.mkdir(parents=True, exist_ok=True)

    def one(src):
        o = obj_of(src)
        if o.exists():
            o.unlink()
        r = vc71.run(['cl'] + CFLAGS + INC + ['/Fo' + str(o), str(ROOT / src)], cwd=str(OBJ), check=False, capture=True)
        return src, r.returncode == 0 and o.exists(), [l for l in r.stdout.splitlines() if ': error' in l][:3]

    def sizes(src):
        """sizeof each nameable data symbol under 13.10: a wrapper with `extern "C" const unsigned` lines (lines that
        do not compile are dropped and the rest tried again)."""
        o = obj_of(src)
        exprs = {}
        for nm, _si, _off, _sz, _st in ag.Coff(o).data_symbols():
            c = ag.ident_of(nm)
            if not c or nm.startswith('?') and len(c) < 2:
                continue
            e = c[1] if len(c) > 1 else c[0]
            if not re.fullmatch(r'\w+(::\w+)*', e) or e.startswith('_'):
                continue
            exprs[nm] = e if '::' in e else '::' + e
        items = sorted(exprs.items())
        head = f'#define private public\n#define protected public\n#include "{(ROOT / src).as_posix()}"\n'
        first = head.count('\n') + 1
        res = {}
        for _attempt in range(5):
            body = '\n'.join(f'extern "C" const unsigned alias_size_{i} = sizeof({e});' for i, (_n, e) in enumerate(items))
            rc, out, wobj = cl13(head + body + '\n', o.stem + '.sizes')
            if rc == 0:
                co = ag.Coff(wobj)
                for _i, (nm, v, sec, _t, _c) in co.syms.items():
                    if nm.startswith('_alias_size_') and sec > 0:
                        k = int(nm[len('_alias_size_'):])
                        res[items[k][0]] = struct.unpack_from('<I', co.secs[sec - 1]['data'], v)[0]
                break
            bad = {int(m.group(1)) - first for l in out.splitlines()
                   for m in [re.search(r'\.sizes\.cpp\((\d+)\) : error', l)] if m}
            if not bad:
                break
            items = [x for i, x in enumerate(items) if i not in bad]
        (OBJ / (o.stem + '.sizes.tsv')).write_text(''.join(f'{k}\t{v}\n' for k, v in sorted(res.items())),
                                                   encoding='utf-8')

    with ThreadPoolExecutor(jobs) as pool:
        res = list(pool.map(one, files))
        list(pool.map(sizes, [s for s, ok, _e in res if ok]))
    return [(s, e) for s, ok, e in res if not ok]


# ------------------------------------------------------------------------------------------------- symbols

def our_symbols(files, data):
    """(rows, unmapped): every data symbol of our objects with its gog rva and 32-bit size."""
    rows, unmapped, seen = [], [], set()
    # cl 13.10 gives a file static a plain C name (_s_x) where the names tables may hold the modern compiler's
    # decorated one (?s_x@@3VMutex@@A): look those up by their identifier too.
    plain = {}
    for k, v in data.items():
        m = re.match(r'\?(\w+)@@3', k)
        if m:
            plain.setdefault(m.group(1), v)
    for src in files:
        o = obj_of(src)
        if not o.exists():
            continue
        exact = {}
        sp = OBJ / (o.stem + '.sizes.tsv')
        if sp.exists():
            for line in sp.read_text(encoding='utf-8').splitlines():
                k, v = line.split('\t')
                exact[k] = int(v)
        for sym, _si, _off, gap, static in ag.Coff(o).data_symbols():
            cands = ag.ident_of(sym)
            if not cands:
                continue
            key = (sym, src if static else '')
            if key in seen:
                continue
            seen.add(key)
            disp = cands[1] if len(cands) > 1 else cands[0]
            if SKIP_NAMES.match(disp):
                continue
            name = next((c for c in cands if c in data), None)
            if name is None and static and disp in plain:
                data[disp] = plain[disp]
                name = disp
            size, how = (exact[sym], 'sizeof') if sym in exact and exact[sym] > 0 else (gap, 'gap')
            r = {'name': disp, 'sym': sym, 'file': src.replace('\\', '/'), 'size': size, 'how': how,
                 'static': static, 'expr': None}
            if not sym.startswith('?') or re.match(r'\?\w+@@[23]', sym):
                r['expr'] = '::' + disp if '::' not in disp else disp
            elif re.match(r'\?\w+@(\w+)@@[0-2]', sym):
                r['expr'] = disp
            if name is None:
                unmapped.append(r)
                continue
            r['rva'] = data[name]
            rows.append(r)
    return rows, unmapped


# ------------------------------------------------------------------------------------------------- original side

def original_refs(lo, hi):
    """{data rva: {function entry rva: kinds}} for every address operand in [lo, hi) of the image's code (capstone
    over Ghidra's function chunks; cached in build/tmp_alias/orig_refs.tsv). Kinds: 'a' a plain absolute memory
    operand ([0x...]), 'x' the displacement of an indexed one ([reg*k + 0x...]: an array base, possibly biased),
    'i' an immediate (an address taken), 'b' an immediate a cmp tests against (a loop bound: one past an array)."""
    cache = OUT / 'orig_refs.tsv'
    exe = Path(paths.EXE)
    fn = ROOT / 'build' / 'gog' / 'ghidra' / 'facts' / 'functions.tsv'
    refs = {}
    if cache.exists() and cache.stat().st_mtime > max(exe.stat().st_mtime, fn.stat().st_mtime, Path(__file__).stat().st_mtime):
        for line in cache.read_text(encoding='utf-8').splitlines():
            a, fs = line.split('\t')
            refs[int(a, 16)] = {int(x.split(':')[0], 16): x.split(':')[1] for x in fs.split(',')}
    else:
        import capstone
        import pefile
        pe = pefile.PE(str(exe), fast_load=True)
        img = pe.get_memory_mapped_image()
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        mem = re.compile(r'\[([^\]]*)\]')
        num = re.compile(r'0x([0-9a-f]{6,8})\b')
        for line in fn.read_text(encoding='utf-8').splitlines():
            if line.startswith('#'):
                continue
            e, s, en = line.split('\t')[:3]
            e, s, en = int(e, 16), int(s, 16), int(en, 16) + 1
            for _a, _sz, mn, ops in md.disasm_lite(img[s:en], BASE + s):
                if mn.startswith(('j', 'call')):
                    continue
                found = []
                for m in mem.finditer(ops):
                    inner = m.group(1)
                    for h in num.findall(inner):
                        found.append((h, 'a' if re.fullmatch(r'0x[0-9a-f]+', inner.strip()) else 'x'))
                for h in num.findall(mem.sub('', ops)):
                    found.append((h, 'b' if mn == 'cmp' else 'i'))
                for h, k in found:
                    v = int(h, 16) - BASE
                    if 0 < v < 0x800000:
                        d = refs.setdefault(v, {})
                        if k not in d.get(e, ''):
                            d[e] = d.get(e, '') + k
        cache.write_text(''.join(f'{a:x}\t{",".join(f"{f:x}:{k}" for f, k in sorted(fs.items()))}\n'
                                 for a, fs in sorted(refs.items())), encoding='utf-8')
    return {a: fs for a, fs in refs.items() if lo <= a < hi}


def claimed_functions():
    out = {}
    for p in sorted((ROOT / 'checks' / 'claims').glob('*.tsv')):
        for line in p.read_text(encoding='utf-8', errors='replace').splitlines():
            f = line.split('\t')
            if len(f) >= 2 and re.fullmatch(r'[0-9a-f]{3,6}', f[1]):
                out.setdefault(int(f[1], 16), (f[0], p.stem))
    return out


# ------------------------------------------------------------------------------------------------- main

def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--no-compile', action='store_true', help='reuse the objects in build/tmp_alias/obj')
    ap.add_argument('-j', type=int, default=os.cpu_count() or 4)
    ap.add_argument('--orphans', action='store_true', help='list .data the original names that we have no symbol for')
    ap.add_argument('--gate', action='store_true', help='mine results/gate for -X +Y pairs at different addresses')
    a = ap.parse_args()

    files = ag.sources_of_project()
    if not a.no_compile:
        failed = compile_all(files, a.j)
        for s, e in failed:
            print(f'cl 13.10 failed: {s}: {e[:1]}')
    data, _funcs, _sources, _strong, _weak, _by_rva = ag.load_names()
    rows, unmapped = our_symbols(files, data)

    import pefile
    pe = pefile.PE(paths.EXE, fast_load=True)
    secs = {s.Name.rstrip(b'\0').decode(): (s.VirtualAddress, s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData))
            for s in pe.sections}
    rows = [r for r in rows if any(lo <= r['rva'] < hi for n, (lo, hi) in secs.items() if n in ('.data', '.rdata'))]
    rows.sort(key=lambda r: (r['rva'], -r['size']))
    refs = original_refs(secs['.rdata'][0], secs['.data'][1])
    claims = claimed_functions()

    known = {}
    if KNOWN.exists():
        for line in KNOWN.read_text(encoding='utf-8').splitlines():
            f = line.split('\t')
            if len(f) >= 4 and not line.startswith('#'):
                known[(f[0], f[1])] = (f[2], f[3])

    # overlaps: a sweep over the extents
    pairs = []
    starts = [r['rva'] for r in rows]
    for i, outer in enumerate(rows):
        end = outer['rva'] + max(outer['size'], 1)
        j = bisect.bisect_left(starts, outer['rva'])
        while j < len(rows) and rows[j]['rva'] < end:
            inner = rows[j]
            if inner is not outer and not (inner['rva'] == outer['rva'] and j < i):
                if inner['rva'] > outer['rva'] or inner['size'] <= outer['size']:
                    pairs.append((outer, inner))
            j += 1

    def users_of(addr, n=8):
        us = refs.get(addr, {})
        return ', '.join(f'{f:x}[{us[f]}]' + (f' {claims[f][0]}' if f in claims else '') for f in sorted(us)[:n])

    queries = {}
    out_rows = []
    unexplained = 0
    for outer, inner in pairs:
        off = inner['rva'] - outer['rva']
        member, mtype = '', ''
        if outer['expr'] and (off or outer['size'] != inner['size']):
            q = queries.setdefault(outer['file'], Queries(outer['file']))
            member, mtype = resolve(q, outer['expr'], off)
            mtype = mtype or ''
        fn = users_of(inner['rva'])
        k = next((v for (p, q), v in known.items()
                  if fnmatch.fnmatchcase(inner['name'], p) and fnmatch.fnmatchcase(outer['name'], q)
                  or fnmatch.fnmatchcase(inner['name'], q) and fnmatch.fnmatchcase(outer['name'], p)), None)
        if not k and off == 0 and inner['name'] == outer['name'] and inner['static'] and outer['static']:
            k = ('header-const', 'one internal-linkage definition per source (a const in a header): one value')
        verdict = 'known' if k else ('EQUAL' if off == 0 else 'INSIDE')
        if not k:
            unexplained += 1
        out_rows.append((inner, outer, off, member, mtype, fn, verdict, f'{k[0]}: {k[1]}' if k else ''))

    OUT.mkdir(parents=True, exist_ok=True)
    with open(OUT / 'aliases.tsv', 'w', encoding='utf-8') as f:
        f.write('inner\tinner rva\tinner size\tinner file\touter\touter rva\touter size\touter file\toffset\tmember\t'
                'member type\tverdict\treason\toriginal users\n')
        for inner, outer, off, member, mtype, fn, verdict, why in out_rows:
            f.write(f'{inner["name"]}\t{inner["rva"]:x}\t{inner["size"]}\t{inner["file"]}\t{outer["name"]}\t'
                    f'{outer["rva"]:x}\t{outer["size"]}\t{outer["file"]}\t{off:#x}\t{outer["name"]}{member}\t{mtype}\t'
                    f'{verdict}\t{why}\t{fn}\n')
    with open(OUT / 'symbols.tsv', 'w', encoding='utf-8') as f:
        f.write('name\trva\tsize\tsize from\tfile\tsymbol\n')
        for r in rows:
            f.write(f'{r["name"]}\t{r["rva"]:x}\t{r["size"]}\t{r["how"]}\t{r["file"]}\t{r["sym"]}\n')
        for r in unmapped:
            f.write(f'{r["name"]}\t\t{r["size"]}\t{r["how"]}\t{r["file"]}\t{r["sym"]}\n')

    print(f'{len(rows)} data symbols with an address ({sum(r["how"] == "sizeof" for r in rows)} sized by cl 13.10), '
          f'{len(unmapped)} without one; {len(pairs)} overlaps, {unexplained} unexplained')
    for inner, outer, off, member, mtype, fn, verdict, why in out_rows:
        if verdict != 'known':
            print(f'  {verdict:<6} {inner["name"]} ({inner["rva"]:x}, {inner["file"]}) = {outer["name"]}{member} '
                  f'[{outer["rva"]:x}+{off:#x}, {outer["file"]}] {mtype}; original: {fn or "no absolute operand"}')

    # containment: which of our symbols cover an address
    ext = sorted(((r['rva'], r['rva'] + max(r['size'], 1), r) for r in rows), key=lambda x: x[0])
    st = [x[0] for x in ext]
    maxend = []
    m = 0
    for x in ext:
        m = max(m, x[1])
        maxend.append(m)

    def owners(addr):
        i = bisect.bisect_right(st, addr) - 1
        out = []
        while i >= 0 and maxend[i] > addr:
            if ext[i][1] > addr:
                out.append(ext[i][2])
            i -= 1
        return out

    # extents: what the original reaches between the end of each of our symbols and the next labelled address
    strong = sorted(set(_strong) | set(st))
    short, long_ = [], []
    lo_d, hi_d = secs['.data']
    for r in rows:
        if not lo_d <= r['rva'] < hi_d:
            continue
        end = r['rva'] + r['size']
        i = bisect.bisect_right(strong, r['rva'])
        nxt = strong[i] if i < len(strong) else hi_d
        if nxt < end and nxt not in st:
            long_.append((r, nxt))
        tail = [(addr, refs[addr]) for addr in refs if end <= addr < nxt and
                any(set(k) & set('ai') for k in refs[addr].values())]
        if tail:
            short.append((r, nxt, sorted(tail)))
    with open(OUT / 'extents.tsv', 'w', encoding='utf-8') as f:
        f.write('# short: the original names absolute addresses past our end before the next labelled address\n'
                'kind\tname\trva\tsize (cl 13.10)\tfile\tnext label\taddresses past our end (+offset from our start: users)\n')
        for r, nxt, tail in short:
            f.write(f'short\t{r["name"]}\t{r["rva"]:x}\t{r["size"]:#x}\t{r["file"]}\t{nxt:x}\t' + '; '.join(
                f'+{addr - r["rva"]:#x}: {users_of(addr, 4)}' for addr, _u in tail[:6]) + '\n')
        for r, nxt in long_:
            f.write(f'long\t{r["name"]}\t{r["rva"]:x}\t{r["size"]:#x}\t{r["file"]}\t{nxt:x}\t'
                    f'runs {r["rva"] + r["size"] - nxt:#x} past the label (names: {", ".join(sorted(n for n, _p in _by_rva.get(nxt, ())))})\n')
    print(f'extents: {len(short)} of our symbols with original accesses past their end before the next label, '
          f'{len(long_)} running past a label no symbol of ours has: build/tmp_alias/extents.tsv')

    if a.orphans:
        lo, hi = secs['.data']
        orphans = []
        for addr in sorted(refs):
            if not lo <= addr < hi or owners(addr):
                continue
            us = {f: k for f, k in refs[addr].items() if set(k) & set('ai')}
            if not us:
                continue  # only an indexed base or a loop bound: one past (or biased before) an array
            i = bisect.bisect_right(st, addr) - 1
            prev = ext[i][2] if i >= 0 else None
            cl = [f for f in sorted(us) if f in claims]
            orphans.append((addr, prev, sorted(us), cl))
        with open(OUT / 'orphans.tsv', 'w', encoding='utf-8') as f:
            f.write('rva\tafter (our symbol, end)\tclaimed users\tother users\n')
            for addr, prev, fs, cl in orphans:
                pv = f'{prev["name"]} ({prev["rva"]:x}+{prev["size"]:#x}: {addr - prev["rva"] - prev["size"]:+#x})' if prev else ''
                f.write(f'{addr:x}\t{pv}\t{", ".join(f"{x:x} {claims[x][0]} ({claims[x][1]})" for x in cl)}\t'
                        f'{", ".join(format(x, "x") for x in fs if x not in claims)}\n')
        print(f'orphans: {len(orphans)} .data addresses the original names absolutely that lie in none of our '
              f'symbols; {sum(1 for o in orphans if o[3])} reached by a claimed function: build/tmp_alias/orphans.tsv')

    if a.gate:
        by_name = {r['name']: r for r in rows}
        names_rva = dict(data)

        def where(tok):
            m = re.search(r'_00([0-9a-f]{6})$', tok)
            if m:
                return int(m.group(1), 16) - BASE
            return by_name[tok]['rva'] if tok in by_name else names_rva.get(tok)

        ends = {}
        for r in rows:
            ends.setdefault(r['rva'] + r['size'], r['rva'])

        def home(addr):
            os_ = owners(addr)
            if os_:
                return max(os_, key=lambda r: r['size'])['rva']
            return ends.get(addr, addr)  # one past an array: a loop's end pointer

        out = []
        for p in sorted((ROOT / 'results' / 'gate').glob('*.tsv')):
            for line in p.read_text(encoding='utf-8', errors='replace').splitlines()[1:]:
                f = line.split('\t')
                if len(f) < 8:
                    continue
                toks = f[7].split()
                minus = [(t[1:], where(t[1:])) for t in toks if t.startswith('-') and not t.startswith('-0x')]
                plus = [(t[1:], where(t[1:])) for t in toks if t.startswith('+') and not t.startswith('+0x')]
                minus = [(x, xa) for x, xa in minus if xa is not None and lo_d <= xa < hi_d]
                plus = [(y, ya) for y, ya in plus if ya is not None and lo_d <= ya < hi_d]
                mh = {home(xa) for _x, xa in minus}
                for y, ya in plus:
                    if home(ya) in mh or not owners(ya) and ya in ends:
                        continue  # the same object, or a loop's end pointer (which array counts is the compiler's)
                    out.append((p.stem, f[0], f[1], y, ya, ' '.join(f'{x}({xa:x})' for x, xa in minus
                                                                   if home(xa) != home(ya))))
        with open(OUT / 'gate_pairs.tsv', 'w', encoding='utf-8') as fo:
            fo.write('file\tsymbol\trva\tours only\tits rva\tthe original only (data)\n')
            for r in out:
                fo.write(f'{r[0]}\t{r[1]}\t{r[2]}\t{r[3]}\t{r[4]:x}\t{r[5]}\n')
        print(f'gate: {len(out)} functions reaching data of ours the original function does not (the gate\'s '
              f'+global with no -global in the same object): build/tmp_alias/gate_pairs.tsv')

    sys.exit(1 if unexplained else 0)


if __name__ == '__main__':
    main()
