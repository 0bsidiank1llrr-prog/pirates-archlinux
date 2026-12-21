"""Apply the shared-vocabulary rename map (checks/rename/shared.tsv) across src/ and checks/.

    python tools/quality/apply_renames.py --dry-run        # counts per name, collisions, unresolved sites
    python tools/quality/apply_renames.py                  # rewrite the files
    python tools/quality/apply_renames.py --placeholders   # placeholder census of the shared vocabulary vs the map

Kinds and how each is applied:
  global, enumerator, function   whole-word, everywhere (code, comments, checks); one combined pass, so a chain
                                 A->B, B->C cannot cascade. Decorated symbols in checks/ follow (`?old@@` is a word).
  type                           only where the token is used as a type: in code, by its context (`struct T`,
                                 `T*`, `T&`, `T name`, `sizeof(T)`, `T::`, `<T`); in comments only `struct T` and
                                 `T::`; in decorated symbols `U`/`T`/`V` + name + `@@` and `@name@`. Also the
                                 `_check_size_T` typedefs. Other code sites are listed as unresolved.
  field                          only member accesses (`.f`, `->f`) whose object resolves to the owner type (globals
                                 by their declarations, locals and members by the nearest declaration above), the
                                 declaration inside the owner's body, `Owner::f` and `offsetof(Owner, f)`. A site
                                 that does not resolve is replaced when no other struct or class in src/ declares a
                                 member of that name, else listed for manual edit.
  alias                          the old name is a second name of the new one (a reference, a forwarder, an
                                 enumerator that becomes an existing constant): its declaration or definition is
                                 deleted (with a TODO(handoff) line above it), then its uses are renamed whole-word.
  rewrite                        an exact text replacement in code (a cast of a literal into a sentinel enumerator:
                                 `(eMissionType)-1` -> `MT_Any`); the enumerator must be added first (README).
  constant                       not applied: the old value is a literal; these rows are additions (README).

checks/lanes/ and checks/rename/ are left alone (handoff history); the last column of checks/names/*.tsv (the old
name) is preserved.
"""
import argparse
import glob
import collections
import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
MAP = os.path.join(ROOT, "checks", "rename", "shared.tsv")
SRC_EXT = (".h", ".cpp", ".inl")
CHECK_EXT = (".tsv", ".cpp", ".h", ".txt")
SKIP_CHECK_DIRS = ("lanes", "rename")
IDENT = r"[A-Za-z_]\w*"
KEYWORDS = {"return", "case", "throw", "else", "do", "sizeof", "new", "delete", "and", "or", "not", "goto"}


def read(p):
    """A file the workers removed while the script ran reads as empty (and so is left alone)."""
    try:
        with open(p, encoding="utf-8", errors="surrogateescape", newline="") as f:
            return f.read()
    except FileNotFoundError:
        return ""


def write(p, t):
    with open(p, "w", encoding="utf-8", errors="surrogateescape", newline="") as f:
        f.write(t)


def tree_files():
    out = []
    for d, _, fs in os.walk(os.path.join(ROOT, "src")):
        out += [os.path.join(d, f) for f in fs if f.endswith(SRC_EXT)]
    for d, _, fs in os.walk(os.path.join(ROOT, "checks")):
        rel = os.path.relpath(d, os.path.join(ROOT, "checks")).split(os.sep)[0]
        if rel in SKIP_CHECK_DIRS:
            continue
        out += [os.path.join(d, f) for f in fs if f.endswith(CHECK_EXT)]
    return sorted(out)


def is_code(p):
    return p.endswith(SRC_EXT)


