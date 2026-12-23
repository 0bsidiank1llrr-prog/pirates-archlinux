#ifndef PLATFORM_STEAMPRESENCE_H
#define PLATFORM_STEAMPRESENCE_H

#ifdef PIRATES_MODERN
// Steam sees the game as Sid Meier's Pirates! (app 3920): the friends list shows it played and its play time counts,
// as for the original started from the library. Only the Steamworks API's start and end: steam_api64.dll is loaded at
// run time, and without it, without Steam running or without the game in the account nothing happens. Started from a
// Steam shortcut to pirates64.exe it is still the Pirates! app, not the shortcut's.

// Config.ini's [Modern] SteamPresence (0: Steam is not told).
extern bool g_bSteamPresence;
// Before the renderer is made, so that Steam's overlay, if it comes, sees the device made.
void StartSteamPresence();
// Once a frame (render/FrameRender.cpp's RenderFrame).
void RunSteamCallbacks();
void StopSteamPresence();
#endif

#endif
