#!/usr/bin/env python3
"""Frame cost of two builds of ours: the same headless view, no debugger, the clocks NOT pinned.

    python tools/render_oracle/fpspeed.py <exe dir> [<exe dir> ...] [--view duel|sailing] [--seconds 60]

Each build runs from build/render_oracle/RenderOraclePerf (a copy of the exe directory; the user's detail settings,
1024 x 768 windowed, /headlesstest: no window is shown) with a key script that walks into the view (duel: the developer
duel with its menus answered by Enter; sailing: the quick start). After a warm-up, RenderFrames are counted through
g_inputLogTimerCounter (advanced once per frame by UpdateInputLogTime; its address from the build's PDB) and the
process's CPU time is taken from GetProcessTimes, over the same wall-clock window. The game paces its frames
(FRAME_MS), so with a fast machine both builds may reach the cap: then the CPU time is the measure.
"""
import argparse
import ctypes
import ctypes.wintypes as wt
import os
import re
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import capture  # noqa: E402

PERF_DIR = os.path.join(capture.OUT, 'RenderOraclePerf')
k32 = ctypes.WinDLL('kernel32', use_last_error=True)
k32.OpenProcess.restype = wt.HANDLE
k32.ReadProcessMemory.argtypes = [wt.HANDLE, ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t,
                                  ctypes.POINTER(ctypes.c_size_t)]
k32.GetProcessTimes.argtypes = [wt.HANDLE] + [ctypes.POINTER(wt.FILETIME)] * 4
SCRIPTS = {
    'duel': ('duel', '8000 key down\n+400 key enter\n' + '+1500 key enter\n' * 8),
    'sailing': ('quickstart', '8000 key down\n+400 key enter\n'),
}


def symbol_address(exe, name):
    r = subprocess.run([capture.CDB, '-z', exe, '-y', os.path.dirname(exe), '-c', 'x pirates64!%s; q' % name],
                       capture_output=True, text=True, errors='replace')
    m = re.search(r'([0-9a-f]{8})`([0-9a-f]{8}) pirates64!%s\b' % name, r.stdout)
    return int(m.group(1) + m.group(2), 16) if m else None


def cpu_seconds(h):
    c, e, kt, ut = wt.FILETIME(), wt.FILETIME(), wt.FILETIME(), wt.FILETIME()
    k32.GetProcessTimes(h, ctypes.byref(c), ctypes.byref(e), ctypes.byref(kt), ctypes.byref(ut))
    def ft(f):
        return (f.dwHighDateTime << 32 | f.dwLowDateTime) / 1e7
    return ft(kt) + ft(ut)


def read_u32(h, addr):
    buf = ctypes.c_uint32()
    n = ctypes.c_size_t()
    k32.ReadProcessMemory(h, ctypes.c_void_p(addr), ctypes.byref(buf), 4, ctypes.byref(n))
    return buf.value


def run(exe_dir, view, seconds, warm):
    os.makedirs(PERF_DIR, exist_ok=True)
    for n in os.listdir(exe_dir):
        p = os.path.join(exe_dir, n)
        if os.path.isfile(p) and (n.lower().endswith(('.dll', '.exe', '.pdb'))):
            shutil.copyfile(p, os.path.join(PERF_DIR, n))
    if os.path.isdir(os.path.join(exe_dir, 'miles9')):
        shutil.copytree(os.path.join(exe_dir, 'miles9'), os.path.join(PERF_DIR, 'miles9'), dirs_exist_ok=True)
    for name in ('Assets', 'custom'):
        capture.junction(os.path.join(PERF_DIR, name), os.path.join(capture.ROOT, name))
    capture.write_config(PERF_DIR, ours=True)
    mode, script = SCRIPTS[view]
    with open(os.path.join(PERF_DIR, 'perf.txt'), 'w') as f:
        f.write(script)
    exe = os.path.join(PERF_DIR, 'pirates64.exe')
    addr = symbol_address(exe, 'g_inputLogTimerCounter')
    p = subprocess.Popen([exe, '/headlesstest', '/mode=' + mode, '/script=perf.txt'], cwd=PERF_DIR,
                         stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, creationflags=0x08000000)
    h = k32.OpenProcess(0x0410, False, p.pid)  # PROCESS_QUERY_INFORMATION | PROCESS_VM_READ
    try:
        time.sleep(warm)
        f0, c0, t0 = read_u32(h, addr), cpu_seconds(h), time.time()
        time.sleep(seconds)
        f1, c1, t1 = read_u32(h, addr), cpu_seconds(h), time.time()
    finally:
        p.kill()
        p.wait(10)
        k32.CloseHandle(h)
    return f1 - f0, c1 - c0, t1 - t0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('dirs', nargs='+')
    ap.add_argument('--view', default='duel', choices=sorted(SCRIPTS))
    ap.add_argument('--seconds', type=float, default=60)
    ap.add_argument('--warm', type=float, default=25)
    a = ap.parse_args()
    capture.wait_for_user(1800)
    for d in a.dirs:
        frames, cpu, wall = run(d, a.view, a.seconds, a.warm)
        print('%-45s %s: %d frames in %.1f s (%.1f fps), CPU %.1f s (%.2f ms CPU per frame)'
              % (d, a.view, frames, wall, frames / wall, cpu, 1000.0 * cpu / max(frames, 1)), flush=True)


if __name__ == '__main__':
    main()
