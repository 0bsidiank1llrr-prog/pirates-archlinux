#!/usr/bin/env bash
# Capture and diff every view (or the ones given) on both sides: the original and ours via DXVK, the game clock
# pinned. Logs to build/render_oracle/run_all.log, diffs to build/render_oracle/diff_<view>.txt, PNGs via snapshot.py.
#   bash tools/render_oracle/run_all.sh [view ...]
cd "$(dirname "$0")/../.." || exit 1
views="$*"
[ -z "$views" ] && views="sailing_town open_sea townmenu tavern shipwright governor merchant mainmenu landbattle shipbattle duel dance sneak"
log=build/render_oracle/run_all.log
: > "$log"
for v in $views; do
    echo "=== $v original" >> "$log"
    python tools/render_oracle/capture.py original "$v" --timeout 180 2>&1 | grep -E "clock|ShowMessageBox|answered|entered \(|fault|\"frames\"|seconds" >> "$log"
    echo "=== $v ours" >> "$log"
    python tools/render_oracle/capture.py ours "$v" --dxvk --timeout 180 2>&1 | grep -E "\"frames\"|seconds|killed|settle" >> "$log"
    python tools/render_oracle/diff.py "$v" --ours ours_dxvk > "build/render_oracle/diff_$v.txt" 2>&1
    for s in original ours_dxvk; do
        python tools/render_oracle/snapshot.py "$v" --side "$s" --timeout 200 2>&1 | tail -1 | grep -o "'visible_window': [^,]*\|'png': [^}]*" >> "$log"
    done
    echo "=== $v done" >> "$log"
done
echo "=== all done" >> "$log"
