"""Every source file under src/ through the gate, and the debt list.

Runs tools/gate/tucheck.py on each .cpp that has claims (rows in checks/claims/<unit>.tsv name their
file), several at a time, then writes build/gate/debt.txt: per file, every function that is not
identical or match (and not on checks/known_different.tsv), with what differs, and files that do
not compile. Ends with tools/gate/progress.py's count.

Usage: python tools/gate/gateall.py [-j N] [substring of a path ...]
"""
import concurrent.futures, glob, os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'pirlib'))
import paths


def run(src):
    r = subprocess.run([sys.executable, os.path.join(HERE, 'tucheck.py'), src], capture_output=True, text=True, cwd=paths.ROOT)
    return src, r.returncode, r.stdout + r.stderr


def main():
    args = sys.argv[1:]
    j = int(args[args.index('-j') + 1]) if '-j' in args else 6
    subs = [a for i, a in enumerate(args) if not a.startswith('-') and (i == 0 or args[i - 1] != '-j')]
    files = sorted(glob.glob(os.path.join(paths.SRC, '**', '*.cpp'), recursive=True))
    files = [f for f in files if os.path.basename(f) not in ('scaffold.cpp', 'cpu_gate.cpp', 'EvalTimelock.cpp')]
    if subs:
        files = [f for f in files if any(s.replace('/', os.sep) in f for s in subs)]
    known = set()
    kd = os.path.join(paths.ROOT, 'checks', 'known_different.tsv')
    if os.path.exists(kd):
        known = {l.split('\t')[0] for l in open(kd, encoding='utf-8') if not l.startswith('#') and l.strip()}
    debt, broken = [], []
    with concurrent.futures.ThreadPoolExecutor(j) as ex:
        for src, rc, out in ex.map(run, files):
            rel = os.path.relpath(src, paths.ROOT).replace('\\', '/')
            lines = out.splitlines()
            if rc:
                broken.append(rel)
                debt.append('%s  DOES NOT COMPILE' % rel)
                debt += ['    ' + l[-200:] for l in lines if ': error' in l][:12]
                continue
            rows = []
            for l in lines:
                p = l.split()
                if len(p) >= 3 and p[2] in ('open', 'unclaimed') and p[0] not in known:
                    rows.append('    ' + l.rstrip())
                elif len(p) >= 2 and p[1] == 'unclaimed' and p[0] not in known:
                    rows.append('    ' + l.rstrip())
            if rows:
                debt.append('%s  %s' % (rel, lines[-1] if lines else ''))
                debt += rows
    out = os.path.join(paths.BUILD, 'gate')
    os.makedirs(out, exist_ok=True)
    with open(os.path.join(out, 'debt.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(debt) + '\n')
    print('%d files, %d do not compile, %d debt lines -> %s' % (len(files), len(broken), len(debt), os.path.join(out, 'debt.txt')))
    subprocess.run([sys.executable, os.path.join(HERE, 'progress.py')], cwd=paths.ROOT)


if __name__ == '__main__':
    main()
