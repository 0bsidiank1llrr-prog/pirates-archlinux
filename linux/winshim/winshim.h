// Shared by the files of linux/winshim: the Win32 calls the game and the engine make, on SDL3 and POSIX.
#pragma once
#include <windows.h>

#include <string>
#include <vector>

// A path as the game writes it (backslashes, any letter case, maybe "Z:") -> the file on disk.
std::string UnixPath(const char* windowsPath);
// A path on disk -> as the game expects one: "Z:\home\...".
std::string WindowsPath(const std::string& unixPath);
// The names in a directory that match a pattern as FindFirstFile and _findfirst take one ("Saves\*.sav"), and the
// directory on disk. False when the directory cannot be read.
bool FindFiles(const char* windowsPattern, std::string* directory, std::vector<std::string>* names);

// Convert between the game's 8-bit Windows-1251 text and 16-bit Unicode characters.
char WideToWindows1251(unsigned int c);
unsigned int Windows1251ToWide(unsigned char c);
