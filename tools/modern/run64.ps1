# Crash-hunting runs of build/run64/pirates64.exe under cdb, out of the user's way (lead's rule, 2026-11-13):
#  - the game gets /headlesstest (platform/Application.h): a windowed device in a window that is never shown or
#    activated, no single-instance check, no cursor clipping, no Num Lock toggling;
#  - windowed 640 x 480 in Config.ini too (the run directory's, where the modern build looks first, and the
#    My Games one), so nothing changes the display mode even without the switch;
#  - cdb runs in this console (no window of its own), from build/run64 (junctions to the repo's Assets and custom;
#    nothing is written into the install);
#  - killed in a finally after -Seconds; no process is left behind; the foreground window is compared before and
#    after, and a change is reported.
# (A desktop of its own was tried first: D3D9 CreateDevice fails there, WinMain returns -1.)
# Writes build/run64/cdb.log: the first access violation, illegal instruction, fail-fast, break or C++ exception with
# registers and a symbolised stack, or the exit.
# -Commands: more cdb commands (breakpoints) before the program runs, one per element.
# The run folder is build/run64, a working copy: the exe, its PDB, the DLLs and miles9\ are copied from -BuildDir
# (python build.py --dev -p x64's output) before each run; Assets and custom are junctions. The user's own folder
# (build\msbuild\x64\Release, his Config.ini and saves) is never written. No run starts while a pirates64.exe this
# script did not start is running: it waits for it (-WaitSeconds), then gives up.
param([int]$Seconds = 60, [string]$Exe = 'pirates64.exe', [string]$GameArgs = '', [string[]]$Commands = @(),
      [string]$BuildDir = '', [int]$WaitSeconds = 600, [string]$CommandsFile = '', [switch]$NoCopy,
      [switch]$Movies, [string]$Size = '640x480')
# -CommandsFile: cdb commands from a file, one per line (for callers that cannot pass an array).
if ($CommandsFile -ne '') { $Commands += @(Get-Content $CommandsFile) }
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
if ($BuildDir -eq '') { $BuildDir = Join-Path $root 'build\msbuild\x64\Release' }
$run = Join-Path $root 'build\run64'
New-Item -ItemType Directory -Force $run | Out-Null
$name0 = $Exe -replace '\.exe$', ''
for ($waited = 0; @(Get-Process -Name $name0 -ErrorAction SilentlyContinue).Count -gt 0; $waited += 5) {
    if ($waited -ge $WaitSeconds) { throw "a $Exe is running (not this script's): not starting a test run" }
    Start-Sleep 5
}
if (-not $NoCopy) { foreach ($f in @($Exe, ($name0 + '.pdb')) + @(Get-ChildItem $BuildDir -Filter *.dll | ForEach-Object Name)) {
    Copy-Item (Join-Path $BuildDir $f) $run -Force
}
if (Test-Path (Join-Path $BuildDir 'miles9')) { Copy-Item (Join-Path $BuildDir 'miles9') $run -Recurse -Force } }
foreach ($j in 'Assets', 'custom') {
    if (-not (Test-Path (Join-Path $run $j))) { cmd /c mklink /J (Join-Path $run $j) (Join-Path $root $j) | Out-Null }
}
$cdb = 'D:\Windows Kits\10\Debuggers\x64\cdb.exe'
$log = Join-Path $run 'cdb.log'
$script = Join-Path $run 'cdb.txt'

$config = @('[User Settings]', 'FullScreen=0', 'WindowMode=0', 'ClipCursor=0', ('WindowWidth=' + $Size.Split('x')[0]), ('WindowHeight=' + $Size.Split('x')[1]),
            'SkipIntro=1', 'SkipMovie=1', 'Remarks=1')
# -Size WxH: the window's client size (640x480 by default).
# -Movies: the intro and the movies play (they are skipped otherwise, for speed).
if ($Movies) { $config = $config | Where-Object { $_ -notmatch '^Skip(Intro|Movie)=' } }
$userDir = Join-Path ([Environment]::GetFolderPath('MyDocuments')) ('My Games\' + (Split-Path $run -Leaf))
New-Item -ItemType Directory -Force $userDir | Out-Null
$config | Set-Content -Encoding ascii (Join-Path $userDir 'Config.ini')
$config | Set-Content -Encoding ascii (Join-Path $run 'Config.ini')

Remove-Item $log -ErrorAction SilentlyContinue
$onStop = 'r; kpn 40; q'
@(
    '.lines -e',
    "sxe -c `"$onStop`" av",
    "sxe -c `"$onStop`" c000001d",
    "sxe -c `"$onStop`" c0000409",
    "sxe -c `"$onStop`" bpe",
    "sxe -c `"$onStop`" eh",
    'sxi ld') + $Commands + @(
    'g',
    'kpn 40',
    'q'
) | Set-Content -Encoding ascii $script

if (-not ('PiratesRun.Fg' -as [type])) {
    Add-Type -Namespace PiratesRun -Name Fg -MemberDefinition @'
[DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
'@
}
$fgBefore = [PiratesRun.Fg]::GetForegroundWindow()
$name = $Exe -replace '\.exe$', ''
$p = $null
$started = Get-Date
try {
    $p = Start-Process -FilePath $cdb -WorkingDirectory $run -PassThru -NoNewWindow `
        -RedirectStandardOutput (Join-Path $run 'cdb.out') `
        -ArgumentList @('-logo', "`"$log`"", '-G', '-y', "`"$run`"", '-cf', "`"$script`"", "`"$run\$Exe`"",
                        '/headlesstest', $GameArgs)
    if (-not $p.WaitForExit($Seconds * 1000)) {
        Add-Content $log "`n*** killed after $Seconds s (still running)"
    }
} finally {
    if ($p -ne $null -and -not $p.HasExited) { $p | Stop-Process -Force }
    # The debuggee outlives cdb for a moment: wait until no copy from the run directory is left.
    for ($i = 0; $i -lt 50; $i++) {
        $left = @(Get-Process -Name $name -ErrorAction SilentlyContinue |
            Where-Object { $_.Path -like "$run*" })
        if ($left.Count -eq 0) { break }
        $left | Stop-Process -Force -ErrorAction SilentlyContinue
        Start-Sleep -Milliseconds 100
    }
}
$fgAfter = [PiratesRun.Fg]::GetForegroundWindow()
if ($fgAfter -ne $fgBefore) { Write-Output "*** the foreground window changed during the run ($fgBefore -> $fgAfter)" }
Get-Content $log | Select-String -NotMatch '^(ModLoad|Symbol search|Executable search|\*\*\* WARNING|\s+---->|\s+[A-Za-z]+ : |>>>>|\*\*\*\*\*|NatVis)' |
    Select-Object -Last 60
