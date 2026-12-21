#ifndef PLATFORM_APPLICATION_H
#define PLATFORM_APPLICATION_H

#include "core/String.h"
#include "game/GameTypes.h"
#include "platform/AccessibilityKeys.h"
#include "platform/FileVersion.h"

// The mutex that keeps a second instance from starting; closed with the application.
struct InstanceMutex {
    InstanceMutex() : handle(NULL) {
    }
    ~InstanceMutex() {
        if (handle != NULL) {
            CloseHandle(handle);
        }
    }

    HANDLE handle;
};

// The application: one window and its message loop. The game derives PiratesApp (platform/WinMain.h) from it; its one
// object is g_app, and g_pApp points at it while the window exists.
class GameApp {
public:
    GameApp()
        : m_bActive(false), m_bQuitting(false), m_bLoggedOff(false), m_windowStyle(0), m_windowExStyle(0),
          m_hInstance(NULL), m_hWtsApi(NULL), m_hWnd(NULL) {
    }
    // Quits if the loop has not, then gives the user back the mouse-keys and sticky-keys settings.
    virtual ~GameApp();
    // Runs when no message is waiting; false ends the message loop (the base returns true).
    virtual bool Idle() {
        return true;
    }
    // Sees every window message before the window procedure; true when handled, with *result the answer.
    virtual bool HandleMessage(LRESULT* result, HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        return false;
    }
    virtual void OnActivate() {
    }
    virtual void OnDeactivate() {
    }
    virtual void OnDestroy() {
    }
    virtual void OnSessionLogoff() {
    }
    virtual void OnSessionLogon() {
    }
    // After the window is made: the current directory becomes the executable's folder.
    virtual void OnCreate();

    // A second instance (a mutex by instanceName) brings the first one's window forward and makes none. The
    // window, or NULL.
    HWND Create(const char* instanceName, const char* title, HINSTANCE hInstance, int clientWidth, int clientHeight,
                bool fullscreen, HICON icon, HICON smallIcon);
    // The message loop; Idle runs whenever the queue is empty, and nothing runs while the session is logged off.
    // Returns the WM_QUIT exit code.
    int Run();
    void Quit(int exitCode);
    // The size of a window, in this application's window styles, whose client area is clientWidth x clientHeight.
    void GetWindowSize(SIZE* windowSize, int clientWidth, int clientHeight);
    // The program the system opens web pages with (the http open command, without its arguments), read from the
    // registry the first time.
    const char* GetWebBrowser();

    bool m_bActive;      // the window is active and not minimised (WM_ACTIVATE)
    bool m_bQuitting;    // the window has been destroyed and WM_QUIT posted
    bool m_bLoggedOff;   // the session is logged off or locked (WM_WTSSESSION_CHANGE); the loop only waits
    DWORD m_windowStyle;
    DWORD m_windowExStyle;
    AccessibilityKeys m_savedKeys;  // the user's settings, restored by the destructor
    InstanceMutex m_instanceMutex;
    String m_webBrowser;
    FileVersion m_version;          // the executable's
    HINSTANCE m_hInstance;
    HMODULE m_hWtsApi;  // wtsapi32.dll, for the session notifications
    HWND m_hWnd;
#ifdef PIRATES_MODERN
    int m_exitCode = 0;  // Quit's, for a loop whose WM_QUIT another message pump took
#endif
};

#ifdef PIRATES_MODERN
// How the game takes the screen: Config.ini's WindowMode, by these values.
enum eWindowMode {
    WMODE_Windowed = 0,    // a captioned window and a windowed device, as the original's FullScreen = 0
    WMODE_Exclusive = 1,   // an exclusive full-screen device, as the original's FullScreen = 1
    WMODE_Borderless = 2,  // a popup window over the whole monitor and a windowed device stretched to it
    WMODE_COUNT = 3,
};
extern eWindowMode g_windowMode;         // the mode the game started in
extern eWindowMode g_windowModeSetting;  // Config.ini's WindowMode, which the options page sets for the next start
extern bool g_bClipCursor;  // Config.ini's ClipCursor: keep the cursor in the window while the game has the focus
// The command line's /headlesstest, for the test harness (tools/modern/run64.ps1, checks/lanes/build.md): a
// windowed device in a window that is never shown or activated, taken as active; no single-instance check, no
// cursor clipping, no Num Lock toggling. Nothing of the run appears on the user's desktop.
extern bool g_bHeadlessTest;

// Confines the cursor to the window's client area (clip true, in the full-screen modes and when g_bClipCursor
// allows it), or frees it again if this confined it.
void ClipCursorToWindow(HWND hWnd, bool clip);

// Config.ini's Monitor ([Modern]): 0 the primary monitor, N >= 1 the N-th in GetMonitorList's order; a number past the
// last monitor is the primary. g_monitor is the one the game started on, g_monitorSetting the one the options page sets
// for the next start.
extern int g_monitor;
extern int g_monitorSetting;
const int MONITOR_LIST_CAPACITY = 16;
// The monitors in a stable order: the primary first, then the others by their left edge, then by their top edge (left
// to right, then top to bottom). Returns how many, at most capacity.
int GetMonitorList(HMONITOR* monitors, int capacity);
// The monitor the game runs on (g_monitor), or the primary.
HMONITOR GetGameMonitor();

// The smallest client area a resizable window can be dragged to: the game's smallest resolution.
const int MIN_WINDOW_CLIENT_WIDTH = 640;
const int MIN_WINDOW_CLIENT_HEIGHT = 480;
// The size of a window, in these styles and at the DPI of hWnd's monitor, whose client area is clientWidth x
// clientHeight pixels.
void GetFrameForClient(HWND hWnd, DWORD style, DWORD exStyle, int clientWidth, int clientHeight, SIZE* frame);
#endif

bool CreateGameWindow(GameApp* app, HINSTANCE hInstance, const char* title, int clientWidth, int clientHeight,
                      HICON icon, HICON smallIcon, bool fullscreen);
LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// A shortcut named name, in the current directory, to target (IShellLink); not made again when it exists. True when
// it was made.
bool CreateShortcut(const char* name, const char* target);
// Opens files of the extension (with or without its dot) with this executable: /FXSLOAD="<file>". True when every
// key was written.
bool RegisterSaveFileAssociation(const char* extension);
// The saved game on the command line (/FXSLOAD="..."), or empty.
String GetCommandLineSaveFile();

#endif
