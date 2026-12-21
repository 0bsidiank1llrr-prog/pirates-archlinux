#!/usr/bin/env python3
"""A PNG of the last frame of the original's capture, replayed off-screen by apitrace's 32-bit d3dretrace.

    python tools/render_oracle/snapshot.py <view> [--side original] [--call N]

d3dretrace runs with --headless and under tools/oracle/dbg.py with the original's desktop guards (dump.Run's hooks:
every top-level window created off-screen with WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, ShowWindow forced to
SW_SHOWNOACTIVATE, MoveWindow / SetWindowPos kept off-screen and never activating, SetForegroundWindow and the
display-mode / input calls skipped, Direct3D devices forced windowed; CreateWindowExW added here). While it runs a
watchdog enumerates the replay's windows and kills it at once if one is visible inside the virtual screen. The
32-bit replayer reads 32-bit traces, i.e. the original's (ours are 64-bit: the 64-bit d3dretrace is not run).
Output: build/render_oracle/traces/<view>/<side>.png (the frame ending at the last Present, or --call).
"""
import argparse
import ctypes
import ctypes.wintypes as wt
import glob
import os
import shutil
import sys
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'oracle'))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
import dbg  # noqa: E402
import dump  # noqa: E402
import d3dtrace  # noqa: E402
from capture import TRACES, APITRACE, foreground  # noqa: E402

u32 = ctypes.WinDLL('user32', use_last_error=True)
WNDENUMPROC = ctypes.WINFUNCTYPE(wt.BOOL, wt.HWND, wt.LPARAM)


def visible_windows(pid):
    """The process's visible top-level windows that intersect the virtual screen."""
    sx, sy = u32.GetSystemMetrics(76), u32.GetSystemMetrics(77)
    sw, sh = u32.GetSystemMetrics(78), u32.GetSystemMetrics(79)
    out = []

    def cb(hwnd, _):
        p = wt.DWORD()
        u32.GetWindowThreadProcessId(hwnd, ctypes.byref(p))
        if p.value == pid and u32.IsWindowVisible(hwnd):
            r = wt.RECT()
            u32.GetWindowRect(hwnd, ctypes.byref(r))
            if r.right > sx and r.bottom > sy and r.left < sx + sw and r.top < sy + sh:
                out.append((hwnd, (r.left, r.top, r.right, r.bottom)))
        return True
    u32.EnumWindows(WNDENUMPROC(cb), 0)
    return out


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('view')
    p.add_argument('--side', default='original')
    p.add_argument('--call', type=int, help='the call to snapshot (default: the last Present)')
    p.add_argument('--timeout', type=float, default=300)
    a = p.parse_args()
    trace = os.path.join(TRACES, a.view, a.side + '.trace')
    t = d3dtrace.Trace.load(trace, blobs=False)
    call = a.call or t.frames[-1][1]
    out_dir = os.path.join(TRACES, a.view, 'snap_tmp')
    shutil.rmtree(out_dir, ignore_errors=True)
    os.makedirs(out_dir)
    retrace = os.path.join(APITRACE, 'win32', 'bin', 'd3dretrace.exe')
    args = '--headless -s "%s" -S %d "%s"' % (os.path.join(out_dir, 'snap'), call, trace)

    # dump.Run's guard handlers, without its game-specific breakpoints.
    g = object.__new__(dump.Run)
    g.forced, g.events, g.meta, g.t0, g.log_fn = {}, [], {}, time.time(), (lambda s: print(s, flush=True))
    # d3dretrace is a console program: no console window either (dbg.Debugger.start reads this flag word).
    dbg.DEBUG_ONLY_THIS_PROCESS = 0x2 | 0x08000000  # | CREATE_NO_WINDOW
    d = dbg.Debugger(retrace, args, out_dir, log=g.log_fn, desktop=None)

    def on_load(dd, name, base):
        g._on_load_dll(dd, name, base)
        if name == 'user32.dll':
            w = dd.export_address(base, 'CreateWindowExW')
            if w:
                dd.bp(w, g._create_window)
    d.on_load_dll = on_load
    fg = foreground()
    state = {'visible': None}

    def watchdog():
        while not d.done and d.exit_code is None:
            if d.pid:
                v = visible_windows(d.pid)
                if v:
                    state['visible'] = v
                    d.stop('a window became visible on the screen')
                    return
            time.sleep(0.02)
    threading.Thread(target=watchdog, daemon=True).start()
    result = d.run(timeout=a.timeout)
    after = foreground()
    pngs = sorted(glob.glob(os.path.join(out_dir, '*.png')))
    target = os.path.join(TRACES, a.view, a.side + '.png')
    if pngs and not state['visible']:
        shutil.copyfile(pngs[-1], target)
    shutil.rmtree(out_dir, ignore_errors=True)
    print({'result': result, 'exit_code': d.exit_code, 'fault': d.fault, 'forced': g.forced,
           'visible_window': state['visible'], 'foreground_changed': after[0] != fg[0],
           'foreground_pids': (fg[1], after[1]), 'replay_pid': d.pid,
           'png': target if pngs and not state['visible'] else None})


if __name__ == '__main__':
    main()