def load_map(path):
    rows = []
    for n, line in enumerate(read(path).splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        c = line.split("\t")
        if len(c) < 6:
            sys.exit(f"{path}:{n}: expected 6 columns, got {len(c)}")
        rows.append(dict(kind=c[0], old=c[1], new=c[2], owner=c[3], evidence=c[4], conf=c[5], line=n))
    return rows


# ---- comment / string masking: a parallel mask that says, per character, code (c), comment (/), string (")


def mask_of(t):
    m = bytearray(b"c" * len(t))
    i, n = 0, len(t)
    while i < n:
        ch = t[i]
        if ch == "/" and i + 1 < n and t[i + 1] == "/":
            j = t.find("\n", i)
            j = n if j < 0 else j
            m[i:j] = b"/" * (j - i)
            i = j
        elif ch == "/" and i + 1 < n and t[i + 1] == "*":
            j = t.find("*/", i + 2)
            j = n if j < 0 else j + 2
            m[i:j] = b"/" * (j - i)
            i = j
        elif ch in "\"'":
            j = i + 1
            while j < n and t[j] != ch and t[j] != "\n":
                j += 2 if t[j] == "\\" else 1
            j = min(j + 1, n)
            m[i:j] = b'"' * (j - i)
            i = j
        else:
            i += 1
    return bytes(m)


# ---- the tree's declarations, for resolving member accesses


class Decls:
    def __init__(self, files):
        self.fields = collections.defaultdict(dict)  # struct -> field -> member type (base word)
        self.member_owners = collections.defaultdict(set)  # field name -> structs/classes declaring it
        self.globals = {}  # global name -> type (base word)
        self.headers = {}
        body_re = re.compile(r"\b(?:struct|union|class)\s+(%s)\s*(?::[^{;]*)?\{" % IDENT)
        decl_re = re.compile(r"^\s*(?:enum\s+|const\s+|unsigned\s+|signed\s+|static\s+|mutable\s+)*"
                             r"(%s(?:::%s)?(?:<[^;{}()]*>)?)\s*[*&]*\s*(%s)\s*(?:\[[^\]]*\])*\s*(?:=[^;]*)?;"
                             % (IDENT, IDENT, IDENT), re.M)
        for p in files:
            if not is_code(p):
                continue
            t = read(p)
            mk = mask_of(t)
            code = "".join(ch if mk[i] == 99 else " " for i, ch in enumerate(t)) if b"/" in mk or b'"' in mk else t
            if p.endswith(".h"):
                self.headers[p] = code
            for m in body_re.finditer(code):
                name, start = m.group(1), m.end()
                depth, i = 1, start
                while i < len(code) and depth:
                    depth += {"{": 1, "}": -1}.get(code[i], 0)
                    i += 1
                body = code[start:i - 1]
                # only the top level of the body
                flat, d = [], 0
                for ch in body:
                    if ch == "{":
                        d += 1
                    if d == 0:
                        flat.append(ch)
                    if ch == "}":
                        d -= 1
                for dm in decl_re.finditer("".join(flat)):
                    ty, f = dm.group(1), dm.group(2)
                    if ty in ("return", "typedef", "using", "friend"):
                        continue
                    self.fields[name][f] = ty.split("<")[0]
                    self.member_owners[f].add(name)
            for gm in re.finditer(r"^\s*extern\s+(?:const\s+|enum\s+|struct\s+|class\s+)*(%s(?:<[^;]*?>)?)\s*[*&]*\s*(%s)\s*(?:\[[^;]*\])?\s*;"
                                  % (IDENT, IDENT), code, re.M):
                self.globals[gm.group(2)] = re.sub(r"^NiPointer<(\w+)>$", r"\1", gm.group(1)).split("<")[0]


def expr_chain(code, pos):
    """The member chain of the object expression ending just before pos (the '.' or '->'): [root, m1, m2, ...]
    with subscripts dropped, or None when the root is not a plain identifier."""
    chain = []
    i = pos - 1
    while True:
        while i >= 0 and code[i] in " \t\r\n":
            i -= 1
        while i >= 0 and code[i] in ")]":
            if code[i] == ")":
                return None
            depth = 0
            while i >= 0:
                depth += {"]": 1, "[": -1}.get(code[i], 0)
                i -= 1
                if depth == 0:
                    break
            while i >= 0 and code[i] in " \t\r\n":
                i -= 1
        j = i
        while i >= 0 and (code[i].isalnum() or code[i] == "_"):
            i -= 1
        word = code[i + 1:j + 1]
        if not word or word[0].isdigit():
            return None
        chain.append(word)
        k = i
        while k >= 0 and code[k] in " \t\r\n":
            k -= 1
        if k >= 0 and code[k] == ".":
            i = k - 1
        elif k >= 1 and code[k - 1:k + 1] == "->":
            i = k - 2
        elif k >= 1 and code[k - 1:k + 1] == "::":
            return None
        else:
            break
    return list(reversed(chain))


class Resolver:
    def __init__(self, decls, struct_names):
        self.d = decls
        self.structs = struct_names

    def local_type(self, code, pos, name, header_code):
        pat = re.compile(r"\b(%s)\s*(?:const\s*)?[*&]*\s*(?:const\s*)?\b%s\s*(?=[=;,)\[:]|$)" % (IDENT, re.escape(name)), re.M)
        best = None
        for m in pat.finditer(code, 0, pos):
            if m.group(1) not in KEYWORDS:
                best = m.group(1)
        if best:
            return best
        for src in header_code:
            for m in pat.finditer(src):
                if m.group(1) not in KEYWORDS:
                    return m.group(1)
        return None

    def owner(self, code, pos, header_code):
        chain = expr_chain(code, pos)
        if not chain:
            return None
        root = chain[0]
        ty = None
        if root != "this":
            ty = self.local_type(code, pos, root, header_code)
            if ty not in self.structs and ty not in self.d.fields:
                ty = self.d.globals.get(root, ty)
        for m in chain[1:]:
            if ty is None:
                return None
            ty = self.d.fields.get(ty, {}).get(m)
        return ty


# ---- replacement passes


def whole_word_pass(text, mapping, counts, keep_col=None):
    if not mapping:
        return text
    pat = re.compile(r"(?<![\w])(%s)(?![\w])" % "|".join(sorted(map(re.escape, mapping), key=len, reverse=True)))

    def sub(m):
        counts[m.group(1)] += 1
        return mapping[m.group(1)]

    if keep_col is None:
        return pat.sub(sub, text)
    out = []
    for line in text.split("\n"):
        if line.startswith("#") or "\t" not in line:
            out.append(pat.sub(sub, line))
            continue
        cols = line.split("\t")
        cols = [c if i == keep_col(len(cols)) else pat.sub(sub, c) for i, c in enumerate(cols)]
        out.append("\t".join(cols))
    return "\n".join(out)


def type_only_names(types, files):
    """The type names that the tree never spells as a variable, parameter or member: those are replaced whole-word."""
    used_otherwise = set()
    alt = "|".join(sorted(map(re.escape, types), key=len, reverse=True))
    decl = re.compile(r"\b(?!struct\b|union\b|class\b|enum\b|return\b|case\b)\w+[ \t*&]+(%s)\s*[=;,)\[]" % alt)
    member = re.compile(r"(?:\.|->)\s*(%s)\b" % alt)
    for p in files:
        if not is_code(p):
            continue
        t = read(p)
        mk = mask_of(t)
        code = "".join(ch if mk[i] == 99 else " " for i, ch in enumerate(t))
        used_otherwise.update(m.group(1) for m in decl.finditer(code))
        used_otherwise.update(m.group(1) for m in member.finditer(code))
    return set(types) - used_otherwise


def type_pass(text, code_file, types, counts, unresolved, path, type_only=frozenset()):
    """types: old -> new."""
    if not types:
        return text
    mk = mask_of(text) if code_file else None
    alt = "|".join(sorted(map(re.escape, types), key=len, reverse=True))
    out, last = [], 0
    for m in re.finditer(r"(?<![\w])(%s)(?![\w])" % alt, text):
        old, s, e = m.group(1), m.start(), m.end()
        before = text[max(0, s - 40):s]
        after = text[e:e + 40]
        is_type = False
        in_code = code_file and mk[s] == 99
        if old in type_only and (in_code or not old.islower()):
            is_type = True  # a lower-case name (`gamepads`) is also an English word in prose: context rules there
        elif in_code:
            prev = re.search(r"(\w+|\S)\s*$", before)
            prev = prev.group(1) if prev else ""
            if re.match(r"\s*(?:\.|->|\[)", after):
                is_type = False  # a variable of the same spelling
            elif prev in ("struct", "union", "class", "const", "typedef") or re.search(r"(?:sizeof\s*\(|<)$", before):
                is_type = True
            elif re.match(r"\s*::", after) or re.match(r"[*&]+\s*(?:const\b|[A-Za-z_)>,(*&]|$)", after):
                is_type = True  # the tree writes `T* p`, `T& r`, `(T*)`: the operator attached to the type
            elif re.match(r"\s+(?!(?:%s)\b)%s" % ("|".join(KEYWORDS), IDENT), after) and prev not in KEYWORDS:
                is_type = True
            elif re.match(r"\s*[.\[\]=;,)+\-<>!?:|^/%}]|\s*->|\s+[*&]+\s*[\d(]|\s+[*&]\s", after):
                is_type = False  # a variable of the same spelling
            else:
                unresolved.append((path, text.count("\n", 0, s) + 1, old))
        elif code_file and mk[s] == 34:
            is_type = False  # a string literal: the game's text and file names
        else:  # comments, checks prose: `struct T`, `T::f`, `T.f`, `T*`
            is_type = re.match(r"(?:::|\.)\w|[*&]", after) is not None or \
                      re.search(r"\b(struct|union)\s+$", before) is not None
        if is_type:
            counts[old] += 1
            out.append(text[last:s])
            out.append(types[old])
            last = e
    out.append(text[last:])
    text = "".join(out)
    for old, new in types.items():
        text, n = re.subn(r"\b_check_size_%s\b" % re.escape(old), "_check_size_" + new, text)
        counts[old] += n
        if not code_file:
            # decorated symbols: a struct / union / class argument (U / T / V name @@), a member's scope (@name@)
            text, n = re.subn(r"(?<=[?@A-Z0-9][UTV])%s(?=@@)|(?<=W4)%s(?=@@)|(?<=\w@)%s(?=@)" % ((re.escape(old),) * 3),
                              new, text)
            counts[old] += n
    return text


def field_pass(text, code_file, fields, decls, resolver, counts, unresolved, path, header_code):
    """fields: (owner, old) -> new."""
    if not fields:
        return text
    by_name = collections.defaultdict(dict)
    for (owner, old), new in fields.items():
        by_name[old][owner] = new
    edits = []  # (start, end, new, key)
    if code_file:
        mk = mask_of(text)
        code = "".join(ch if mk[i] == 99 else " " for i, ch in enumerate(text))
        alt = "|".join(sorted(map(re.escape, by_name), key=len, reverse=True))
        for m in re.finditer(r"(\.|->)\s*(%s)\b" % alt, code):
            name = m.group(2)
            owners = by_name[name]
            ty = resolver.owner(code, m.start(1), header_code)
            if ty in owners:
                edits.append((m.start(2), m.end(2), owners[ty], (ty, name)))
            elif ty is not None and ty in decls.fields and name in decls.fields[ty]:
                continue  # another struct's member of that name
            elif len(owners) == 1 and decls.member_owners.get(name, set()) <= set(owners):
                o = next(iter(owners))
                edits.append((m.start(2), m.end(2), owners[o], (o, name)))
            else:
                unresolved.append((path, text.count("\n", 0, m.start()) + 1, name))
        # the declarations inside the owner's body
        for owner in {o for d in by_name.values() for o in d}:
            bm = re.search(r"\b(?:struct|union|class)\s+%s\s*\{" % re.escape(owner), code)
            if not bm:
                continue
            end = code.find("\n};", bm.end())
            for name, owners in by_name.items():
                if owner in owners:
                    for dm in re.finditer(r"(?<![\w.>])%s(?=\s*(?:\[[^\]]*\]\s*)*;)" % re.escape(name), code[bm.end():end]):
                        s = bm.end() + dm.start()
                        edits.append((s, s + len(name), owners[owner], (owner, name)))
    # prose (comments, checks): a placeholder field name that only one struct in the tree declares and only one row
    # renames is replaced whole-word; a shared one only as Owner::field / Owner.field below
    mk_text = mask_of(text) if code_file else None
    for name, owners in by_name.items():
        if len(owners) != 1 or not decls.member_owners.get(name, set()) <= set(owners):
            continue
        o = next(iter(owners))
        for m in re.finditer(r"(?<![\w.>])%s\b" % re.escape(name), text):
            if code_file and mk_text[m.start()] == 99:
                continue  # code is the member-access pass's
            edits.append((m.start(), m.end(), owners[o], (o, name)))
    # Owner::field and offsetof(Owner, field), in code, comments and checks
    for name, owners in by_name.items():
        for owner, new in owners.items():
            for m in re.finditer(r"\b%s(\s*::\s*|\.)%s\b" % (re.escape(owner), re.escape(name)), text):
                s = m.end() - len(name)
                edits.append((s, m.end(), new, (owner, name)))
            for m in re.finditer(r"offsetof\s*\(\s*%s\s*,\s*%s\b" % (re.escape(owner), re.escape(name)), text):
                s = m.end() - len(name)
                edits.append((s, m.end(), new, (owner, name)))
    seen, out, last = set(), [], 0
    for s, e, new, key in sorted(edits):
        if s in seen or s < last:
            continue
        seen.add(s)
        counts[key] += 1
        out.append(text[last:s])
        out.append(new)
        last = e
    out.append(text[last:])
    return "".join(out)


def delete_aliases(text, aliases, counts):
    """An alias row's old name is a second name for the new one (a reference, a forwarder, or the raw-pointer twin of
    a smart pointer): its declarations and definitions go, with a TODO(handoff) comment right above them; its uses
    are renamed by the whole-word pass."""
    for old in aliases:
        o = re.escape(old)
        todo = r"(?:^[ \t]*// TODO\(handoff\)[^\n]*\n)?"
        # the type starts with a letter: a continuation line `   : name;` is no declaration
        var = (r"^[ \t]*(?:extern\s+|static\s+|inline\s+|const\s+)*[A-Za-z_][\w:<>]*[ \t]*[*&]*[ \t]*%s\b[ \t]*"
               r"(?:\[[^\]\n]*\])*[ \t]*(?:=[^;\n]*)?;[^\n]*\n" % o)
        fn = r"^[ \t]*(?:static\s+|inline\s+|__forceinline\s+)*[A-Za-z_][\w:<>]*[ \t]*[*&]*[ \t]*%s[ \t]*\([^)]*\)\s*\{[^{}]*\}[ \t]*\n" % o
        enumerator = r"^[ \t]*%s[ \t]*=[^,\n}]*,?[^\n]*\n" % o
        text, n = re.subn(todo + "(?:" + var + "|" + fn + "|" + enumerator + ")", "", text, flags=re.M)
        counts[old] += n
    return text


def add_enumerators(text, addenums, counts):
    """An addenum row's enumerator goes in as the enum's last line, unless the enum already has its name."""
    for r in addenums:
        name = r["new"].split("=")[0].strip()
        m = re.search(r"\benum\s+%s\s*\{([^}]*)\}" % re.escape(r["owner"]), text)
        if not m or re.search(r"\b%s\b" % re.escape(name), m.group(1)):
            continue
        body = m.group(1)
        indent = re.search(r"\n([ \t]+)\w", body)
        indent = indent.group(1) if indent else "    "
        body = body.rstrip()
        if body and not body.endswith(","):
            body += ","
        body += "\n%s%s,\n" % (indent, r["new"])
        text = text[:m.start(1)] + body + text[m.end(1):]
        counts[("addenum", r["new"])] += 1
    return text


# ---- the run


def word_set(files):
    """Identifiers in use: the code of src/ (not comments or strings) and the symbol column of checks/ tables."""
    words = collections.Counter()
    for p in files:
        t = read(p)
        if is_code(p):
            mk = mask_of(t)
            t = "".join(ch if mk[i] == 99 else " " for i, ch in enumerate(t))
        elif p.endswith(".tsv"):
            t = "\n".join(c for line in t.splitlines() if not line.startswith("#")
                          for c in line.split("\t") if " " not in c and "/" not in c)
        words.update(re.findall(r"\b%s\b" % IDENT, t))
    return words


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--diff", action="store_true", help="print the unified diff (implies --dry-run)")
    ap.add_argument("--placeholders", action="store_true")
    ap.add_argument("--map", default=MAP)
    ap.add_argument("--root", help="apply to a copy of the tree (its src/ and checks/) instead of this one")
    ap.add_argument("-v", "--verbose", action="store_true", help="list every unresolved site")
    a = ap.parse_args()

    a.dry_run = a.dry_run or a.diff
    if a.root:
        global ROOT
        ROOT = os.path.abspath(a.root)
    rows = load_map(a.map)
    files = tree_files()
    if a.placeholders:
        return placeholders(rows, files)

    words = word_set(files)
    decls = Decls(files)
    wholeword = {r["old"]: r["new"] for r in rows if r["kind"] in ("global", "enumerator", "function", "alias")}
    aliases = {r["old"]: r["new"] for r in rows if r["kind"] == "alias"}
    rewrites = {r["old"]: r["new"] for r in rows if r["kind"] == "rewrite"}
    addenums = [r for r in rows if r["kind"] == "addenum"]
    types = {r["old"]: r["new"] for r in rows if r["kind"] == "type"}
    fields = {(r["owner"], r["old"]): r["new"] for r in rows if r["kind"] == "field"}
    manual = [r for r in rows if r["kind"] not in ("global", "enumerator", "function", "type", "field", "alias", "rewrite", "addenum")]

    # consistency of the map itself
    problems = []
    olds = collections.Counter((r["kind"], r["owner"], r["old"]) for r in rows if r["kind"] != "constant")
    problems += [f"duplicate row for {k}" for k, n in olds.items() if n > 1]
    news = collections.defaultdict(list)
    for r in rows:
        if r["kind"] in ("global", "enumerator", "function", "type"):
            news[r["new"]].append(r["old"])
    problems += [f"several names map to {n}: {', '.join(o)}" for n, o in news.items() if len(set(o)) > 1]
    chain = set(wholeword) | set(types)
    problems += [f"{r['old']} -> {r['new']}: the new name is also renamed by the map" for r in rows
                 if r["kind"] in ("global", "enumerator", "function", "type") and r["new"] in chain and r["new"] != r["old"]]

    collisions = []
    for r in rows:
        if r["kind"] in ("global", "enumerator", "function", "type") and words.get(r["new"]) and r["new"] not in aliases.values():
            collisions.append(f"{r['kind']} {r['old']} -> {r['new']}: '{r['new']}' already occurs {words[r['new']]} times")
        elif r["kind"] == "field":
            members = decls.fields.get(r["owner"], {})
            if r["new"] in members:
                collisions.append(f"field {r['owner']}::{r['old']} -> {r['new']}: {r['owner']} already has {r['new']}")
    for (o1, f1), n1 in fields.items():
        for (o2, f2), n2 in fields.items():
            if o1 == o2 and f1 < f2 and n1 == n2:
                problems.append(f"{o1}: {f1} and {f2} both become {n1}")

    owners = {r["owner"] for r in rows if r["kind"] == "field"}
    resolver = Resolver(decls, set(types) | set(types.values()) | owners)
    type_only = type_only_names(types, files) if types else set()
    counts = collections.Counter()
    unresolved = []
    changed = 0
    for p in files:
        t = read(p)
        code_file = is_code(p)
        base = os.path.splitext(p)[0]
        header_code = [decls.headers[h] for h in (base + ".h",) if h in decls.headers and h != p]
        header_code += [c for h, c in decls.headers.items() if h != p and h != base + ".h"]
        n = t
        keep = None
        rel = os.path.relpath(p, ROOT).replace(os.sep, "/")
        if rel.startswith("checks/names/") and rel.endswith(".tsv"):
            keep = lambda ncols: ncols - 1 if ncols >= 5 else -1
        # rows this script added to provisional_names.tsv quote the old names on purpose
        held = []
        if rel == "checks/provisional_names.tsv":
            def hold(m):
                held.append(m.group(0))
                return "\x00%d\x00" % (len(held) - 1)
            n = re.sub(r"(?m)^[^\n]*\trename map \(was [^\n]*$", hold, n)
        n = field_pass(n, code_file, fields, decls, resolver, counts, unresolved, os.path.relpath(p, ROOT), header_code)
        if code_file:
            n = add_enumerators(n, addenums, counts)
            n = delete_aliases(n, aliases, counts)
            for old, new in rewrites.items():
                k = n.count(old)
                if k:
                    counts[old] += k
                    n = n.replace(old, new)
        n = whole_word_pass(n, wholeword, counts, keep)
        n = type_pass(n, code_file, types, counts, unresolved, os.path.relpath(p, ROOT), type_only)
        if held:
            n = re.sub("\x00(\\d+)\x00", lambda m: held[int(m.group(1))], n)
        if n != t:
            changed += 1
            if a.diff:
                import difflib
                rp = os.path.relpath(p, ROOT)
                sys.stdout.writelines(difflib.unified_diff(t.splitlines(True), n.splitlines(True), rp, rp, n=0))
            if not a.dry_run:
                write(p, n)

    # the gate names the original's globals by the Ghidra facts (the database's names) and checks/names/*.tsv: a
    # renamed global or function needs a names row, or the gate reports it as `?new`. A names row for the old name is
    # renamed by the pass; otherwise the rva comes from the facts' symbols.tsv (by the old name). src/ carries no
    # addresses: tools/quality/strip_address_comments.py moves a directory's `// rva` comments into checks/names.
    known = set()
    for path in glob.glob(os.path.join(ROOT, "checks", "names", "*.tsv")):
        for line in read(path).splitlines():
            r = line.split("\t")
            if len(r) >= 3 and not line.startswith("#"):
                known.add(r[2])
    facts = {}
    sym = os.path.join(ROOT, "build", "gog", "ghidra", "facts", "symbols.tsv")
    for line in read(sym).splitlines():
        r = line.split("\t")
        if len(r) >= 3 and not line.startswith("#") and r[0][:1] != "-":
            facts.setdefault(r[2], r[0])
    name_rows, no_rva = [], []
    for r in rows:
        if r["kind"] not in ("global", "function", "alias") or not re.fullmatch(IDENT, r["new"]):
            continue
        if r["new"] in known or r["old"] in known:
            continue  # a names row has it already (the old name's row is renamed by the pass)
        rva = facts.get(r["old"])
        if rva is None:
            if r["kind"] != "alias" and not re.fullmatch(r"[A-Z]+_\w+", r["old"]):
                no_rva.append(r["old"])
            continue
        kind = "func" if r["kind"] == "function" else "data"
        name_rows.append(f"{rva}\t{kind}\t{r['new']}\trename map (checks/rename/shared.tsv)\t{r['old']}\n")
    names_out = os.path.join(ROOT, "checks", "names", "rename.tsv")
    if name_rows and not a.dry_run:
        head = "" if os.path.exists(names_out) else \
            "# Names given by the shared rename map (tools/quality/apply_renames.py).\n# rva\tkind\tname\tevidence\told name\n"
        write(names_out, read(names_out) + head + "".join(name_rows))
    print(f"names rows {'to add' if a.dry_run else 'added'} to checks/names/rename.tsv (for the gate): {len(name_rows)}"
          + (f"; no rva found for: {', '.join(no_rva)}" if no_rva else ""))

    # the thin rows' names go to checks/provisional_names.tsv (name, file, why)
    thin = [r for r in rows if r["conf"] == "thin" and r["kind"] in ("type", "field", "enumerator", "global", "function")]
    prov = os.path.join(ROOT, "checks", "provisional_names.tsv")
    have = {line.split("\t")[0] for line in read(prov).splitlines()}
    home = {"global": "game/GameGlobals.h", "function": "(see evidence)"}
    add = []
    for r in thin:
        name = f"{r['owner']}::{r['new']}" if r["kind"] == "field" else r["new"]
        if r["kind"] == "field":
            name = f"{next((x['new'] for x in rows if x['kind'] == 'type' and x['old'] == r['owner']), r['owner'])}::{r['new']}"
        if name not in have:
            add.append(f"{name}\t{home.get(r['kind'], 'game/GameTypes.h')}\trename map (was {r['old']}): {r['evidence']}\n")
    if add and not a.dry_run:
        t = read(prov)
        write(prov, t + ("" if t.endswith("\n") else "\n") + "".join(add))
    print(f"thin names {'to add' if a.dry_run else 'added'} to checks/provisional_names.tsv: {len(add)}")

    # report
    print(f"map: {len(rows)} rows ({', '.join(f'{k} {v}' for k, v in sorted(collections.Counter(r['kind'] for r in rows).items()))})")
    print(f"files {'that would change' if a.dry_run else 'changed'}: {changed} of {len(files)}")
    print(f"replacements: {sum(counts.values())}")
    if types:
        print(f"types replaced whole-word (never spelled as a variable or member): {len(type_only)} of {len(types)}; "
              f"by context: {', '.join(sorted(set(types) - type_only))}")
    zero = []
    for r in rows:
        if r["kind"] == "field":
            c = counts[(r["owner"], r["old"])]
        elif r["kind"] == "addenum":
            c = counts[("addenum", r["new"])]
        elif r["kind"] in ("global", "enumerator", "function", "type", "alias", "rewrite"):
            c = counts[r["old"]]
        else:
            continue
        if a.verbose or c == 0:
            pass
        if c == 0:
            zero.append(r)
    if a.verbose:
        for r in rows:
            c = counts[(r["owner"], r["old"])] if r["kind"] == "field" else counts[r["old"]]
            print(f"  {c:5d}  {r['kind']:<10} {(r['owner'] + '::') if r['owner'] and r['kind'] == 'field' else ''}{r['old']} -> {r['new']}")
    print(f"rows with no site: {len(zero)}" + (": " + ", ".join(r["old"] for r in zero) if zero else ""))
    print(f"map problems: {len(problems)}")
    for x in problems:
        print("  " + x)
    print(f"collisions (new name already in the tree): {len(collisions)}")
    for x in collisions:
        print("  " + x)
    by = collections.Counter(u[2] for u in unresolved)
    print(f"unresolved sites (manual): {len(unresolved)}" + (": " + ", ".join(f"{k} {v}" for k, v in by.most_common()) if by else ""))
    if a.verbose:
        for f, l, nme in unresolved:
            print(f"  {f}:{l}: {nme}")
    print(f"not applied (constants and other additions, see README): {len(manual)}")
    return 1 if collisions or problems else 0


PLACEHOLDER = re.compile(r"((?<![Ss])(?i:unk)|^field_|^gap|^g_struct|^k[A-Z]|^FUN_)")


def placeholders(rows, files):
    """Placeholder names declared in the shared vocabulary, and how many the map renames."""
    types_h = read(os.path.join(ROOT, "src", "game", "GameTypes.h"))
    glob_h = read(os.path.join(ROOT, "src", "game", "GameGlobals.h"))
    strip = lambda t: re.sub(r"//[^\n]*", "", re.sub(r"/\*.*?\*/", "", t, flags=re.S))
    types_h, glob_h = strip(types_h), strip(glob_h)
    found = []
    for m in re.finditer(r"enum\s*(\w*)\s*\{(.*?)\}", types_h, re.S):
        for e in re.finditer(r"(\w+)\s*=", m.group(2)):
            found.append(("enumerator", m.group(1), e.group(1)))
    for m in re.finditer(r"(struct|union)\s+(\w+)\s*\{(.*?)\n\};", types_h, re.S):
        found.append(("type", "", m.group(2)))
        for f in re.finditer(r"([\w ]+?)\s+\**(\w+)(\[[^\]]*\])*\s*;", m.group(3)):
            found.append(("field", m.group(2), f.group(2)))
    for m in re.finditer(r"^extern\s+[^;(]*?\b(\w+)\s*(\[[^;]*\])*\s*;", glob_h, re.M):
        found.append(("global", "", m.group(1)))
    ph = [f for f in found if PLACEHOLDER.search(f[2]) or (f[0] == "type" and f[2][0].islower())]
    mapped = {(r["kind"], r["owner"] if r["kind"] == "field" else "", r["old"]) for r in rows}
    mapped_e = {r["old"] for r in rows if r["kind"] == "enumerator"}
    cov = [f for f in ph if (f[0], f[1] if f[0] == "field" else "", f[2]) in mapped or (f[0] == "enumerator" and f[2] in mapped_e)]
    by = collections.Counter(f[0] for f in ph)
    byc = collections.Counter(f[0] for f in cov)
    print("placeholders in game/GameTypes.h + game/GameGlobals.h, and covered by the map:")
    for k in sorted(by):
        print(f"  {k:<11} {by[k]:4d}  covered {byc[k]:4d}")
    print(f"  {'total':<11} {len(ph):4d}  covered {len(cov):4d}")
    left = [f for f in ph if f not in cov]
    if left:
        print("not covered: " + ", ".join((f[1] + "::" if f[0] == "field" else "") + f[2] for f in left))
    return 0


if __name__ == "__main__":
    sys.exit(main())
