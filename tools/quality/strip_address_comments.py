"""Move the `// rva` comments on declarations into checks/names, then strip them (STYLE.md: no addresses in src/).

    python tools/quality/strip_address_comments.py src/sailing src/battle --dry-run
    python tools/quality/strip_address_comments.py src/sailing src/battle

A declaration line `extern int g_x;  // 4b9994: what it is` becomes `extern int g_x;  // what it is` (the comment
goes when nothing is left). The rva goes to checks/names/addresses.tsv unless a names row already ties that rva to
the declared name (plain or decorated). A names row that ties the rva to another name is reported and the line is
left alone: one of the two names is stale and needs a decision.
"""
import argparse
import glob
import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
NAMES_DIR = os.path.join(ROOT, "checks", "names")
OUT = os.path.join(NAMES_DIR, "addresses.tsv")
LINE = re.compile(r"^(?P<code>[^/\n]*?;)(?P<ws>[ \t]*)//[ \t]*(?:0x)?(?P<rva>[0-9a-f]{6})\b[ \t]*:?[ \t]*(?P<rest>[^\r\n]*)")
FUNC_POINTER = re.compile(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)\s*\(")  # `void (*g_x)(int);` declares g_x
DECLARED = re.compile(r"\b([A-Za-z_]\w*)\s*(?:\([^;]*\)\s*(?:const\s*)?)?(?:\[[^\]]*\]\s*)*(?:=[^;]*)?;")


def read(p):
    with open(p, encoding="utf-8", errors="surrogateescape", newline="") as f:
        return f.read()


def write(p, t):
    with open(p, "w", encoding="utf-8", errors="surrogateescape", newline="") as f:
        f.write(t)


def bare(name):
    """`?g_x@@3HA` -> `g_x`; plain names unchanged."""
    m = re.match(r"\?([A-Za-z_]\w*)@", name)
    return m.group(1) if m else name


def names_by_rva():
    rows = {}
    for p in glob.glob(os.path.join(NAMES_DIR, "*.tsv")):
        for line in read(p).splitlines():
            r = line.split("\t")
            if line.startswith("#") or len(r) < 3:
                continue
            rows.setdefault(r[0].lower().lstrip("0"), set()).add(bare(r[2]))
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("dirs", nargs="+")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args()
    known = names_by_rva()
    added, stripped, conflicts = [], 0, []
    for d in a.dirs:
        for p in sorted(glob.glob(os.path.join(ROOT, d, "**", "*.*"), recursive=True)):
            if not p.endswith((".h", ".cpp", ".inl")):
                continue
            t = read(p)
            out = []
            changed = False
            for line in t.splitlines(True):
                m = LINE.match(line)
                decl = m and (FUNC_POINTER.findall(m.group("code")) or DECLARED.findall(m.group("code")))
                if not decl:
                    out.append(line)
                    continue
                name, rva = decl[-1], m.group("rva").lstrip("0")
                have = known.get(rva, set())
                rel = os.path.relpath(p, ROOT).replace(os.sep, "/")
                if have and name not in have:
                    conflicts.append(f"{rel}: {name} at {rva}, checks/names has {', '.join(sorted(have))}")
                    out.append(line)
                    continue
                if not have:
                    kind = "func" if "(" in m.group("code") else "data"
                    added.append(f"{rva}\t{kind}\t{name}\tthe address comment on its declaration ({rel})\t\n")
                    known.setdefault(rva, set()).add(name)
                eol = line[len(line.rstrip("\r\n")):]
                rest = m.group("rest").rstrip()
                line = m.group("code") + (m.group("ws") + "// " + rest if rest else "") + eol
                out.append(line)
                stripped += 1
                changed = True
            if changed and not a.dry_run:
                write(p, "".join(out))
    if added and not a.dry_run:
        head = "" if os.path.exists(OUT) else \
            "# Addresses moved out of declaration comments (tools/quality/strip_address_comments.py).\n" \
            "# rva\tkind\tname\tevidence\told name\n"
        write(OUT, (read(OUT) if os.path.exists(OUT) else "") + head + "".join(added))
    print(f"comments stripped: {stripped}; names rows added to checks/names/addresses.tsv: {len(added)}")
    for c in conflicts:
        print("conflict (left alone):", c)
    return 1 if conflicts else 0


if __name__ == "__main__":
    sys.exit(main())
