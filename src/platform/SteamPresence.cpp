#include "platform/SteamPresence.h"

#ifdef PIRATES_MODERN
#include <windows.h>

#include "core/Remarks.h"

bool g_bSteamPresence = true;

// Sid Meier's Pirates! on Steam.
static const char* const s_steamAppId = "3920";

// The flat C API of steam_api64.dll (Steamworks SDK 1.6x, steam_api.h): SteamAPI_InitFlat returns
// k_ESteamAPIInitResult_OK (0) or an error, with its text in a SteamErrMsg (char[1024]).
typedef int(__cdecl* SteamApiInitFlat)(char (*errorMessage)[1024]);
typedef bool(__cdecl* SteamApiIsSteamRunning)();
typedef void(__cdecl* SteamApiVoid)();

static HMODULE s_steamApi;
static SteamApiVoid s_steamRunCallbacks;
static SteamApiVoid s_steamShutdown;

void StartSteamPresence() {
    if (!g_bSteamPresence || s_steamApi != NULL) {
        return;
    }
    HMODULE steamApi = LoadLibraryA("steam_api64.dll");
    if (steamApi == NULL) {
        OutputMainRemarksF(RL_Info, "Steam: no steam_api64.dll");
        return;
    }
    SteamApiInitFlat initFlat = (SteamApiInitFlat)GetProcAddress(steamApi, "SteamAPI_InitFlat");
    SteamApiIsSteamRunning isSteamRunning = (SteamApiIsSteamRunning)GetProcAddress(steamApi, "SteamAPI_IsSteamRunning");
    SteamApiVoid runCallbacks = (SteamApiVoid)GetProcAddress(steamApi, "SteamAPI_RunCallbacks");
    SteamApiVoid shutdown = (SteamApiVoid)GetProcAddress(steamApi, "SteamAPI_Shutdown");
    if (initFlat == NULL || isSteamRunning == NULL || runCallbacks == NULL || shutdown == NULL) {
        OutputMainRemarksF(RL_Info, "Steam: steam_api64.dll lacks the flat API");
        FreeLibrary(steamApi);
        return;
    }
    if (!isSteamRunning()) {
        OutputMainRemarksF(RL_Info, "Steam: not running");
        FreeLibrary(steamApi);
        return;
    }
    // The API takes the app from the environment (as steam_appid.txt would give it). A launch by Steam has set both
    // to the shortcut's id, which no Steamworks app has.
    SetEnvironmentVariableA("SteamAppId", s_steamAppId);
    SetEnvironmentVariableA("SteamGameId", s_steamAppId);
    char errorMessage[1024] = {};
    int result = initFlat(&errorMessage);
    if (result != 0) {
        OutputMainRemarksF(RL_Info, "Steam: not started (%d: %s)", result, errorMessage);
        FreeLibrary(steamApi);
        return;
    }
    OutputMainRemarksF(RL_Info, "Steam: playing as app %s", s_steamAppId);
    s_steamApi = steamApi;
    s_steamRunCallbacks = runCallbacks;
    s_steamShutdown = shutdown;
}

void RunSteamCallbacks() {
    if (s_steamRunCallbacks != NULL) {
        s_steamRunCallbacks();
    }
}

void StopSteamPresence() {
    if (s_steamApi == NULL) {
        return;
    }
    s_steamShutdown();
    s_steamRunCallbacks = NULL;
    s_steamShutdown = NULL;
    // Not freed: the API's threads may still be winding down, and the process is ending.
    s_steamApi = NULL;
}
#endif
