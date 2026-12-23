#ifndef PLATFORM_WINMAIN_H
#define PLATFORM_WINMAIN_H

#include <NiCamera.h>
#include <NiNode.h>

#include "core/AssetIndex.h"
#include "core/IniFile.h"
#include "core/String.h"
#include "game/GameGlobals.h"
#include "game/GameTypes.h"
#include "platform/Application.h"

// The program: WinMain, the start-up and shut-down of the engine, the settings file (Config.ini) and the game's
// application object.

// The shortest frame of sailing, the sea battle and the duel, in ms (the frame limiters wait out the rest).
const int FRAME_MS = 31;

// The game's application: the frame loop runs inside Idle, which returns only when the game ends.
class PiratesApp : public GameApp {
public:
    virtual ~PiratesApp() {
        Quit(0);
    }
    virtual bool Idle();
    virtual bool HandleMessage(LRESULT* result, HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    // Losing and regaining the window pauses and resumes the game and its sound.
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void OnSessionLogoff();
    virtual void OnSessionLogon();
};

extern PiratesApp g_app;
void LoadConfigFile(const char* fileName);
void WriteConfigFile(const char* fileName);
DWORD WINAPI WatchdogThreadFunc(LPVOID context);
void LoadWaitCursor();
// Makes the renderer, the scene roots and cameras, the fonts and the shared scene objects. False (after a message
// box) when Direct3D cannot be started.
bool InitEngine(HWND hWnd, int width, int height, bool fullscreen, bool lockableBackBuffer);
// Undoes InitEngine, and stops the sound.
void ShutdownEngine();
// The options screen's resolution switch: the window, the interface camera and the device.
void SetResolution(int width, int height);
// Deletes the cached text drawings not drawn since the last call and marks the rest unused.
void PurgeTextCache();
// Appends the local date and time of the file time to buffer (a static buffer for NULL), which it returns.
char* FormatFileTime(const FILETIME* time, char* buffer);
// Copies the four volume settings into the audio system's volume channels.
void ApplyVolumeSettings();
void SetAudio3DDriver(String name);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);

enum {
    // The window when Config.ini sets no width (the file is then written again after a benchmark), and with /SAFEMODE.
    DEFAULT_WINDOW_WIDTH = 800,
    DEFAULT_WINDOW_HEIGHT = 600,
    // DirectX 9.0c, as GetDirectXVersion reports it.
    DIRECTX_VERSION_9_0C = 0x90003,
    // The watchdog thread wakes this often and reports a wake this much later than that.
    WATCHDOG_PERIOD_MS = 10,
    WATCHDOG_LATE_MS = 20,
    WATCHDOG_WARNING_CAPACITY = 100,
    // g_hudModelCount while OnActivate draws its black quad.
    BLANK_SCREEN_HUD_LAYER = 200,
};

// This unit's globals.
extern char g_windowTitle[];  // "Sid Meier's ~ Pirates!"
extern String g_audio3DDriverName;  // Config.ini's "3DAudioDriver"
extern String g_versionText;  // the executable's version as text, copied by WinMain
extern String g_commandLineSaveFile;  // the saved game named by /FXSLOAD=
extern int g_interfaceCameraDistance;  // the interface camera's distance from its plane (640)
extern FILETIME g_exeFileTime;  // the executable's last write time
extern int g_watchdogLateMsTotal;
extern DWORD g_recentWatchdogWarnings[WATCHDOG_WARNING_CAPACITY];
extern int g_heapCheck;  // Config.ini's "HeapCheck", read and not used here
extern char g_bDisableShadersActive;  // g_bDisableShaders as InitEngine found it
extern bool g_bPausedBeforeDeactivate;  // GF_Paused as OnDeactivate found it
extern FFont* g_pWorldTextFont;  // DrawWorldText's font (set with g_pCurrentFont to g_pDefaultFont)

#endif
